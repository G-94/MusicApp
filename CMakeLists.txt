cmake_minimum_required(VERSION 3.19)
project(MusicApp LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2 Network Multimedia Svg)

qt_standard_project_setup()

qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0004 NEW)

# --- OpenSSL для Android (TLS) ---
if(ANDROID)
    include(FetchContent)
    FetchContent_Declare(
        android_openssl
        DOWNLOAD_EXTRACT_TIMESTAMP true
        URL https://github.com/KDAB/android_openssl/archive/refs/heads/master.zip
    )
    FetchContent_MakeAvailable(android_openssl)
    include(${android_openssl_SOURCE_DIR}/android_openssl.cmake)
endif()

# --- Основное приложение ---
qt_add_executable(MusicApp
    WIN32 MACOSX_BUNDLE
    main.cpp
    musicapi.h musicapi.cpp
    songitem.h songitem.cpp
    config.h
    helperfunctions.h helperfunctions.cpp
    appexceptions.h appexceptions.cpp
    artistitem.h artistitem.cpp
    radioitem.h radioitem.cpp
    albumitem.h albumitem.cpp
    collectionitem.h collectionitem.cpp
    musicitem.h musicitem.cpp
    userdataloader.h userdataloader.cpp
    paths.h
    player.h player.cpp
    networkbypass.h networkbypass.cpp
    playerservice.h playerservice.cpp
    userdatamanager.h userdatamanager.cpp
    genreitem.h genreitem.cpp
    filemanager.h filemanager.cpp
    searchservice.h searchservice.cpp
    collectionservice.h collectionservice.cpp
    artistsservice.h artistsservice.cpp
    albumservice.h albumservice.cpp
    genreservice.h genreservice.cpp
    localsearchservice.h localsearchservice.cpp
    radioservice.h radioservice.cpp
)

# --- QML-модуль ---
qt_add_qml_module(MusicApp
    URI MusicApp
    VERSION 1.0
    QML_FILES
        Main.qml
        Theme.qml
        Icon.qml
        PlayerGeometry.qml
    RESOURCES
        icons/home.svg
        icons/compass.svg
        icons/library.svg
        icons/search.svg
        icons/play.svg
        icons/pause.svg
        icons/prev.svg
        icons/next.svg
        icons/heart.svg
        icons/download.svg
        icons/wave.svg
        icons/shuffle.svg
    SOURCES
        playerpresenter.h playerpresenter.cpp
        searchpresenter.h searchpresenter.cpp
        librarypresenter.h librarypresenter.cpp
        SOURCES tracklistpresenter.h tracklistpresenter.cpp
        SOURCES albumtracklistloader.h albumtracklistloader.cpp
)

# --- BASS: платформозависимая линковка ---
set(BASS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/libs/bass")

target_include_directories(MusicApp PRIVATE ${BASS_DIR}/include)

if(ANDROID)
    set(BASS_ANDROID_LIBS
        "${BASS_DIR}/android/arm64-v8a/libbass.so"
        "${BASS_DIR}/android/armeabi-v7a/libbass.so"
        "${BASS_DIR}/android/x86/libbass.so"
        "${BASS_DIR}/android/x86_64/libbass.so"
    )

    target_link_libraries(MusicApp PRIVATE
        "${BASS_DIR}/android/${ANDROID_ABI}/libbass.so"
    )

    set_target_properties(MusicApp PROPERTIES
        QT_ANDROID_EXTRA_LIBS "${BASS_ANDROID_LIBS}"
    )
else()
    target_link_libraries(MusicApp PRIVATE ${BASS_DIR}/bass.dll)
endif()

# --- Qt-библиотеки ---
target_link_libraries(MusicApp
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
        Qt6::QuickControls2
        Qt6::Network
        Qt6::Multimedia
        Qt6::Svg
)

# --- OpenSSL: добавить библиотеки в APK ---
if(ANDROID)
    add_android_openssl_libraries(MusicApp)
endif()

# --- Копирование BASS DLL (только Windows) ---
if(WIN32)
    add_custom_command(TARGET MusicApp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${BASS_DIR}/bass.dll"
            "$<TARGET_FILE_DIR:MusicApp>/bass.dll"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${BASS_DIR}/bass_aac.dll"
            "$<TARGET_FILE_DIR:MusicApp>/bass_aac.dll"
        COMMENT "Copying BASS DLLs to output directory"
    )
endif()

# --- Установка ---
install(TARGETS MusicApp
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET MusicApp
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})