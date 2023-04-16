# В IDE таргеты будут отображаться в папке "сторонние библиотеки"
set(CMAKE_FOLDER "сторонние библиотеки")

add_subdirectory(glad)

# =======================================================

# Ниже - внешние библиотеки.
# Zip-архивы скачаются быстрее, поэтому предпочитаем качать их

# =======================================================

# https://github.com/freetype/freetype

# Перезаписываем опции
# https://stackoverflow.com/questions/39588836/why-do-i-need-force-to-override-a-cmake-option
set(SKIP_INSTALL_ALL ON CACHE BOOL "" FORCE)
set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_ZLIB ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2 ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)

dv_fetch_github_zip(freetype freetype/freetype 84255ea20269cfc0f92fd15cdfcd8afa1e7e9c8c
                    PATCH_COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_SOURCE_DIR}/patch_freetype.cmake) # Патчим CMakeLists.txt

# =======================================================

# https://github.com/g-truc/glm
# Из репозитория используется только содержмое папки glm
# (файлы CMakeLists.txt, glm.cpp и glm.cppm не используются)

dv_fetch_github_zip(glm g-truc/glm 6f14f4792a0cde5d0cf2c910506724d61cb95834
                    SOURCE_SUBDIR non_existent_dir) # Не используем родной CMakeLists.txt

# Название таргета
set(glm_target_name glm)

# Создаём список файлов
file(GLOB_RECURSE glm_source_files CONFIGURE_DEPENDS
    ${glm_SOURCE_DIR}/glm/*.h
    ${glm_SOURCE_DIR}/glm/*.hpp
    ${glm_SOURCE_DIR}/glm/*.inl
)

# Создаём интерфейсную библиотеку. Интерфейсная библиотека не компилируется,
# так как состоит только из включаемых файлов
add_library(${glm_target_name} INTERFACE ${glm_source_files})

# Делаем заголовочные файлы доступными таргетам, которые используют библиотеку
target_include_directories(${glm_target_name} INTERFACE ${glm_SOURCE_DIR})

# Заставляем VS отображать дерево каталогов
source_group(TREE ${glm_SOURCE_DIR} FILES ${glm_source_files})

# =======================================================

# https://github.com/richgel999/miniz
# Miniz используется вместо stb_image_write для сохранения PNG. Сжимает быстрее и сильнее

dv_fetch_github_zip(miniz richgel999/miniz 347653fb1b4dec254f71cebe3b6ca40fdaeab458
                    SYSTEM # Подавляем предупрежения
                    PATCH_COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_SOURCE_DIR}/patch_miniz.cmake) # Патчим CMakeLists.txt

# =======================================================

# https://github.com/zeux/pugixml
# Из репозитория используется только содержмое папки src

dv_fetch_github_zip(pugixml zeux/pugixml 84812a0084aa45a48b56d2aa15507374b8313b01
                    SOURCE_SUBDIR non_existent_dir) # Не используем родной CMakeLists.txt

# Название таргета
set(pugixml_target_name pugixml)

# Создаём список файлов
file(GLOB_RECURSE pugixml_source_files CONFIGURE_DEPENDS
    ${pugixml_SOURCE_DIR}/src/*.cpp
    ${pugixml_SOURCE_DIR}/src/*.hpp
)

# Создаём статическую библиотеку
add_library(${pugixml_target_name} STATIC ${pugixml_source_files})

# Делаем заголовочные файлы доступными таргетам, которые используют библиотеку
target_include_directories(${pugixml_target_name} INTERFACE ${pugixml_SOURCE_DIR}/src)

# Определяем дефайны здесь вместо изменения pugiconfig.hpp
target_compile_definitions(${pugixml_target_name} PUBLIC PUGIXML_NO_EXCEPTIONS)

# Заставляем VS отображать дерево каталогов
source_group(TREE ${pugixml_SOURCE_DIR}/src FILES ${pugixml_source_files})

# =======================================================

# https://github.com/libsdl-org/SDL

# Перезаписываем опции
# https://stackoverflow.com/questions/39588836/why-do-i-need-force-to-override-a-cmake-option
set(SDL_DISABLE_UNINSTALL ON CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE) # Нужна только статическая версия библиотеки
set(SDL_STATIC ON CACHE BOOL "" FORCE) # Нужна только статическая версия библиотеки
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE) # Тесты не нужны

# Отключаем встроенный 2D-рендерер
set(SDL_RENDER_DEFAULT OFF)

# Запрещаем SDL использовать git
# https://github.com/libsdl-org/SDL/issues/7561
set(SDL_REVISION "unknown" CACHE STRING "" FORCE)

dv_fetch_github_zip(sdl libsdl-org/SDL c7d312e3b2b3fc5cd68019c9e511631fc4ed1f25)

# =======================================================

# https://github.com/libsdl-org/SDL_mixer
# Подмодули не нужны и не качаем

# Перезаписываем опции
# https://stackoverflow.com/questions/39588836/why-do-i-need-force-to-override-a-cmake-option
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDLMIXER_VENDORED OFF CACHE BOOL "" FORCE)
set(SDLMIXER_OPUS OFF CACHE BOOL "" FORCE)
set(SDLMIXER_FLAC OFF CACHE BOOL "" FORCE)
set(SDLMIXER_MOD OFF CACHE BOOL "" FORCE)
set(SDLMIXER_MIDI OFF CACHE BOOL "" FORCE)
set(SDLMIXER_WAVPACK OFF CACHE BOOL "" FORCE)

dv_fetch_github_zip(sdl_mixer libsdl-org/SDL_mixer 2d48d0244b9f09043ec8845cce30341b17f4d9bf)

# =======================================================

# https://github.com/nothings/stb

dv_fetch_github_zip(stb nothings/stb 21866938dc8288aec83f31bb02e655a0d3847cd7)

# Название таргета
set(stb_target_name stb)

# Создаём список файлов
set(stb_source_files ${stb_SOURCE_DIR}/stb_image.h
                     ${stb_SOURCE_DIR}/stb_image_write.h
                     ${stb_SOURCE_DIR}/stb_rect_pack.h)

# Создаём интерфейсную библиотеку. Интерфейсная библиотека не компилируется,
# так как состоит только из включаемых файлов
add_library(${stb_target_name} INTERFACE ${stb_source_files})

# Делаем заголовочные файлы доступными таргетам, которые используют текущую библиотеку.
# SYSTEM подавляет предупреждения
target_include_directories(${stb_target_name} SYSTEM INTERFACE ${stb_SOURCE_DIR})

# Заставляем VS отображать дерево каталогов
source_group(TREE ${stb_SOURCE_DIR} FILES ${stb_source_files})
