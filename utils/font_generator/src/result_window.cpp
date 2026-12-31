#include "result_window.hpp"

#include <cinttypes> // PRId64
#include <dv_imgui_misc.hpp>
#include <dv_math.hpp>

#include <imfilebrowser.h>

using namespace std;


namespace
{

ImGui::FileBrowser save_file_dialog(ImGuiFileBrowserFlags_EnterNewFilename);

// Инициализируем поля save_file_picker
const bool static_obj_initialized = []()
{
    save_file_dialog.SetTitle("Сохранение шрифта");
    save_file_dialog.SetTypeFilters({ ".fnt" });
    save_file_dialog.SetPwd(get_base_path());
    save_file_dialog.SetInputName("result.fnt"); // Имя файла по умолчанию

    return true;
}();

}

void show_result_window(const SpriteFont* font, const i64 generation_time_ms)
{
    namespace ig = ImGui;

    static i32 current_atlas_index = 0;

    ig::SetNextWindowPos(ImVec2(520.f, 10.f), ImGuiCond_FirstUseEver);
    ig::SetNextWindowSize(ImVec2(500.f, 428.f), ImGuiCond_FirstUseEver);
    if (ig::Begin("Сгенерированный шрифт"))
    {
        if (font && font->textures().size() > 0)
        {
            ref_clamp(current_atlas_index, 0, (i32)font->textures().size() - 1);

            if (ig::Button("<"))
            {
                --current_atlas_index;
                ref_clamp(current_atlas_index, 0, (i32)font->textures().size() - 1);
            }

            ig::SameLine();
            ig::Text("Атлас: %d", current_atlas_index);

            ig::SameLine();
            if (ig::Button(">"))
            {
                ++current_atlas_index;
                ref_clamp(current_atlas_index, 0, (i32)font->textures().size() - 1);
            }

            // Число атласов
            {
                ig::SameLine();
                const StrUtf8 str = "Число атласов: " + to_string(font->textures().size());
                ig::TextUnformatted(str.c_str());
            }

            // Изображение
            {
                const f32 child_height = ig::GetContentRegionAvail().y - ig::GetFrameHeightWithSpacing();
                if (ig::BeginChild("ImageScrollArea", ImVec2(0, child_height), ImGuiChildFlags_Borders, ImGuiWindowFlags_HorizontalScrollbar))
                {
                    const Texture* texture = font->textures()[current_atlas_index].get();
                    const ImVec2 image_size((f32)texture->width(), (f32)texture->height());
                    ImGui::Image(texture->gpu_object_name(), image_size);
                }
                ig::EndChild(); // Нужно вызывать даже если BeginChild() вернул false
            }

            ig::Text("Время генерации: %" PRId64 " мс", generation_time_ms);

            // Кнопка сохранения
            {
                ig::SameLine();

                // Располагаем кнопку справа
                const StrUtf8 save_button_label = "Сохранить";
                const f32 offset = ig::GetContentRegionAvail().x - calc_button_width(save_button_label);
                ig::SetCursorPosX(ig::GetCursorPosX() + offset);

                if (ig::Button(save_button_label.c_str()))
                    save_file_dialog.Open();
            }
        }
    }
    ig::End(); // Нужно вызывать даже если Begin() вернул false

    save_file_dialog.Display();

    if (save_file_dialog.HasSelected())
    {
        fs::path save_path = save_file_dialog.GetSelected();
        save_file_dialog.ClearSelected(); // Обязательно сбрасываем, иначе условие сработает повторно

        // На случай, если пользователь ввёл имя без расширения .fnt
        if (save_path.extension() != ".fnt")
            save_path += ".fnt";

        if (font)
            font->save(save_path);
    }
}
