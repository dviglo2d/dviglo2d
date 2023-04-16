// Copyright (c) the Dviglo project
// License: MIT

#pragma once

#include <dv_fs.hpp>


namespace dviglo
{

enum class FilePickerMode
{
    open_file,
    open_files,
    save_file,
    //pick_dir, // TODO
    //pick_dirs,
};

class FilePicker
{
private:
    // Нужно ли вызвать ig::OpenPopup в следующем кадре
    bool need_open_ = false;

    // Результат
    //std::vector<fs::path> result_;

    // Текстовое поле с результатом внизу окна
    StrUtf8 result_text_;

public:
    // Открываем или сохраняем
    FilePickerMode mode = FilePickerMode::open_file;

    void open();

    StrUtf8& result_text() { return result_text_; }

    // Возвращает true при нажатии кнопки "Открыть" или "Сохранить" (в зависимости от типа диалога)
    bool show();
};

} // namespace dviglo
