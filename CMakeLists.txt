cmake_minimum_required(VERSION 3.21)
project(phos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2)
qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(phos src/main.cc)


qt_add_qml_module(phos
    URI Phos
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/FileTree.qml
        qml/Editor.qml
        qml/EditorTabs.qml
        qml/ThemePicker.qml
        qml/SettingsPopup.qml
    SOURCES
        include/vault.h
        include/theme_manager.h
        include/markdown_highlighter.h
        include/latex_renderer.h
    RESOURCES
        assets/icons/square-pen.svg
        assets/icons/folder-plus.svg
        assets/icons/chevrons-down-up.svg
        assets/icons/palette.svg
        assets/icons/folder.svg
        assets/icons/folder-open.svg
        assets/icons/settings.svg
)

target_include_directories(phos PRIVATE include)
target_link_libraries(phos PRIVATE Qt6::Quick Qt6::QuickControls2)
