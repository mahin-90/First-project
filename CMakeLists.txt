cmake_minimum_required(VERSION 3.16)
project(GPATracker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)
qt_standard_project_setup()

qt_add_executable(GPATracker
    main.cpp
    core/models.h
    core/gpa.h
    core/gpa.cpp
    core/suggestion.h
    core/suggestion.cpp
    data/repository.h
    data/filerepository.h
    data/filerepository.cpp
    data/sqlrepository.h
    data/sqlrepository.cpp
    ui/loginwindow.h
    ui/loginwindow.cpp
    ui/theme.h
    ui/dashboard.h
    ui/dashboard.cpp
    ui/marksdialog.h
    ui/marksdialog.cpp
    ui/passworddialog.h
    ui/passworddialog.cpp
    ui/admindialog.h
    ui/admindialog.cpp
    ui/resultsdialog.h
    ui/resultsdialog.cpp
)

target_link_libraries(GPATracker PRIVATE Qt6::Widgets Qt6::Sql)

set_target_properties(GPATracker PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
qt_add_resources(GPATracker "icons"
    PREFIX "/"
    BASE icons
    FILES icons/gpatracker.png
)

if(WIN32)
    target_sources(GPATracker PRIVATE icons/app.rc)
endif()

if(APPLE)
    target_sources(GPATracker PRIVATE icons/gpatracker.icns)
    set_source_files_properties(icons/gpatracker.icns PROPERTIES
        MACOSX_PACKAGE_LOCATION Resources)
    set_target_properties(GPATracker PROPERTIES
        MACOSX_BUNDLE_ICON_FILE gpatracker.icns)
endif()