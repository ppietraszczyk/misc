cmake_minimum_required(VERSION 3.16)
project(reflex2 LANGUAGES CXX)

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "/opt/pietraszczyk/" CACHE PATH "Katalog instalacji" FORCE)
endif()


set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Gamepad Multimedia PrintSupport)



if (UNIX)

add_executable(${PROJECT_NAME}
	about.cpp about.h
        dialog.cpp dialog.h
        html.cpp html.h
        main.cpp 
        mainwindow.cpp mainwindow.h
        message.cpp message.h
        patient.cpp patient.h
        timer.cpp timer.h
)

target_compile_definitions(${PROJECT_NAME} PRIVATE LINUX)
#execute_process(COMMAND bash -c "desktop-file-install --dir=/usr/share/applications ${CMAKE_SOURCE_DIR}/Reflex2.desktop")
#execute_process(COMMAND bash -c "update-desktop-database /usr/share/applications")

execute_process(COMMAND bash -c "desktop-file-install --dir=$HOME/.local/share/applications ${CMAKE_SOURCE_DIR}/Reflex2.desktop")
execute_process(COMMAND bash -c "#update-desktop-database ~/.local/share/applications")

endif (UNIX)

if (MINGW)

set(APP_ICON_RESOURCE_WINDOWS "${CMAKE_CURRENT_SOURCE_DIR}/about.rc")

add_executable(${PROJECT_NAME}
	about.cpp about.h
        dialog.cpp dialog.h
        html.cpp html.h
        main.cpp 
        mainwindow.cpp mainwindow.h
        message.cpp message.h
        patient.cpp patient.h
        timer.cpp timer.h
	${APP_ICON_RESOURCE_WINDOWS}
)

target_compile_definitions(${PROJECT_NAME} PRIVATE WINDOWS)

endif (MINGW)

set_target_properties(${PROJECT_NAME} PROPERTIES
	WIN32_EXECUTABLE TRUE
	LINUX_EXECUTABLE TRUE
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt::Core
    Qt::Gui
    Qt::Widgets
    Qt::Multimedia
    Qt::PrintSupport
    Qt::Gamepad
)

# Ustawienia instalacji
install(TARGETS ${PROJECT_NAME}
	RUNTIME DESTINATION ${PROJECT_NAME}
#    LIBRARY DESTINATION lib
#    ARCHIVE DESTINATION lib
)

# Instalacja dodatkowych plików (np. konfiguracyjnych)
#install(FILES Reflex2.desktop DESTINATION share/applications/)
#install(FILES wav/failstart.wav DESTINATION pietraszczyk/reflex/wav/)
#install(FILES wav/start.wav DESTINATION pietraszczyk/reflex/wav/)
install(FILES about.png DESTINATION ${PROJECT_NAME})
install(DIRECTORY "${CMAKE_SOURCE_DIR}/wav" DESTINATION ${PROJECT_NAME})




# Sekcja uninstall
configure_file(
    "${CMAKE_SOURCE_DIR}/cmake_uninstall.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake"
    IMMEDIATE @ONLY
)
add_custom_target(uninstall
    COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake
    COMMENT "Uninstalling..."
)
