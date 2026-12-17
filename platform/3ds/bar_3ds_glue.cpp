// Host functions the BeetleRecomp game-side files call, for the 3DS: the desktop's versions
// live in main.cpp / bar_input.cpp / the RT64 fork and need SDL, Win32 or RT64.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>

#include "main/bar_input.hpp"
#include "main/bar_cheats.h"
#include "recomp3ds_internal.h"   // recomp3ds::input_poll / input_get

// ---- Controller (os_unimpl_stubs.cpp's SI handler) ----
extern "C" uint16_t bar_poll_keyboard(int port, int8_t* stick_x, int8_t* stick_y) {
    *stick_x = 0; *stick_y = 0;
    if (port != 0) return 0;
    recomp3ds::input_poll();
    uint16_t buttons = 0; float x = 0.0f, y = 0.0f;
    if (!recomp3ds::input_get(0, &buttons, &x, &y)) return 0;
    auto conv = [](float v) -> int8_t {
        if (!(v == v)) return 0;
        v = v < -1.0f ? -1.0f : (v > 1.0f ? 1.0f : v);
        return (int8_t)(v * 80.0f + (v >= 0 ? 0.5f : -0.5f));
    };
    *stick_x = conv(x); *stick_y = conv(y);
    return buttons;
}
bool bar_port_connected(int port) { return port == 0; }
bar::input_config::PakType bar_port_pak(int port) {
    return port == 0 ? bar::input_config::PakType::ControllerPak : bar::input_config::PakType::None;
}
extern "C" void bar_pak_motor(int, bool) {}

// ---- Controller Pak: 32 KB image at sdmc:/3ds/bar-recomp/mempak.mpk ----
namespace {
std::mutex g_pak_mutex;
uint8_t g_pak[32 * 1024];
bool g_pak_loaded = false;
const char* kPakPath = "sdmc:/3ds/bar-recomp/mempak.mpk";
// A formatted-empty Controller Pak (src/main/bar_input.cpp format_empty_mempak, same layout).
void format_empty_mempak(uint8_t* m) {
    std::memset(m, 0, 32 * 1024);
    uint8_t id[32] = {};
    id[0x19] = 0x01; id[0x1A] = 0x01;
    uint16_t csum = 0, icsum = 0;
    for (int j = 0; j < 0x1C; j += 2) { uint16_t d = (uint16_t)((id[j] << 8) | id[j + 1]); csum += d; icsum += (uint16_t)~d; }
    id[0x1C] = (uint8_t)(csum >> 8); id[0x1D] = (uint8_t)csum; id[0x1E] = (uint8_t)(icsum >> 8); id[0x1F] = (uint8_t)icsum;
    for (int blk : {1, 3, 4, 6}) std::memcpy(m + blk * 32, id, 32);
    uint8_t page[256] = {};
    for (int i = 5; i < 128; i++) page[i * 2 + 1] = 0x03;
    uint32_t sum = 0; for (int i = 10; i < 256; i++) sum = (sum + page[i]) & 0xFFFF;
    page[1] = (uint8_t)(sum & 0xFF);
    std::memcpy(m + 256, page, 256); std::memcpy(m + 512, page, 256);
}
void pak_load() {
    if (g_pak_loaded) return;
    g_pak_loaded = true;
    size_t got = 0;
    if (FILE* f = std::fopen(kPakPath, "rb")) { got = std::fread(g_pak, 1, sizeof(g_pak), f); std::fclose(f); }
    if (got != sizeof(g_pak)) {
        format_empty_mempak(g_pak);
        if (FILE* f = std::fopen(kPakPath, "wb")) { std::fwrite(g_pak, 1, sizeof(g_pak), f); std::fclose(f); }
    }
}
}
namespace bar::input {
bool mempak_read(int port, int block, uint8_t out[32]) {
    if (port != 0 || block < 0 || block >= 1024) return false;
    std::lock_guard lock{ g_pak_mutex };
    pak_load();
    std::memcpy(out, g_pak + block * 32, 32);
    return true;
}
bool mempak_write(int port, int block, const uint8_t in[32]) {
    if (port != 0 || block < 0 || block >= 1024) return false;
    std::lock_guard lock{ g_pak_mutex };
    pak_load();
    if (std::memcmp(g_pak + block * 32, in, 32) == 0) return true;
    std::memcpy(g_pak + block * 32, in, 32);
    // Write through: the block in place (the file is created full-size on first write).
    FILE* f = std::fopen(kPakPath, "r+b");
    if (!f) { f = std::fopen(kPakPath, "wb"); if (!f) return false; std::fwrite(g_pak, 1, sizeof(g_pak), f); std::fclose(f); return true; }
    std::fseek(f, block * 32, SEEK_SET);
    std::fwrite(in, 1, 32, f);
    std::fclose(f);
    return true;
}
}

// ---- RT64-fork bridges and cheats: nothing on the 3DS ----
extern "C" void bar_rt64_start_burst(const char*, int) {}
extern "C" void bar_rt64_set_hud_anchor(int) {}
extern "C" void bar_rt64_set_game_state(unsigned int) {}
extern "C" void bar_rt64_set_hud_paused(int) {}
namespace bar_cheats { void apply_frame(uint8_t*) {} }
