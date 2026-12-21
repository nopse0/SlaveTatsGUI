cmake_minimum_required(VERSION 3.24)
message("Using toolchain file ${CMAKE_TOOLCHAIN_FILE}.")

# This didn't work (recursion depth exceeded), so I am using a git-submodule now (sigh, but still better than copying)
#if(NOT CMAKE_MAXIMUM_RECURSION_DEPTH)
#  set(CMAKE_MAXIMUM_RECURSION_DEPTH 2000)
#endif()
#include(FetchContent)
#FetchContent_Declare(
#  slavetatsng_dep
#  GIT_REPOSITORY  https://github.com/nopse0/SlaveTatsNG.git
#  GIT_TAG 7a6f6625f7083eb61a5db32e845cd5363d04c1ab
#)
#FetchContent_MakeAvailable(slavetatsng_dep)

########################################################################################################################
## Define project
########################################################################################################################
project(
        SlaveTatsGUI-MCP
        VERSION 0.2.0
        DESCRIPTION "SlaveTats GUI (MCP version)."
        LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

add_subdirectory(extern/commonlibsse-ng)
target_compile_definitions(commonlib-shared PRIVATE SPDLOG_WCHAR_TO_UTF8_SUPPORT)
include(${CMAKE_CURRENT_SOURCE_DIR}/extern/commonlibsse-ng/cmake/CommonLibSSE.cmake)

set(PROJECT_FRIENDLY_NAME "SlaveTatsGUI-MCP")

configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/cmake/version.rc.in
        ${CMAKE_CURRENT_BINARY_DIR}/version.rc
        @ONLY)


set(headers_extern ${headers_extern}
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/config.h"
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/jcontainers_wrapper.h"
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/nioverride_impl.h"
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/nioverride_impl_current.h"
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/nioverride_impl_legacy.h"
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/nioverride_wrapper.h"
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/ni_node_override_lock.h"
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/skee_addresses.h"
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/SlaveTatsNG_Interface.h"
   "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include/utility.h"
)

set(sources_extern
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/src/config.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/src/jcontainers_wrapper.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/src/nioverride_impl_legacy.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/src/nioverride_wrapper.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/src/ni_node_override_lock.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/src/skee_addresses.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/src/utility.cpp"
)

set(sources ${sources_extern}
        ${CMAKE_CURRENT_BINARY_DIR}/version.rc)

set(headers ${headers} ${headers_extern}
    include/tattoo_field_db.h
	include/UI.h
    include/slavetats_util.h
    include/nioverride_utils.h
    include/imgui_utils.h
    include/model_and_views.h
    include/win_actor_editor.h
    include/win_field_editor.h
    include/combos.h
    include/editors.h
    include/win_inspector.h
	src/PCH.h
)

set(sources ${sources}
    src/tattoo_field_db.cpp
	src/main.cpp
    src/slavetats_util.cpp
    src/nioverride_utils.cpp
    src/imgui_utils.cpp
	src/UI.cpp
    src/model_and_views.cpp
    src/win_actor_editor.cpp
    src/win_field_editor.cpp
    src/combos.cpp
    src/editors.cpp
    src/win_inspector.cpp
)

########################################################################################################################
## Configure target DLL
########################################################################################################################
find_package(directxtk CONFIG REQUIRED)
find_package(magic_enum CONFIG REQUIRED)
find_package(xbyak CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(unofficial-hash-library)
find_path(SIMPLEINI_INCLUDE_DIRS "SimpleIni.h")


add_commonlibsse_plugin(${PROJECT_NAME} SOURCES ${headers} ${sources})
add_library("${PROJECT_NAME}::${PROJECT_NAME}" ALIAS "${PROJECT_NAME}")

#target_include_directories(${PROJECT_NAME}
#        PRIVATE
#        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
#        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/src>
#		$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/cmake>
#        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/cmake>
#        $<INSTALL_INTERFACE:src>)

target_include_directories(${PROJECT_NAME}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/extern/MCP>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/extern/SlaveTatsNG/include>)

target_link_libraries(${PROJECT_NAME}
        PRIVATE
		magic_enum::magic_enum
		xbyak::xbyak
		nlohmann_json::nlohmann_json
		unofficial::hash-library
)

target_precompile_headers(${PROJECT_NAME}
        PRIVATE
        src/PCH.h)
