# Minimal headless unit tests for the new modules. The test executables link only
# Qt6::Gui and the pure module sources, so they do not need a display or a
# QGuiApplication.

find_package(Qt6 REQUIRED COMPONENTS Gui Widgets)

add_executable(test_coloradjuster
    test_coloradjuster.cpp
    ${CMAKE_SOURCE_DIR}/src/color/coloradjuster.cpp)

target_include_directories(test_coloradjuster PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_coloradjuster PRIVATE Qt6::Gui)

add_test(NAME coloradjuster COMMAND test_coloradjuster)

# OCR pure logic: layout analyzer + image preprocessor (no Tesseract engine).
add_executable(test_ocr
    test_ocr.cpp
    ${CMAKE_SOURCE_DIR}/src/ocr/ocrlayoutanalyzer.cpp
    ${CMAKE_SOURCE_DIR}/src/ocr/ocrpreprocessor.cpp)

target_include_directories(test_ocr PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_ocr PRIVATE Qt6::Gui)

add_test(NAME ocr COMMAND test_ocr)

# Eraser tool: identity, sizing and hit-region geometry (Q_OBJECT requires moc).
add_executable(test_eraser
    test_eraser.cpp
    ${CMAKE_SOURCE_DIR}/src/tools/eraser/erasertool.cpp
    ${CMAKE_SOURCE_DIR}/src/tools/abstractpathtool.cpp
    ${CMAKE_SOURCE_DIR}/src/tools/capturetool.h
    ${CMAKE_SOURCE_DIR}/src/tools/capturecontext.cpp
    ${CMAKE_SOURCE_DIR}/src/core/capturerequest.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/colorutils.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/pathinfo.cpp)

set_target_properties(test_eraser PROPERTIES AUTOMOC ON)
target_include_directories(test_eraser PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_compile_definitions(test_eraser PRIVATE APP_PREFIX="/usr")
target_link_libraries(test_eraser PRIVATE Qt6::Gui Qt6::Widgets)

add_test(NAME eraser COMMAND test_eraser)
