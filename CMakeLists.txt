cmake_minimum_required(VERSION 3.16)

project(qt6_6 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(qt6_6
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    worker.h
    worker.cpp
)
target_include_directories(qt6_6  PRIVATE 
    "${CMAKE_SOURCE_DIR}/gts/inc"
    )
target_link_libraries(qt6_6 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets  
    "${CMAKE_SOURCE_DIR}/gts/inc/gts.lib"
)

set_target_properties(qt6_6 PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE FALSE
)

include(GNUInstallDirs)
install(TARGETS qt6_6
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
add_custom_command(TARGET qt6_6 POST_BUILD
	COMMAND "${CMAKE_COMMAND}" -E copy_if_different
	"${CMAKE_SOURCE_DIR}/gts/src/gts.dll"
	"$<TARGET_FILE_DIR:qt6_6>"	
)
