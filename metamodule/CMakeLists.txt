cmake_minimum_required(VERSION 3.22)

# Path to the MetaModule plugin SDK. Set with -DMETAMODULE_SDK_DIR=... or the
# METAMODULE_SDK_DIR environment variable; falls back to ../../metamodule-plugin-sdk
# (i.e. a sibling of this repo).
if(NOT "${METAMODULE_SDK_DIR}" STREQUAL "")
    message("METAMODULE_SDK_DIR set by CMake variable ${METAMODULE_SDK_DIR}")
elseif(DEFINED ENV{METAMODULE_SDK_DIR})
    set(METAMODULE_SDK_DIR "$ENV{METAMODULE_SDK_DIR}")
    message("METAMODULE_SDK_DIR set by environment variable ${METAMODULE_SDK_DIR}")
else()
    set(METAMODULE_SDK_DIR "${CMAKE_CURRENT_LIST_DIR}/../../metamodule-plugin-sdk")
    message("METAMODULE_SDK_DIR set to default: ${METAMODULE_SDK_DIR}")
endif()

include(${METAMODULE_SDK_DIR}/plugin.cmake)

project(IntelMetaModulePlugin
    VERSION 2.0.0
    DESCRIPTION "Intel for MetaModule"
    LANGUAGES C CXX ASM
)

add_library(Intel STATIC)

# The VCV Rack sources are used unchanged, from the repo's own src/ folder.
# (src/Intel.cpp has #ifdef METAMODULE blocks that swap the custom
# NanoVG widgets for stock ones; the SDK defines METAMODULE automatically.)
set(SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/..)

target_sources(Intel PRIVATE
    ${SOURCE_DIR}/src/plugin.cpp
    ${SOURCE_DIR}/src/Intel.cpp
)

# src/ for the plugin's own headers, this folder for mm_widgets.hpp
target_include_directories(Intel PRIVATE
    ${SOURCE_DIR}/src
    ${CMAKE_CURRENT_LIST_DIR}
)

set_property(TARGET Intel PROPERTY CXX_STANDARD 17)

if("${INSTALL_DIR}" STREQUAL "")
    set(INSTALL_DIR ${CMAKE_CURRENT_LIST_DIR}/../metamodule-plugins)
endif()

create_plugin(
    SOURCE_LIB      Intel                                   # cmake target above
    PLUGIN_NAME     Intel                                   # must match the "slug" in plugin.json
    PLUGIN_JSON     ${SOURCE_DIR}/plugin.json                       # the same file VCV Rack uses
    SOURCE_ASSETS   ${CMAKE_CURRENT_LIST_DIR}/assets                # PNGs (res/*.svg -> assets/*.png)
    DESTINATION     ${INSTALL_DIR}                                  # where the .mmplugin is written
)
