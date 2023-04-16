# https://github.com/richgel999/miniz/blob/master/CMakeLists.txt

# Читаем содержимое оригинального файла
file(READ CMakeLists.txt content)

# Удаляем cmake_minimum_required(VERSION 3.5)
string(REGEX REPLACE "cmake_minimum_required\\([^\\)]+\\)" "" content ${content})

# Записываем исправленное содержимое
file(WRITE CMakeLists.txt "${content}")
