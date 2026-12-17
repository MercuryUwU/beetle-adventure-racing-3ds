// 3DS shim for src/main/bar_input.hpp: no SDL, no json. One controller on port 1
// with a Controller Pak whose 32 KB image lives on the SD card (bar_3ds_glue.cpp).
#ifndef BAR_MAIN_INPUT_HPP
#define BAR_MAIN_INPUT_HPP
#include <cstdint>
namespace bar::input_config { enum class PakType : int { None, ControllerPak, RumblePak }; }
namespace bar::input {
bool mempak_read(int port, int block, uint8_t out[32]);
bool mempak_write(int port, int block, const uint8_t in[32]);
}
#endif
