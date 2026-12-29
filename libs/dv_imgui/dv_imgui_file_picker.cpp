// Copyright (c) the Dviglo project
// License: MIT

#include "dv_imgui_file_picker.hpp"
#include "dv_imgui_misc.hpp"

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>


namespace dviglo
{

constexpr const char* get_title(FilePickerMode mode) noexcept
{
    switch (mode)
    {
    case FilePickerMode::open_file:
        return "Открытие файла";

    //case FilePickerMode::open_files:
    //    return "Открытие файлов";

    case FilePickerMode::save_file:

        return "Сохранение файла";

    /*case FilePickerMode::pick_dir:
        return "Выбор папки";

    case FilePickerMode::pick_dirs:
        return "Выбор папок";*/
    }

    return "";
}

constexpr const char* get_action_button_label(FilePickerMode mode) noexcept
{
    switch (mode)
    {
    case FilePickerMode::open_file:
    //case FilePickerMode::open_files:
        return "Открыть";

    case FilePickerMode::save_file:
        return "Сохранить";

    //case FilePickerMode::pick_dir:
    //case FilePickerMode::pick_dirs:  return "Выбрать";
    }

    return "";
}

void FilePicker::open()
{
    need_open_ = true;
}

bool FilePicker::show()
{
    namespace ig = ImGui;

    const char* title = get_title(mode);

    if (need_open_)
    {
        ig::OpenPopup(title);
        need_open_ = false;
        result_.clear();
    }

    // Сменится на true при нажатии кнопки "Открыть" или "Сохранить" (в зависимости от типа диалога)
    bool confirmed = false;

    ig::SetNextWindowPos(ImVec2(100.f, 100.f), ImGuiCond_FirstUseEver);
    ig::SetNextWindowSize(ImVec2(500.f, 500.f), ImGuiCond_FirstUseEver);

    bool is_open = true; // Без переменной не будет крестика
    if (ig::BeginPopupModal(title, &is_open, ImGuiWindowFlags_NoCollapse))
    {
        // Список файлов
        {
            // Оставляем внизу пространство для кнопок
            f32 child_height = ig::GetContentRegionAvail().y - ig::GetFrameHeightWithSpacing();

            ig::BeginChild("##files", ImVec2(0, child_height), ImGuiChildFlags_Borders);
            ig::TextUnformatted("TODO");
            ig::EndChild();
        }

        const char* action_button_label = get_action_button_label(mode);
        const char* cancel_button_label = "Отмена";
        const f32 button_width = std::max(calc_button_width(action_button_label), calc_button_width(cancel_button_label));

        // Текстовое поле с вводом
        {
            ig::PushItemWidth(-button_width * 2 - ig::GetStyle().ItemSpacing.x * 2); // Label не нужен
            ig::InputText("##path", &input_text, ImGuiInputTextFlags_ElideLeft);
            ig::PopItemWidth();
        }

        // Две кнопки
        {
            ig::SameLine();
            if (ig::Button(action_button_label, ImVec2(button_width, 0)))
            {
                assert(result_.size() == 0);
                result_.push_back(current_dir / input_text);
                confirmed = true;
                ig::CloseCurrentPopup();
            }

            ig::SameLine();
            if (ig::Button(cancel_button_label, ImVec2(button_width, 0)))
            {
                result_.clear();
                ig::CloseCurrentPopup();
            }
        }

        // Реагируем на нажатие крестика
        if (!is_open)
            result_.clear();

        ig::EndPopup();
    }

    return confirmed;
}

} // namespace dviglo
