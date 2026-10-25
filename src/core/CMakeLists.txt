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
)

target_include_directories(libgolden PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_options(libgolden PRIVATE -Wall -Wextra)
