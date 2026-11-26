find_package(libzip CONFIG QUIET)
if(TARGET libzip::zip)
    set(LIBZIP_TARGET libzip::zip)
elseif(TARGET libzip::libzip)
    set(LIBZIP_TARGET libzip::libzip)
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(LIBZIP REQUIRED IMPORTED_TARGET libzip)
    set(LIBZIP_TARGET PkgConfig::LIBZIP)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick QuickControls2 Widgets PrintSupport)
find_package(Qt6 QUIET COMPONENTS Svg)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

add_library(golden_ui STATIC
    app_setup.h
    app_setup.cpp
    file_dialog_provider.h
    file_dialog_provider.cpp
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
    ${LIBZIP_TARGET}
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    Qt6::QuickControls2
)
target_link_libraries(golden_ui PRIVATE
    Qt6::Widgets
    Qt6::PrintSupport
)

if(Qt6Svg_FOUND)
    target_link_libraries(golden_ui PUBLIC Qt6::Svg)
    target_compile_definitions(golden_ui PUBLIC GOLDEN_HAS_QTSVG=1)
endif()

set(GOLDEN_APP_SOURCES main.cpp)
if(WIN32)
    list(APPEND GOLDEN_APP_SOURCES "${CMAKE_SOURCE_DIR}/tools/packaging/windows/golden_paint.rc")
endif()

add_executable(golden_paint WIN32
    ${GOLDEN_APP_SOURCES}
)

target_link_libraries(golden_paint PRIVATE golden_ui Qt6::Widgets)

option(GOLDEN_BUILD_DEV_TOOLS "Compilar ferramentas auxiliares de desenvolvimento" OFF)
if(GOLDEN_BUILD_DEV_TOOLS)
    add_executable(gera_folha_contacto
        ${CMAKE_SOURCE_DIR}/tools/gera_folha_contacto.cpp
    )
    target_link_libraries(gera_folha_contacto PRIVATE libgolden Qt6::Core Qt6::Gui)
endif()
