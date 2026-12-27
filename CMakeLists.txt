cmake_minimum_required(VERSION 3.22)
project(goldenPaint VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

if(MSVC)
    add_compile_options(/utf-8)
    add_compile_definitions(NOMINMAX _USE_MATH_DEFINES)
endif()

option(BUILD_TESTING "Build automated test suite" ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Svg Xml PrintSupport)
if(BUILD_TESTING)
    find_package(Qt6 REQUIRED COMPONENTS Test)
endif()

# Cross-platform libzip discovery (vcpkg CONFIG on Windows, pkg-config on Linux/Flatpak)
find_package(libzip CONFIG QUIET)
if(TARGET libzip::zip)
    set(GOLDEN_LIBZIP_TARGET libzip::zip)
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(LIBZIP REQUIRED IMPORTED_TARGET libzip)
    set(GOLDEN_LIBZIP_TARGET PkgConfig::LIBZIP)
endif()

add_library(krita_engine STATIC
    src/krita_engine/krita_document.h
    src/krita_engine/krita_document.cpp
    src/krita_engine/krita_brush_engine.h
    src/krita_engine/krita_brush_engine.cpp
    src/krita_engine/krita_shapes.h
    src/krita_engine/krita_shapes.cpp
    src/krita_engine/krita_filters.h
    src/krita_engine/krita_filters.cpp
    src/krita_engine/krita_ora_io.h
    src/krita_engine/krita_ora_io.cpp
    src/krita_engine/krita_stickers.h
    src/krita_engine/krita_stickers.cpp
)
target_include_directories(krita_engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(krita_engine PUBLIC Qt6::Core Qt6::Gui Qt6::Xml ${GOLDEN_LIBZIP_TARGET})
if(NOT MSVC)
    target_compile_options(krita_engine PRIVATE -Wall -Wextra)
endif()

add_library(goldenpaint_ui STATIC
    src/ui/paint3d_canvas.h
    src/ui/paint3d_canvas.cpp
    src/ui/paint3d_widgets.h
    src/ui/paint3d_widgets.cpp
    src/ui/paint3d_mainwindow.h
    src/ui/paint3d_mainwindow.cpp
)
target_include_directories(goldenpaint_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(goldenpaint_ui PUBLIC
    krita_engine
    Qt6::Widgets
    Qt6::Svg
    Qt6::PrintSupport
)
if(NOT MSVC)
    target_compile_options(goldenpaint_ui PRIVATE -Wall -Wextra)
endif()

set(GOLDEN_APP_SOURCES src/main.cpp resources.qrc)
if(WIN32)
    list(APPEND GOLDEN_APP_SOURCES packaging/windows/goldenPaint.rc)
endif()

add_executable(goldenPaint WIN32 ${GOLDEN_APP_SOURCES})
target_link_libraries(goldenPaint PRIVATE goldenpaint_ui)
if(NOT MSVC)
    target_compile_options(goldenPaint PRIVATE -Wall -Wextra)
endif()

if(BUILD_TESTING)
    enable_testing()
    add_executable(test_krita_engine tests/test_krita_engine.cpp)
    target_link_libraries(test_krita_engine PRIVATE krita_engine Qt6::Test)
    if(NOT MSVC)
        target_compile_options(test_krita_engine PRIVATE -Wall -Wextra)
    endif()
    add_test(NAME test_krita_engine COMMAND test_krita_engine)

    add_executable(test_ui_full tests/test_ui_full.cpp resources.qrc)
    target_link_libraries(test_ui_full PRIVATE goldenpaint_ui Qt6::Test)
    if(NOT MSVC)
        target_compile_options(test_ui_full PRIVATE -Wall -Wextra)
    endif()
    add_test(NAME test_ui_full COMMAND test_ui_full)

    add_executable(bug_hunter tests/bug_hunter_fuzzer.cpp resources.qrc)
    target_link_libraries(bug_hunter PRIVATE goldenpaint_ui Qt6::Test)
    if(NOT MSVC)
        target_compile_options(bug_hunter PRIVATE -Wall -Wextra)
    endif()
endif()

# Install rules (Linux, Flatpak, AppImage, Arch, DEB, RPM, Windows)
install(TARGETS goldenPaint RUNTIME DESTINATION bin)
install(FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE"
    "${CMAKE_CURRENT_SOURCE_DIR}/THIRD_PARTY.md"
    DESTINATION share/licenses/goldenPaint
)

if(UNIX AND NOT APPLE)
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/packaging/linux/io.github.goldenPaint.GoldenPaint.desktop"
        DESTINATION share/applications
    )
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/packaging/linux/io.github.goldenPaint.GoldenPaint.metainfo.xml"
        DESTINATION share/metainfo
    )
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/packaging/linux/io.github.goldenPaint.GoldenPaint.svg"
        DESTINATION share/icons/hicolor/scalable/apps
    )
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/packaging/linux/io.github.goldenPaint.GoldenPaint.png"
        DESTINATION share/icons/hicolor/512x512/apps
    )
    foreach(_icon_size 16 24 32 48 64 128 256)
        install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/packaging/linux/icons/${_icon_size}x${_icon_size}/io.github.goldenPaint.GoldenPaint.png"
            DESTINATION "share/icons/hicolor/${_icon_size}x${_icon_size}/apps"
        )
    endforeach()
endif()

if(WIN32 AND DEFINED GOLDEN_WINDOWS_DEPLOY_DIR AND EXISTS "${GOLDEN_WINDOWS_DEPLOY_DIR}")
    install(DIRECTORY "${GOLDEN_WINDOWS_DEPLOY_DIR}/"
        DESTINATION bin
        PATTERN "goldenPaint.exe" EXCLUDE
    )
endif()

# CPack configuration (Windows NSIS Setup.exe + ZIP, Linux DEB + RPM)
set(CPACK_PACKAGE_NAME "goldenPaint")
set(CPACK_PACKAGE_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CPACK_PACKAGE_VENDOR "goldenPaint")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Open-source 2D image and pixel art editor with Paint 3D UI and layers")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "goldenPaint")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_EXECUTABLES "goldenPaint" "Golden Paint")

# Windows NSIS installer
set(CPACK_NSIS_DISPLAY_NAME "Golden Paint")
set(CPACK_NSIS_PACKAGE_NAME "Golden Paint")
set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
set(CPACK_NSIS_MODIFY_PATH OFF)
if(WIN32)
    set(CPACK_NSIS_MUI_ICON "${CMAKE_CURRENT_SOURCE_DIR}/packaging/windows/GoldenPaint.ico")
    set(CPACK_NSIS_MUI_UNIICON "${CMAKE_CURRENT_SOURCE_DIR}/packaging/windows/GoldenPaint.ico")
endif()

# Debian/Ubuntu (.deb)
set(CPACK_DEBIAN_PACKAGE_NAME "goldenpaint")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "goldenPaint contributors <noreply@github.com>")
set(CPACK_DEBIAN_PACKAGE_SECTION "graphics")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_DEPENDS "qt6-image-formats-plugins, hicolor-icon-theme")
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)

# Fedora/openSUSE/RHEL (.rpm)
set(CPACK_RPM_PACKAGE_NAME "goldenpaint")
set(CPACK_RPM_PACKAGE_LICENSE "GPLv3+")
set(CPACK_RPM_PACKAGE_GROUP "Applications/Multimedia")
set(CPACK_RPM_PACKAGE_AUTOREQ ON)
set(CPACK_RPM_FILE_NAME RPM-DEFAULT)

include(CPack)
