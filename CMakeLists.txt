cmake_minimum_required(VERSION 3.16)

project(KotorLightsaberApp VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appKotorLightsaberApp
    main.cpp
)

qt_add_qml_module(appKotorLightsaberApp
    URI KotorLightsaberApp
    QML_FILES
        Main.qml
        DataModels.qml
    SOURCES savemanager.h savemanager.cpp nlohmann/json.hpp
    SOURCES data/crystals.json data/saves.json
    RESOURCES fonts/Old_R.ttf
    RESOURCES crystals/Bondar_crys.png crystals/Blue_crys.png crystals/None_crys.png  crystals/Bondar_crys.png crystals/Damind_crys.png crystals/Eralam_crys.png crystals/Firkrann_crys.png crystals/Green_crys.png crystals/HoG_crys.png crystals/Jenruax_crys.png crystals/Krayt_crys.png crystals/Luxum_crys.png crystals/MoF_crys.png crystals/Nextor_crys.png crystals/Opila_crys.png crystals/Phond_crys.png crystals/Red_crys.png crystals/Rubat_crys.png crystals/Sapith_crys.png crystals/Sigil_crys.png crystals/Solari_crys.png crystals/Upari_crys.png crystals/Violet_crys.png crystals/Yellow_crys.png
    SOURCES Lightsaber.h
    SOURCES Lightsaber.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appKotorLightsaberApp PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appKotorLightsaberApp
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appKotorLightsaberApp
    PRIVATE Qt6::Quick
)

install(TARGETS appKotorLightsaberApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
