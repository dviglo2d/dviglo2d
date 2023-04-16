# Скачивание библиотек с кэшированием (обёртка над FetchContent)

# Аналог #pragma once
include_guard(GLOBAL)

# Папка для кэша архивов рядом с папкой build
cmake_path(SET dv_zip_cache_dir NORMALIZE ${CMAKE_BINARY_DIR}/../_dviglo2d_zip_cache)

# Подключаем модуль для скачивания сторонних библиотек
include(FetchContent)

macro(dv_fetch_github_zip name repo commit_hash)
    set(_zip_file ${dv_zip_cache_dir}/${name}-${commit_hash}.zip)

    # Качаем архив из сети, только если его ещё нет в кэше
    if(NOT EXISTS ${_zip_file})
        set(_url https://github.com/${repo}/archive/${commit_hash}.zip)
        set(_tmp_file ${_zip_file}.tmp)

        message(STATUS "Скачиваем ${_url} -> ${_zip_file}")
        file(DOWNLOAD ${_url} ${_tmp_file} STATUS _dl_status SHOW_PROGRESS)

        # Проверяем, что скачивание прошло без ошибок
        list(GET _dl_status 0 _status_code)
        if(NOT _status_code EQUAL 0)
            file(REMOVE ${_tmp_file})
            list(GET _dl_status 1 _status_msg)
            message(FATAL_ERROR "Ошибка скачивания ${_url}: ${_status_msg}")
        endif()

        # В случае ошибки сюда не доходит
        file(RENAME "${_tmp_file}" "${_zip_file}")
    else()
        message(STATUS "${name} уже скачан (${commit_hash})")
    endif()

    # Вычисляем хэш просто для подавления предупрежедния
    file(SHA1 ${_zip_file} _zip_hash)

    # Передаём FetchContent локальный .zip
    FetchContent_Declare(
        ${name}
        URL ${_zip_file}
        URL_HASH SHA1=${_zip_hash}
        ${ARGN}
    )

    # Распаковываем zip, патчим, подключаем директорию 
    FetchContent_MakeAvailable(${name})
endmacro()
