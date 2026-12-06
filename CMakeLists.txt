cmake_minimum_required(VERSION 3.25)
project(CoordinateConverter VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    enable_language(OBJCXX)
    set(CMAKE_OBJCXX_STANDARD 20)
    set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)
endif()
include(CTest)
add_library(coordinates src/coordinates.cpp)
target_include_directories(coordinates PUBLIC src)
set(IMSHELL_FILE_DIALOGS OFF CACHE BOOL "" FORCE)
add_subdirectory(external/imshell EXCLUDE_FROM_ALL)
imshell_embed_fonts(${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts)
set(imgui_sources
    ${IMSHELL_IMGUI_DIR}/imgui.cpp
    ${IMSHELL_IMGUI_DIR}/imgui_draw.cpp
    ${IMSHELL_IMGUI_DIR}/imgui_tables.cpp
    ${IMSHELL_IMGUI_DIR}/imgui_widgets.cpp)
if(IOS)
    add_executable(pocket_tasks MACOSX_BUNDLE src/ios_main.mm src/selectable_text_ios.mm src/coordinate_ui.cpp ${imgui_sources})
    target_link_libraries(pocket_tasks PRIVATE "-framework CoreGraphics")
    set(APP_BUNDLE_ID "dev.example.pockettasks" CACHE STRING "Registered Apple bundle ID")
    set(APP_BUILD_NUMBER "1" CACHE STRING "iOS build number")
    set_target_properties(pocket_tasks PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/ios/Info.plist.in
        MACOSX_BUNDLE_GUI_IDENTIFIER ${APP_BUNDLE_ID}
        XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER ${APP_BUNDLE_ID}
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
        XCODE_ATTRIBUTE_CODE_SIGN_STYLE Automatic
        XCODE_GENERATE_SCHEME YES
        XCODE_ATTRIBUTE_GENERATE_INFOPLIST_FILE NO)
    target_compile_options(pocket_tasks PRIVATE "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>")
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTK4 REQUIRED IMPORTED_TARGET gtk4)
    add_executable(pocket_tasks src/main.cpp src/selectable_text_linux.cpp src/coordinate_ui.cpp ${imgui_sources})
    target_link_libraries(pocket_tasks PRIVATE PkgConfig::GTK4)
endif()
target_sources(pocket_tasks PRIVATE ${EMBEDDED_FONTS_FILE})
add_custom_command(TARGET pocket_tasks POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts/OFL.txt
        $<TARGET_FILE_DIR:pocket_tasks>/Lato-OFL.txt
    VERBATIM)
target_link_libraries(pocket_tasks PRIVATE coordinates imshell::imshell)
if(BUILD_TESTING AND NOT IOS)
    find_package(GTest 1.12 REQUIRED)
    add_executable(coordinates_test tests/coordinates_test.cpp)
    target_link_libraries(coordinates_test PRIVATE coordinates GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(coordinates_test)
    add_executable(text_selection_check EXCLUDE_FROM_ALL
        tests/text_selection_linux.cpp src/selectable_text_linux.cpp ${imgui_sources})
    target_include_directories(text_selection_check PRIVATE src)
    target_link_libraries(text_selection_check PRIVATE imshell::imshell PkgConfig::GTK4)
endif()
