# https://github.com/freetype/freetype/blob/master/CMakeLists.txt

# Читаем содержимое оригинального файла
file(READ CMakeLists.txt content)

# Удаляем cmake_minimum_required(VERSION 3.12...3.31.0)
string(REGEX REPLACE "cmake_minimum_required\\([^\\)]+\\)" "" content ${content})

# Удаляем include(FindPkgConfig)
string(REPLACE "\ninclude(FindPkgConfig)\n" "\n" content ${content})

# Удаляем include(CPack)
string(REPLACE "\ninclude(CPack)\n" "\n" content ${content})

# Записываем исправленное содержимое
file(WRITE CMakeLists.txt "${content}")
