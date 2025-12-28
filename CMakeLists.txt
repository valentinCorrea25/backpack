cmake_minimum_required(VERSION 3.31)
project(backpack)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 3.3 REQUIRED)

set(MACOSX_BUNDLE_ICON_FILE AppIcon.icns)
set(APP_ICON "${CMAKE_CURRENT_SOURCE_DIR}/AppIcon.icns")
set(STATUS_ICON "${CMAKE_CURRENT_SOURCE_DIR}/statusicon.png")

set_source_files_properties(${APP_ICON} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
set_source_files_properties(${STATUS_ICON} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")

add_executable(backpack MACOSX_BUNDLE WIN32
        main.mm
        imgui/imgui.cpp
        imgui/imgui_draw.cpp
        imgui/imgui_tables.cpp
        imgui/imgui_widgets.cpp
        imgui/backends/imgui_impl_glfw.cpp
        imgui/backends/imgui_impl_opengl3.cpp
        clipboardController.h
        MacOsConfigs.h
        keyboardController.h
        WindowController.h
        ${APP_ICON}
        ${STATUS_ICON}
)

set_target_properties(backpack PROPERTIES
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.valentin.backpack"
        MACOSX_BUNDLE_BUNDLE_NAME "Backpack"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist"
        MACOSX_BUNDLE_ICON_FILE "AppIcon.icns"
)

target_include_directories(backpack PRIVATE imgui imgui/backends)

target_link_libraries(backpack glfw
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework Carbon"
)

if(WIN32 AND NOT MSVC)
    target_link_options(backpack PRIVATE -mwindows)
endif()

include(CPack)