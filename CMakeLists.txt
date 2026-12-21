# ============================================================================
#  Wow —— C++26 / Qt 6 桌面应用
#
#  * 源码统一放在 source_code/ 下（自动收集，新增文件不用改本文件）
#  * Qt 路径不写死：find_package(Qt6) 自己找，支持环境变量与常见安装目录
#  * Qt 动态链接；Windows 下构建后自动用 windeployqt 把 DLL 拷到 exe 旁
#  * 产物目录与 JCBase 同款：<build>/Wow-<编译器>-<架构>/<配置>/bin
# ============================================================================

cmake_minimum_required(VERSION 3.30)

project(Wow
    VERSION 0.26.1.0
    DESCRIPTION "Wow —— 自用工具箱"
    LANGUAGES CXX)

# ---------------------------------------------------------------------------
# 语言标准：C++26
#   MSVC 会映射成 /std:c++latest，GCC / Clang 映射成 -std=c++26（或等价的预览开关）
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 单配置生成器：没指定构建类型时默认 Release
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "构建类型" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        Debug Release RelWithDebInfo MinSizeRel)
endif()

# ---------------------------------------------------------------------------
# Qt 路径：不写死，交给 CMake 自己找
#
#   查找顺序：
#     1. -DQt6_DIR=... 或 -DCMAKE_PREFIX_PATH=...
#     2. 环境变量 Qt6_DIR / Qt_DIR / QTDIR
#     3. Windows 常见安装目录：<盘>:/Qt/6.*/<与当前编译器匹配的 kit>
#          MSVC   → msvc*
#          MinGW  → mingw*
#          其它   → 该版本下的任意目录
# ---------------------------------------------------------------------------
foreach(_env_var Qt6_DIR Qt_DIR QTDIR)
    if(DEFINED ENV{${_env_var}} AND NOT "$ENV{${_env_var}}" STREQUAL "")
        list(APPEND CMAKE_PREFIX_PATH "$ENV{${_env_var}}")
    endif()
endforeach()

find_package(Qt6 QUIET COMPONENTS Widgets)

if(NOT Qt6_FOUND AND WIN32)
    set(_qt_search_roots "")
    foreach(_drive C D E F)
        list(APPEND _qt_search_roots "${_drive}:/Qt")
        # 自定义安装位置：<盘>:/<任意目录...>/Qt
        # （例如 E:/codetool/Qt、E:/AmberDeveloperTools/Coder/Qt）
        file(GLOB _qt_custom_roots LIST_DIRECTORIES true
            "${_drive}:/*/Qt"
            "${_drive}:/*/*/Qt"
            "${_drive}:/*/*/*/Qt")
        list(APPEND _qt_search_roots ${_qt_custom_roots})
    endforeach()
    list(APPEND _qt_search_roots "$ENV{USERPROFILE}/Qt")

    set(_qt_candidates "")
    foreach(_root IN LISTS _qt_search_roots)
        if(NOT IS_DIRECTORY "${_root}")
            continue()
        endif()

        file(GLOB _qt_versions LIST_DIRECTORIES true "${_root}/6.*")
        foreach(_ver IN LISTS _qt_versions)
            if(NOT IS_DIRECTORY "${_ver}")
                continue()
            endif()

            if(MSVC)
                file(GLOB _qt_kits LIST_DIRECTORIES true "${_ver}/msvc*")
            elseif(MINGW)
                file(GLOB _qt_kits LIST_DIRECTORIES true "${_ver}/mingw*")
            else()
                file(GLOB _qt_kits LIST_DIRECTORIES true "${_ver}/*")
            endif()
            list(APPEND _qt_candidates ${_qt_kits})
        endforeach()
    endforeach()

    # 让较新的版本排在前面：find_package 取 CMAKE_PREFIX_PATH 里第一个可用的 kit
    list(REVERSE _qt_candidates)

    foreach(_kit IN LISTS _qt_candidates)
        if(EXISTS "${_kit}/lib/cmake/Qt6/Qt6Config.cmake")
            list(APPEND CMAKE_PREFIX_PATH "${_kit}")
        endif()
    endforeach()

    find_package(Qt6 QUIET COMPONENTS Widgets)
