find_package(PkgConfig QUIET)

if(PKG_CONFIG_FOUND)
    pkg_check_modules(GLIB QUIET IMPORTED_TARGET glib-2.0 gobject-2.0)
endif()
if(TARGET PkgConfig::GLIB)
    set(GLIB_TARGET PkgConfig::GLIB)
    set(GLIB_INCLUDE_DIRS "")
else()
    find_path(GLIB_INCLUDE_DIR glib.h PATH_SUFFIXES glib-2.0 REQUIRED)
    find_path(GLIBCONFIG_INCLUDE_DIR glibconfig.h PATH_SUFFIXES glib-2.0/include lib/glib-2.0/include REQUIRED)
    find_library(GLIB_LIBRARY NAMES glib-2.0 REQUIRED)
    find_library(GOBJECT_LIBRARY NAMES gobject-2.0 REQUIRED)
    set(GLIB_INCLUDE_DIRS ${GLIB_INCLUDE_DIR} ${GLIBCONFIG_INCLUDE_DIR})
    set(GLIB_TARGET ${GLIB_LIBRARY} ${GOBJECT_LIBRARY})
endif()

find_package(json-c CONFIG QUIET)
if(TARGET json-c::json-c)
    set(JSON_C_TARGET json-c::json-c)
    set(JSON_C_INCLUDE_DIRS "")
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(JSON_C REQUIRED IMPORTED_TARGET json-c)
    set(JSON_C_TARGET PkgConfig::JSON_C)
    set(JSON_C_INCLUDE_DIRS "")
endif()

file(GLOB MYPAINT_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/libmypaint/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/libmypaint/glib/*.c
)

add_library(mypaint STATIC ${MYPAINT_SOURCES})
set_target_properties(mypaint PROPERTIES LINKER_LANGUAGE C)

target_include_directories(mypaint PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libmypaint
    ${GLIB_INCLUDE_DIRS}
    ${JSON_C_INCLUDE_DIRS}
)
target_link_libraries(mypaint PUBLIC
    ${GLIB_TARGET}
    ${JSON_C_TARGET}
    $<$<NOT:$<BOOL:${WIN32}>>:m>
)
if(NOT MSVC)
    target_compile_options(mypaint PRIVATE -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers -Wno-unknown-pragmas)
endif()

file(GLOB PLUTOVG_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/plutovg/*.c
)

add_library(plutovg STATIC ${PLUTOVG_SOURCES})
set_target_properties(plutovg PROPERTIES
    LINKER_LANGUAGE C
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
)
target_include_directories(plutovg PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/plutovg
)
target_compile_definitions(plutovg
    PUBLIC PLUTOVG_BUILD_STATIC
    PRIVATE PLUTOVG_BUILD PLUTOVG_DISABLE_FONT_FACE_CACHE_LOAD PLUTOVG_DISABLE_IMAGE_WRITE
)
target_link_libraries(plutovg PUBLIC
    $<$<NOT:$<BOOL:${WIN32}>>:m>
)
if(NOT MSVC)
    target_compile_options(plutovg PRIVATE -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers)
endif()

add_library(libgolden STATIC
    canvas.cpp
    brush.cpp
    undo_stack.cpp
    eraser.cpp
    flood_fill.cpp
    eyedropper.cpp
    layer.cpp
    layer_stack.cpp
    selection.cpp
    shapes.cpp
    stickers.cpp
    effects.cpp
    mypaint_engine.cpp
)

target_include_directories(libgolden PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/libmypaint>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/plutovg>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(libgolden PUBLIC mypaint plutovg)
if(NOT MSVC)
    target_compile_options(libgolden PRIVATE -Wall -Wextra)
endif()
