cmake_minimum_required(VERSION 3.20)

project(goldenPaint VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
    add_compile_definitions(NOMINMAX _USE_MATH_DEFINES)
endif()

option(BUILD_TESTING "Build automated test suite" ON)

add_subdirectory(src/core)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/app/CMakeLists.txt")
    add_subdirectory(src/app)
endif()

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()

if(TARGET goldenPaint)
    install(TARGETS goldenPaint RUNTIME DESTINATION bin)
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE"
        "${CMAKE_CURRENT_SOURCE_DIR}/THIRD_PARTY"
        DESTINATION share/licenses/goldenPaint
    )
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/app/assets/LICENSE"
        DESTINATION share/licenses/goldenPaint RENAME LICENSE.phosphor-icons)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/core/libmypaint/COPYING"
        DESTINATION share/licenses/goldenPaint RENAME LICENSE.libmypaint)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/core/brushes/LICENSE"
        DESTINATION share/licenses/goldenPaint RENAME LICENSE.mypaint-brushes)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/core/brushes/NOTICE"
        DESTINATION share/licenses/goldenPaint RENAME NOTICE.mypaint-brushes)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/core/plutovg/LICENSE"
        DESTINATION share/licenses/goldenPaint RENAME LICENSE.plutovg)

    if(UNIX AND NOT APPLE)
        install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/io.github.goldenPaint.GoldenPaint.desktop"
            DESTINATION share/applications
        )
        install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/io.github.goldenPaint.GoldenPaint.metainfo.xml"
            DESTINATION share/metainfo
        )
        install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/io.github.goldenPaint.GoldenPaint.svg"
            DESTINATION share/icons/hicolor/scalable/apps
        )
        install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/io.github.goldenPaint.GoldenPaint.png"
            DESTINATION share/icons/hicolor/512x512/apps
        )
        foreach(_icon_size 16 24 32 48 64 128 256)
            install(FILES
                "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/icons/${_icon_size}x${_icon_size}/io.github.goldenPaint.GoldenPaint.png"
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
endif()

set(CPACK_PACKAGE_NAME "goldenPaint")
set(CPACK_PACKAGE_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CPACK_PACKAGE_VENDOR "goldenPaint")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Open-source 2D image and pixel art editor with layers")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_VERSION_MAJOR "1")
set(CPACK_PACKAGE_VERSION_MINOR "0")
set(CPACK_PACKAGE_VERSION_PATCH "0")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "goldenPaint")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_EXECUTABLES "goldenPaint" "Golden Paint")
set(CPACK_NSIS_DISPLAY_NAME "Golden Paint")
set(CPACK_NSIS_PACKAGE_NAME "Golden Paint")
set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
set(CPACK_NSIS_MODIFY_PATH OFF)
set(CPACK_DEBIAN_PACKAGE_NAME "goldenpaint")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "goldenPaint contributors <noreply@github.com>")
set(CPACK_DEBIAN_PACKAGE_SECTION "graphics")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_DEPENDS "qt6-image-formats-plugins, qml6-module-qtquick, qml6-module-qtquick-controls, qml6-module-qtquick-layouts, qml6-module-qtquick-templates, qml6-module-qtqml-workerscript, hicolor-icon-theme")
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
if(WIN32)
    set(CPACK_NSIS_MUI_ICON "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/windows/GoldenPaint.ico")
    set(CPACK_NSIS_MUI_UNIICON "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/windows/GoldenPaint.ico")
endif()

include(CPack)
