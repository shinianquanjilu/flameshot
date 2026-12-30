# Minimal headless unit tests for the new modules. The test executable links only
# Qt6::Gui and the pure ColorAdjuster source, so it does not need a display or
# a QGuiApplication.

find_package(Qt6 REQUIRED COMPONENTS Gui)

add_executable(test_coloradjuster
    test_coloradjuster.cpp
    ${CMAKE_SOURCE_DIR}/src/color/coloradjuster.cpp)

target_include_directories(test_coloradjuster PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_coloradjuster PRIVATE Qt6::Gui)

add_test(NAME coloradjuster COMMAND test_coloradjuster)
