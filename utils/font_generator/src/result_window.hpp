#pragma once

#include <dviglo/res/sprite_font.hpp>

#include <dv_imgui_file_picker.hpp>

using namespace dviglo;


void show_result_window(const SpriteFont* font, const i64 generation_time_ms, FilePickerState& file_picker_state);

void show_save_dialog(const SpriteFont* font, FilePickerState& state);
