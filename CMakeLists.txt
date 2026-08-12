cmake_minimum_required(VERSION 3.16)

project(Qqsp VERSION 1.9.0 LANGUAGES C CXX)

# ---------------------------------------------------------------------------
# Qt6 migration notes
# ---------------------------------------------------------------------------
# This project was originally built with qmake (Qqsp.pro) against Qt5. Qt6
# strongly prefers CMake, so this file is the canonical Qt6 build system.
# The legacy Qqsp.pro is kept in sync for developers who still use qmake, but
# CMake is the recommended path.
# ---------------------------------------------------------------------------

set(CMAKE_CXX_STANDARD 17)          # Qt6 requires C++17
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Fail to compile if APIs deprecated before Qt 6.0 are used (matches the intent
# of QT_DISABLE_DEPRECATED_BEFORE in the original .pro file).
add_compile_definitions(QT_DISABLE_DEPRECATED_BEFORE=0x060000)

# Build options (mirror the CONFIG toggles from Qqsp.pro)
option(ENABLE_WEBBOX "Use the QtWebEngine based rich text/HTML5 output box" ON)
option(ENABLE_ANDROID "Build Android specific helpers" OFF)

# ---------------------------------------------------------------------------
# Qt6 packages
# ---------------------------------------------------------------------------
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Multimedia
    MultimediaWidgets
    LinguistTools
)

if(ENABLE_WEBBOX)
    find_package(Qt6 REQUIRED COMPONENTS WebEngineWidgets WebEngineCore WebChannel)
endif()

# ---------------------------------------------------------------------------
# QSP engine (pure C) + Oniguruma regex library
# ---------------------------------------------------------------------------
set(QSP_ENGINE_SOURCES
    qsp/actions.c
    qsp/callbacks.c
    qsp/codetools.c
    qsp/coding.c
    qsp/common.c
    qsp/errors.c
    qsp/game.c
    qsp/locations.c
    qsp/mathops.c
    qsp/menu.c
    qsp/objects.c
    qsp/playlist.c
    qsp/statements.c
    qsp/text.c
    qsp/time_qsp.c
    qsp/towlower.c
    qsp/towupper.c
    qsp/variables.c
    qsp/variant.c
    qsp/onig/regcomp.c
    qsp/onig/regenc.c
    qsp/onig/regerror.c
    qsp/onig/regexec.c
    qsp/onig/regparse.c
    qsp/onig/regsyntax.c
    qsp/onig/regtrav.c
    qsp/onig/regversion.c
    qsp/onig/st.c
    qsp/onig/enc/ascii.c
    qsp/onig/enc/cp1251.c
    qsp/onig/enc/koi8_r.c
    qsp/onig/enc/unicode.c
    qsp/onig/enc/utf16_be.c
    qsp/onig/enc/utf16_le.c
    qsp/onig/enc/utf32_be.c
    qsp/onig/enc/utf32_le.c
    qsp/bindings/default/default_callbacks.c
    qsp/bindings/default/default_coding.c
    qsp/bindings/default/default_control.c
)

# ---------------------------------------------------------------------------
# GUI sources (Qt/C++)
# ---------------------------------------------------------------------------
set(QQSP_GUI_SOURCES
    main.cpp
    mainwindow.cpp
    qsptextbox.cpp
    qsplistbox.cpp
    qspinputbox.cpp
    qspimgcanvas.cpp
    qspmsgdlg.cpp
    qspinputdlg.cpp
    callbacks_gui.cpp
    comtools.cpp
    optionsdialog.cpp
    videoframeprocessor.cpp
    videolabel.cpp
)

set(QQSP_GUI_HEADERS
    mainwindow.h
    qsptextbox.h
    qsplistbox.h
    qspinputbox.h
    qspimgcanvas.h
    qspmsgdlg.h
    qspinputdlg.h
    callbacks_gui.h
    comtools.h
    optionsdialog.h
    videoframeprocessor.h
    videolabel.h
)

set(QQSP_FORMS optionsdialog.ui)
set(QQSP_RESOURCES qqsp.qrc)

# WebEngine based rich output box + custom URL schemes
if(ENABLE_WEBBOX)
    list(APPEND QQSP_GUI_SOURCES
        qspwebbox.cpp
        qspwebengineurlrequestinterceptor.cpp
        qspwebengineurlschemehandler.cpp
        qspexecwebengineurlschemehandler.cpp
        url_schemes.cpp
        qspwebchannel.cpp
    )
    list(APPEND QQSP_GUI_HEADERS
        qspwebbox.h
        qspwebengineurlrequestinterceptor.h
        qspwebengineurlschemehandler.h
        qspexecwebengineurlschemehandler.h
        url_schemes.h
        qspwebchannel.h
    )
endif()

if(ENABLE_ANDROID)
    list(APPEND QQSP_GUI_SOURCES androidfiledialog.cpp)
    list(APPEND QQSP_GUI_HEADERS androidfiledialog.h)
endif()

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------
qt_add_executable(Qqsp
    ${QQSP_GUI_SOURCES}
    ${QQSP_GUI_HEADERS}
    ${QSP_ENGINE_SOURCES}
    ${QQSP_FORMS}
    ${QQSP_RESOURCES}
)

target_include_directories(Qqsp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/qsp/bindings/default
)

# Preprocessor definitions (mirrors the DEFINES from Qqsp.pro)
target_compile_definitions(Qqsp PRIVATE
    _UNICODE
    NOT_RUBY
)

if(UNIX AND NOT APPLE)
    # disable-nativedialog on X11/Wayland (matches unix:!macx block in the .pro)
    target_compile_definitions(Qqsp PRIVATE _NONATIVEDIALOG)
endif()

target_link_libraries(Qqsp PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Multimedia
    Qt6::MultimediaWidgets
)

if(ENABLE_WEBBOX)
    target_compile_definitions(Qqsp PRIVATE _WEBBOX _WEBBOX_COMMON)
    target_link_libraries(Qqsp PRIVATE
        Qt6::WebEngineWidgets
        Qt6::WebEngineCore
        Qt6::WebChannel
    )
endif()

if(ENABLE_ANDROID)
    target_compile_definitions(Qqsp PRIVATE _ANDROIDQT)
endif()

# ---------------------------------------------------------------------------
# Translations
# ---------------------------------------------------------------------------
set(TS_FILES Qqsp.en.ts Qqsp.ru.ts)
qt_add_translations(Qqsp TS_FILES ${TS_FILES})

set_target_properties(Qqsp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)

install(TARGETS Qqsp
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION bin
)
