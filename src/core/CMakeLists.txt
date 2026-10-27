find_package(PkgConfig REQUIRED)
pkg_check_modules(GLIB REQUIRED glib-2.0 gobject-2.0)
pkg_check_modules(JSON_C REQUIRED json-c)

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
    ${GLIB_LIBRARIES}
    ${JSON_C_LIBRARIES}
    m
)
target_compile_options(mypaint PRIVATE -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers -Wno-unknown-pragmas)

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
    mypaint_engine.cpp
)

target_include_directories(libgolden PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/libmypaint>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(libgolden PUBLIC mypaint)
target_compile_options(libgolden PRIVATE -Wall -Wextra)
