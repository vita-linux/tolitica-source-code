cmake_minimum_required(VERSION 3.16)

project(tolitica-AntiSurveillance VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
set(QT_VERSION_MAJOR 6)

set(PROJECT_SOURCES
    main.cpp
    widget.cpp
    widget.h
    widget.ui
    iconbutton.h
    iconbutton.cpp
    iconPanel.cpp
    iconPanel.h
    gnrlBtn.cpp
    gnrlBtn.h
    panelAnim.cpp
    panelAnim.h
    dockButton.cpp
    dockButton.h
    toggleSwitch.cpp
    toggleSwitch.h

    # SUB-STACKS
    homeCard.cpp
    homeCard.h
    hardenCard.cpp
    hardenCard.h
    xrayBackupCard.cpp
    xrayBackupCard.h

    # PAGES INSIDE SUB-STACKS
    H_SP_gnrlSettings.cpp
    H_SP_gnrlSettings.h

    # FLATPAK CHECKER
    just-test/flatpakChecker.cpp
    just-test/flatpakChecker.h

    # QRC FILES (UI-Elements)
    visualElements.qrc
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(tolitica-AntiSurveillance
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET tolitica-windows APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(tolitica-AntiSurveillance SHARED
            ${PROJECTS_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(tolitica-AntiSurveillance
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(tolitica-AntiSurveillance PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
# target_include_directories(tolitica-AntiSurveillance PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/just-test)

if(${Qt6_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.tolitica-windows)
endif()
set_target_properties(tolitica-AntiSurveillance PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.$
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS tolitica-AntiSurveillance
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(tolitica-AntiSurveillance)
endif()

#[[
  This is a block comment.
  You can write as many lines here as you want.
  CMake will completely ignore everything inside these brackets.
]]