endif()

if(NOT Qt6_FOUND)
    message(FATAL_ERROR
        "找不到 Qt 6。\n"
        "  方式一：cmake -DCMAKE_PREFIX_PATH=\"C:/Qt/6.x.x/msvc2022_64\"\n"
        "  方式二：cmake -DQt6_DIR=\"C:/Qt/6.x.x/msvc2022_64/lib/cmake/Qt6\"\n"
        "  方式三：设置环境变量 Qt6_DIR / Qt_DIR / QTDIR 为 Qt kit 目录\n"
        "  kit 目录下应当有 lib/cmake/Qt6/Qt6Config.cmake")
endif()

# ---------------------------------------------------------------------------
# 只接受动态链接的 Qt
#   Qt 的静态包会在 Qt6::Core 上带 QT_STATIC 定义，这里直接拒绝
# ---------------------------------------------------------------------------
get_target_property(_qt_core_defs Qt6::Core INTERFACE_COMPILE_DEFINITIONS)
if(_qt_core_defs MATCHES "QT_STATIC")
    message(FATAL_ERROR "检测到静态版 Qt；本项目要求使用动态链接（shared）的 Qt 6 套件。")
endif()

qt_standard_project_setup()

# ---------------------------------------------------------------------------
# 源码：source_code/ 下全部 .cpp / .h（新增文件不用改这里）
# ---------------------------------------------------------------------------
set(WOW_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/source_code")

if(NOT IS_DIRECTORY "${WOW_SOURCE_DIR}")
    message(FATAL_ERROR "找不到源码目录：${WOW_SOURCE_DIR}")
endif()

file(GLOB_RECURSE WOW_SOURCES CONFIGURE_DEPENDS
    "${WOW_SOURCE_DIR}/*.cpp"
    "${WOW_SOURCE_DIR}/*.cc"
    "${WOW_SOURCE_DIR}/*.cxx")
file(GLOB_RECURSE WOW_HEADERS CONFIGURE_DEPENDS
    "${WOW_SOURCE_DIR}/*.h"
    "${WOW_SOURCE_DIR}/*.hpp")

if(NOT WOW_SOURCES)
    message(FATAL_ERROR "${WOW_SOURCE_DIR} 里没有找到 .cpp 源文件")
endif()

qt_add_executable(Wow ${WOW_SOURCES} ${WOW_HEADERS})

target_include_directories(Wow PRIVATE "${WOW_SOURCE_DIR}")
target_link_libraries(Wow PRIVATE Qt6::Widgets)

# ---------------------------------------------------------------------------
# Windows 子系统
#   默认按 GUI 程序构建（不弹黑框）
#   调试时用 -DWOW_CONSOLE=ON 可以打开控制台窗口
# ---------------------------------------------------------------------------
option(WOW_CONSOLE "Windows 下保留控制台窗口（调试用）" OFF)
if(WIN32)
    if(WOW_CONSOLE)
        set_target_properties(Wow PROPERTIES WIN32_EXECUTABLE FALSE)
    else()
        set_target_properties(Wow PROPERTIES WIN32_EXECUTABLE TRUE)
    endif()
endif()

# ---------------------------------------------------------------------------
# 警告与编码
# ---------------------------------------------------------------------------
if(MSVC)
    target_compile_options(Wow PRIVATE /W4 /utf-8)
else()
    target_compile_options(Wow PRIVATE -Wall -Wextra)
endif()

# ---------------------------------------------------------------------------
# 产物目录：与 JCBase 同款
#
#   <build>/Wow-<编译器>-<架构>/<配置>/bin/Wow.exe
#   <build>/Wow-<编译器>-<架构>/<配置>/bin/*.dll      ← Qt 运行时，由 windeployqt 拷入
#   <build>/Wow-<编译器>-<架构>/<配置>/bin/*.pdb
#   <build>/Wow-<编译器>-<架构>/<配置>/lib/            ← 若将来拆出库，放这里
#
#   例：out/build/msvc-x64-debug/Wow-msvc-x64/Debug/bin/Wow.exe
# ---------------------------------------------------------------------------
if(MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    set(WOW_COMPILER_TAG "clang-cl")
elseif(MSVC)
    set(WOW_COMPILER_TAG "msvc")
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    set(WOW_COMPILER_TAG "clang")
elseif(WIN32)
    set(WOW_COMPILER_TAG "mingw")
else()
    set(WOW_COMPILER_TAG "gcc")
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(WOW_PLATFORM_TAG "x64")
else()
    set(WOW_PLATFORM_TAG "x86")
endif()

set(WOW_OUTPUT_ROOT "${CMAKE_BINARY_DIR}/Wow-${WOW_COMPILER_TAG}-${WOW_PLATFORM_TAG}")

if(CMAKE_CONFIGURATION_TYPES)
    set(_wow_cfgs ${CMAKE_CONFIGURATION_TYPES})
else()
    set(_wow_cfgs ${CMAKE_BUILD_TYPE})
endif()

foreach(_cfg IN LISTS _wow_cfgs)
    string(TOUPPER "${_cfg}" _CFG)
    set(_bin "${WOW_OUTPUT_ROOT}/${_cfg}/bin")
    set(_lib "${WOW_OUTPUT_ROOT}/${_cfg}/lib")
    file(MAKE_DIRECTORY "${_bin}")
    file(MAKE_DIRECTORY "${_lib}")

    set_target_properties(Wow PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_${_CFG} "${_bin}"
        LIBRARY_OUTPUT_DIRECTORY_${_CFG} "${_lib}"
        ARCHIVE_OUTPUT_DIRECTORY_${_CFG} "${_lib}"
        PDB_OUTPUT_DIRECTORY_${_CFG} "${_bin}"
        COMPILE_PDB_OUTPUT_DIRECTORY_${_CFG} "${_bin}")
endforeach()

# ---------------------------------------------------------------------------
# Windows：构建后自动把 Qt 运行时 DLL 拷到 exe 同目录（windeployqt）
#   windeployqt 的位置不写死：从 Qt6::qmake 所在目录推出来
# ---------------------------------------------------------------------------
if(WIN32)
    get_target_property(_wow_qmake Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(_wow_qt_bin "${_wow_qmake}" DIRECTORY)

    find_program(WOW_WINDEPLOYQT NAMES windeployqt windeployqt6
        HINTS "${_wow_qt_bin}" NO_DEFAULT_PATH)
    if(NOT WOW_WINDEPLOYQT)
        find_program(WOW_WINDEPLOYQT NAMES windeployqt windeployqt6)
    endif()

    if(WOW_WINDEPLOYQT)
        set(_wow_deploy_args
            --no-translations
            --no-system-d3d-compiler
            --dir "$<TARGET_FILE_DIR:Wow>"
            "$<TARGET_FILE:Wow>")
        if(MINGW)
            # MinGW 套件还需要 libgcc / libstdc++ / libwinpthread 这几个运行时 DLL
            list(INSERT _wow_deploy_args 0 --compiler-runtime)
        endif()

        add_custom_command(TARGET Wow POST_BUILD
            COMMAND "${WOW_WINDEPLOYQT}" ${_wow_deploy_args}
            COMMENT "windeployqt: 把 Qt 运行时 DLL 复制到 $<TARGET_FILE_DIR:Wow>"
            VERBATIM)
    else()
        message(WARNING "没找到 windeployqt，构建后不会自动复制 Qt DLL")
    endif()
endif()

# ---------------------------------------------------------------------------
# 配置摘要
# ---------------------------------------------------------------------------
message(STATUS "Wow ${PROJECT_VERSION}")
message(STATUS "  编译器      : ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "  C++ 标准    : ${CMAKE_CXX_STANDARD}")
message(STATUS "  目标架构    : ${WOW_PLATFORM_TAG}（指针 ${CMAKE_SIZEOF_VOID_P} 字节）")
message(STATUS "  Qt          : ${Qt6_VERSION} -> ${Qt6_DIR}")
message(STATUS "  源码目录    : ${WOW_SOURCE_DIR}")
message(STATUS "  产物目录    : ${WOW_OUTPUT_ROOT}/<配置>/bin")
