// Copyright (c) the Dviglo project
// License: MIT

#pragma once

#include <dv_fs.hpp>


namespace dviglo
{

enum class FilePickerMode
{
    open_file,
    //open_files,
    save_file,
    //pick_dir, // TODO
    //pick_dirs,
};

class FilePicker
{
private:
    // Нужно ли вызвать ig::OpenPopup в следующем кадре
    bool need_open_ = false;

    // Результат сбрасывается при открытии окна и устанавливается при нажатии Ok
    std::vector<fs::path> result_;

public:
    // Открываем или сохраняем
    FilePickerMode mode = FilePickerMode::open_file;

    // Текущая открытая папка
    fs::path current_dir;

    // Текстовое поле с результатом внизу окна
    StrUtf8 input_text;

    void open();

    // Результат сбрасывается при открытии окна и устанавливается при нажатии Ok
    const std::vector<fs::path>& result() const { return result_; }

    // Рисует окно (вызывать каждый кадр).
    // Возвращает true при нажатии кнопки "Открыть" или "Сохранить" (в зависимости от типа диалога)
    bool show();
};

} // namespace dviglo
