// Copyright (c) the Dviglo project
// License: MIT

#pragma once

#include <dv_string.hpp>
#include <imgui.h>


namespace dviglo
{

enum class FilePickerState
{
    closed,
    open_file,
    save_file,
    //choose_dir, // TODO
};

// Возвращает true при нажатии кнопки "Открыть" или "Сохранить" (в зависимости от типа диалога)
bool file_dialog(FilePickerState& state, StrUtf8& path);

} // namespace dviglo
