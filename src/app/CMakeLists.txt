find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBZIP REQUIRED IMPORTED_TARGET libzip)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick QuickControls2)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

add_library(golden_ui STATIC
    canvas_item.h
    canvas_item.cpp
    image_io.h
    image_io.cpp
    ora_io.h
    ora_io.cpp
    qml.qrc
)

target_include_directories(golden_ui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(golden_ui PUBLIC
    libgolden
    PkgConfig::LIBZIP
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    Qt6::QuickControls2
)

add_executable(golden_paint
    main.cpp
)

target_link_libraries(golden_paint PRIVATE golden_ui)
