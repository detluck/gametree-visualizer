cmake_minimum_required(VERSION 3.16)

project(GameTreeVisualizer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Qml Gui Svg QuickControls2)

if(APPLE)
  foreach(_target WrapOpenGL::WrapOpenGL Qt6::Gui Qt6::OpenGL)
    if(TARGET ${_target})
      get_target_property(_libs ${_target} INTERFACE_LINK_LIBRARIES)
      if(_libs)
        list(REMOVE_ITEM _libs "-framework AGL" "AGL")
        set_target_properties(${_target} PROPERTIES INTERFACE_LINK_LIBRARIES "${_libs}")
      endif()
    endif()
  endforeach()
endif()

qt_policy(SET QTP0001 NEW)

set(PROJECT_SOURCES
    main.cpp
    cpp/core/gamecontroller.cpp
    cpp/core/gamecontroller.h
    cpp/game/othellostate.cpp
    cpp/game/othellostate.h
    cpp/model/gametreemodel.cpp
    cpp/model/gametreemodel.h
    cpp/model/othelloboardmodel.cpp
    cpp/model/othelloboardmodel.h
    cpp/algorithms/igametreealgorithm.h
    cpp/algorithms/minimax.cpp
    cpp/algorithms/minimax.h
    cpp/algorithms/mcts.cpp
    cpp/algorithms/mcts.h
)

qt_add_executable(gametree-visualizer MACOSX_BUNDLE
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
)

# QML Module
qt_add_qml_module(gametree-visualizer
    URI GameTreeVisualizer
    VERSION 1.0
    QML_FILES
        Main.qml
        ui/components/AlgoSelector.qml
        ui/components/BoardPanel.qml
        ui/components/GameStatsCard.qml
        ui/components/OthelloBoard.qml
        ui/components/SearchTreeCanvas.qml
        ui/components/StatusBar.qml
        ui/components/StyledButton.qml
        ui/components/StyledSlider.qml
        ui/components/StyledText.qml
        ui/components/Toaster.qml
        ui/components/TopBar.qml
        ui/components/SpeedSlider.qml
        ui/components/StyledIcon.qml
        ui/theme/Theme.qml
    RESOURCES
        ui/theme/qmldir
        ui/assets/fonts/JetBrainsMono-Bold.ttf
        ui/assets/fonts/JetBrainsMono-Regular.ttf
        ui/assets/svgs/clean.svg
        ui/assets/svgs/dark.svg
        ui/assets/svgs/error.svg
        ui/assets/svgs/light.svg
        ui/assets/svgs/status.svg
        ui/assets/svgs/warning.svg
)

target_include_directories(gametree-visualizer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp/core
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp/game
    ${CMAKE_CURRENT_SOURCE_DIR}/cpp/model
)

target_link_libraries(gametree-visualizer PRIVATE
    Qt6::Quick
    Qt6::Qml
    Qt6::Gui
    Qt6::Svg
    Qt6::QuickControls2
)

set_target_properties(gametree-visualizer PROPERTIES
    WIN32_EXECUTABLE TRUE
)

install(TARGETS gametree-visualizer
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)

if(NOT EMSCRIPTEN)
  qt_generate_deploy_qml_app_script(
        TARGET gametree-visualizer
        OUTPUT_SCRIPT deploy_qml_script
    )
  install(SCRIPT ${deploy_qml_script})
endif()

qt_finalize_executable(gametree-visualizer)
