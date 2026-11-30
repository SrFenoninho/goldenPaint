cmake_minimum_required(VERSION 3.20)

project(golden_paint VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Compilar suite de testes automatizados" ON)

add_subdirectory(src/core)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/app/CMakeLists.txt")
    add_subdirectory(src/app)
endif()

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()

if(TARGET golden_paint)
    install(TARGETS golden_paint RUNTIME DESTINATION bin)
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE"
        "${CMAKE_CURRENT_SOURCE_DIR}/THIRD_PARTY"
        DESTINATION share/licenses/golden_paint
    )
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/app/assets/LICENSE"
        DESTINATION share/licenses/golden_paint RENAME LICENSE.phosphor-icons)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/core/libmypaint/COPYING"
        DESTINATION share/licenses/golden_paint RENAME LICENSE.libmypaint)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/core/brushes/LICENSE"
        DESTINATION share/licenses/golden_paint RENAME LICENSE.mypaint-brushes)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/core/plutovg/LICENSE"
        DESTINATION share/licenses/golden_paint RENAME LICENSE.plutovg)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/app/assets/stickers/LICENSE"
        DESTINATION share/licenses/golden_paint RENAME LICENSE.noto-emoji)

    if(UNIX AND NOT APPLE)
        install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/io.github.golden_paint.GoldenPaint.desktop"
            DESTINATION share/applications
        )
        install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/io.github.golden_paint.GoldenPaint.metainfo.xml"
            DESTINATION share/metainfo
        )
        install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/io.github.golden_paint.GoldenPaint.svg"
            DESTINATION share/icons/hicolor/scalable/apps
        )
        install(FILES
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/io.github.golden_paint.GoldenPaint.png"
            DESTINATION share/icons/hicolor/512x512/apps
        )
        foreach(_icon_size 16 24 32 48 64 128 256)
            install(FILES
                "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/linux/icons/${_icon_size}x${_icon_size}/io.github.golden_paint.GoldenPaint.png"
                DESTINATION "share/icons/hicolor/${_icon_size}x${_icon_size}/apps"
            )
        endforeach()
    endif()

    if(WIN32 AND DEFINED GOLDEN_WINDOWS_DEPLOY_DIR AND EXISTS "${GOLDEN_WINDOWS_DEPLOY_DIR}")
        install(DIRECTORY "${GOLDEN_WINDOWS_DEPLOY_DIR}/"
            DESTINATION bin
            PATTERN "golden_paint.exe" EXCLUDE
        )
    endif()
endif()

set(CPACK_PACKAGE_NAME "golden_paint")
set(CPACK_PACKAGE_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CPACK_PACKAGE_VENDOR "golden_paint")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Editor de imagem 2D com camadas e arte de píxeis")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_VERSION_MAJOR "1")
set(CPACK_PACKAGE_VERSION_MINOR "0")
set(CPACK_PACKAGE_VERSION_PATCH "0")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "golden_paint")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_EXECUTABLES "golden_paint" "Golden Paint")
set(CPACK_NSIS_DISPLAY_NAME "Golden Paint")
set(CPACK_NSIS_PACKAGE_NAME "Golden Paint")
set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
set(CPACK_NSIS_MODIFY_PATH OFF)
if(WIN32)
    set(CPACK_NSIS_MUI_ICON "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/windows/GoldenPaint.ico")
    set(CPACK_NSIS_MUI_UNIICON "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/windows/GoldenPaint.ico")
endif()
set(CPACK_NSIS_CREATE_ICONS_EXTRA
    "CreateShortCut '$SMPROGRAMS\\\\$STARTMENU_FOLDER\\\\Golden Paint.lnk' '$INSTDIR\\\\bin\\\\golden_paint.exe'")
set(CPACK_NSIS_DELETE_ICONS_EXTRA
    "Delete '$SMPROGRAMS\\\\$MUI_TEMP\\\\Golden Paint.lnk'")

include(CPack)
