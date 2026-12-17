// Beetle Adventure Racing (BeetleRecomp) for the Nintendo 3DS, on rt64-3ds. Boot-test build.
#include <cinttypes>
#include <cstdio>
#include <string>
#include <sys/stat.h>

#include <3ds.h>

#include "recomp3ds.h"
#include "librecomp/rsp.hpp"
#include "librecomp/game.hpp"
#include "ultramodern/ultra64.h"

extern "C" void recomp_entrypoint(uint8_t* rdram, recomp_context* ctx);
gpr get_entrypoint_address();
RspExitReason aspMain(uint8_t* rdram, uint32_t ucode_addr);
void bar_register_overlays();
namespace recomp3ds { void audio_set_console_firmware(bool on); }

namespace {
using namespace recomp3ds;
// A=A  B=B  L/ZL=Z  R=R  START=START; C buttons on X/Y/ZR/D-pad (BAR: C-up/down change the camera).
const ButtonMap kButtons[] = {
    { KEY_A, N64_A }, { KEY_B, N64_B }, { KEY_L | KEY_ZL, N64_Z }, { KEY_R, N64_R }, { KEY_START, N64_START },
    { KEY_X | KEY_DUP, N64_CUP }, { KEY_Y | KEY_DDOWN, N64_CDOWN },
    { KEY_DLEFT, N64_CLEFT }, { KEY_ZR | KEY_DRIGHT, N64_CRIGHT },
};
const MenuDefault kDefaults[] = {
    { "separation", 0 },
    { "frame_cap", 0 },          // the game's own rate
};

RspUcodeFunc* get_rsp_microcode(const OSTask* task) {
    switch (task->t.type) {
        case M_AUDTASK: return aspMain;
        default:
            fprintf(stderr, "Unknown task: %" PRIu32 "\n", task->t.type);
            return nullptr;
    }
}
std::string get_game_thread_name(const OSThread* t) { return "Game " + std::to_string(t->id); }

using rt64_3ds::ProjKind;
using rt64_3ds::StereoClass;
const rt64_3ds::StereoRule kRules[] = {
    { 0, 0xFFFFFFFF, ProjKind::Perspective, StereoClass::World },
};
}

int main(int argc, char** argv) {
    (void)argc; (void)argv;
    mkdir("sdmc:/3ds", 0777);
    mkdir("sdmc:/3ds/bar-recomp", 0777);

    recomp3ds::GameDesc desc{};
    desc.game_id = u8"bar.n64.us";
    desc.sd_dir = "bar-recomp";            // ROM: sdmc:/3ds/bar-recomp/bar.n64.us.z64
    recomp::Version::from_string("0.3.0", desc.project_version);
    desc.mods_folder = false;
    desc.entry = recomp::GameEntry{
        .rom_hash = 0x56cfec69d7951f9fULL,
        .internal_name = "Beetle Adventure Rac",
        .display_name = "Beetle Adventure Racing!",
        .game_id = u8"bar.n64.us",
        .mod_game_id = "bar",
        .save_type = recomp::SaveType::None,     // Controller Pak (bar_3ds_glue.cpp)
        .thumbnail_bytes = {},
        .is_enabled = true,
        .decompression_routine = nullptr,
        .has_compressed_code = false,
        .entrypoint_address = get_entrypoint_address(),
        .entrypoint = recomp_entrypoint,
    };
    desc.rsp.get_rsp_microcode = get_rsp_microcode;
    desc.register_overlays = bar_register_overlays;
    desc.get_game_thread_name = get_game_thread_name;
    desc.rom_room_mb = 8;
    desc.controller_pak = ultramodern::input::Pak::ControllerPak;   // status bit; the SI handler (os_unimpl_stubs.cpp) serves the pak data

    desc.render.game_name = "Beetle Adventure Racing!";
    desc.render.gbi = rt64_3ds::Gbi::F3DEX2;
    desc.render.vi_width = 320;
    desc.render.vi_height = 240;
    desc.render.rules = kRules;
    desc.render.rule_count = sizeof(kRules) / sizeof(kRules[0]);
    desc.render.unclassified_persp = StereoClass::World;
    desc.render.unclassified_ortho = StereoClass::Hud;
    desc.render.eye_depth16 = true;
    desc.render.intensity_textures16 = true;
    desc.render.early_drawn = true;

    // libultra aspMain: interpreted on the CPU (bit-exact with the recompiled microcode).
    desc.audio_hle = true;
    desc.audio_hle_family = recomp3ds::AudioHle::Aspmain;
    desc.audio_async = true;
    desc.audio_margin_frames = 4;

    desc.button_map = kButtons;
    desc.button_map_count = sizeof(kButtons) / sizeof(kButtons[0]);
    desc.menu_defaults = kDefaults;
    desc.menu_default_count = sizeof(kDefaults) / sizeof(kDefaults[0]);
    return recomp3ds::run(desc);
}
