# В IDE таргеты будут отображаться в папке "сторонние библиотеки"
set(CMAKE_FOLDER "сторонние библиотеки")

# Добавляем подпапки.
# EXCLUDE_FROM_ALL означает, что библиотеки будут компилироваться,
# только если они подключаются другими таргетами
dv_add_all_subdirs(EXCLUDE_FROM_ALL)

# =======================================================

# Ниже - внешние библиотеки.
# Zip-архивы скачаются быстрее, поэтому предпочитаем качать их

# =======================================================

# https://github.com/skypjack/entt

dv_fetch_github_zip(entt skypjack/entt ace774301958a876175cf65e6987f8c9a922788a
                    SOURCE_SUBDIR non_existent_dir) # Не используем родной CMakeLists.txt

# Название таргета
set(entt_target_name entt)

# Создаём список файлов
file(GLOB_RECURSE entt_source_files CONFIGURE_DEPENDS
    ${entt_SOURCE_DIR}/src/*.h
    ${entt_SOURCE_DIR}/src/*.hpp
)

# Создаём интерфейсную библиотеку. Интерфейсная библиотека не компилируется,
# так как состоит только из включаемых файлов
add_library(${entt_target_name} INTERFACE ${entt_source_files})

# Делаем заголовочные файлы доступными таргетам, которые используют библиотеку
target_include_directories(${entt_target_name} INTERFACE ${entt_SOURCE_DIR}/src)

# Заставляем VS отображать дерево каталогов
source_group(TREE ${entt_SOURCE_DIR}/src FILES ${entt_source_files})

# =======================================================

# https://github.com/ocornut/imgui

dv_fetch_github_zip(imgui ocornut/imgui 34e18a4b854a19f7fe8bb4e1185d3e332ab0950f)

# Название таргета
set(imgui_target_name imgui)

# Создаём список файлов
file(GLOB imgui_source_files ${imgui_SOURCE_DIR}/*.cpp ${imgui_SOURCE_DIR}/*.h)
list(APPEND imgui_source_files ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
                               ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.h
                               ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3_loader.h
                               ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
                               ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.h
                               ${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp
                               ${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.h
                               ${imgui_SOURCE_DIR}/misc/freetype/imgui_freetype.cpp
                               ${imgui_SOURCE_DIR}/misc/freetype/imgui_freetype.h)

# Создаём статическую библиотеку
add_library(${imgui_target_name} STATIC ${imgui_source_files})

# Делаем заголовочные файлы доступными библиотеке и приложениям
target_include_directories(${imgui_target_name} PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)

# Подключаем библиотеки
target_link_libraries(${imgui_target_name} PUBLIC SDL3-static freetype)

# Определяем дефайны здесь вместо изменения imconfig.h
target_compile_definitions(${imgui_target_name} PRIVATE IMGUI_ENABLE_FREETYPE=1)

# Заставляем VS отображать дерево каталогов
source_group(TREE ${imgui_SOURCE_DIR} FILES ${imgui_source_files})

# =======================================================

# https://github.com/AirGuanZ/imgui-filebrowser

find_program(GIT_EXE git)
message(STATUS "GIT_EXE = ${GIT_EXE}")

dv_fetch_github_zip(imgui_filebrowser AirGuanZ/imgui-filebrowser 47a1884524d6a3df5d99f70ecc82e1ed0ccd26cf
                    PATCH_COMMAND git apply --ignore-whitespace ${CMAKE_CURRENT_SOURCE_DIR}/imgui_filebrowser.patch) # Патчим

# Название таргета
set(imgui_filebrowser_target_name imgui_filebrowser)

# Создаём список файлов
file(GLOB_RECURSE imgui_filebrowser_source_files CONFIGURE_DEPENDS ${imgui_filebrowser_SOURCE_DIR}/*.h)

# Создаём интерфейсную библиотеку. Интерфейсная библиотека не компилируется,
# так как состоит только из включаемых файлов
add_library(${imgui_filebrowser_target_name} INTERFACE ${imgui_filebrowser_source_files})

# Делаем заголовочные файлы доступными таргетам, которые используют библиотеку
target_include_directories(${imgui_filebrowser_target_name} INTERFACE ${imgui_filebrowser_SOURCE_DIR})

# Заставляем VS отображать дерево каталогов
source_group(TREE ${imgui_filebrowser_SOURCE_DIR} FILES ${imgui_filebrowser_source_files})
