#include "mainwindow.h"
#include <QCoreApplication>
#include <QApplication>
#include <QObject>
#include <QSettings>
#include <QTranslator>
#include <QString>
#include <QLocale>
#include <QCommandLineParser>
#include <QFileInfo>
#ifdef _WEBBOX
// Qt6: QtWebEngineWidgets no longer requires an explicit initialize() call for
// the widgets use case. The old <QtWebEngine> umbrella header and
// QtWebEngine::initialize() (QML bootstrap) were removed in Qt6.
#include "url_schemes.h"
#endif

int main(int argc, char *argv[])
{
#ifdef _WEBBOX
    // Qt6/QtWebEngine: when a game injects an HTML5 <video> element into the
    // WebBox, the embedded Chromium tries to hardware-composite the decoded
    // frames. On many Linux GPU/driver combinations this fails with a
    // "Compositor returned null texture" followed by a cascade of
    // "Context lost during MakeCurrent" / "SharedImageStub: context already
    // lost" errors, because the GPU texture-sharing path is broken for that
    // driver. Routing the embedded browser through the software compositing
    // path avoids the crash while still playing the video.
    //
    // This must be set BEFORE QApplication is constructed, since building the
    // application initializes QtWebEngine (which reads the flags once). We only
    // provide a default; if the user has already customized
    // QTWEBENGINE_CHROMIUM_FLAGS we append to it instead of overwriting, and we
    // never add the flag twice.
    {
        QByteArray chromiumFlags = qgetenv("QTWEBENGINE_CHROMIUM_FLAGS");
        if(!chromiumFlags.contains("disable-gpu"))
        {
            if(!chromiumFlags.isEmpty())
                chromiumFlags.append(' ');
            chromiumFlags.append("--disable-gpu");
            qputenv("QTWEBENGINE_CHROMIUM_FLAGS", chromiumFlags);
        }
    }
#endif

    // Qt6: High-DPI scaling is always enabled and Qt::AA_EnableHighDpiScaling
    // was deprecated/removed. The attribute is no longer needed.
    QApplication a(argc, argv);
    a.setApplicationName("Qqsp");
    a.setOrganizationName("Qqsp");
    a.setApplicationVersion("1.9");
    a.setDoubleClickInterval(1);

    QObject::tr("__LANGNAME__");
    QObject::tr("__LANGID__");

    QString langid;
    QFileInfo settingsFile(QApplication::applicationDirPath() + "/" + QSP_CUSTOM_CONFIG);
    if(settingsFile.exists() && settingsFile.isFile())
    {
        QSettings settings(QApplication::applicationDirPath() + "/" + QSP_CUSTOM_CONFIG, QSettings::IniFormat);
        langid = settings.value("application/language", QLocale::system().name()).toString();
    }
    else
    {
        QSettings settings(QSettings::IniFormat, QSettings::UserScope, QApplication::organizationName(), QApplication::applicationName());
        langid = settings.value("application/language", QLocale::system().name()).toString();
    }
    QTranslator qtTranslator;

    if(qtTranslator.load(QApplication::applicationName() + "." + langid, QApplication::applicationDirPath()))
        a.installTranslator(&qtTranslator);
    else
        if(qtTranslator.load(QApplication::applicationName() + "." + langid, ":/translations/"))
            a.installTranslator(&qtTranslator);

    QCommandLineParser parser;
    parser.setApplicationDescription("Qqsp");
    parser.addPositionalArgument("file", QCoreApplication::translate("main", "Game file to open."));
    parser.addHelpOption();
    parser.addVersionOption();
    parser.process(a);

#ifdef _WEBBOX
    // Qt6: only custom URL scheme registration is required; QtWebEngine::initialize()
    // is no longer needed for the WebEngine widgets use case.
    register_url_schemes();
#endif

    MainWindow w;

    if(parser.positionalArguments().size() != 0)
    {
        QFileInfo file(parser.positionalArguments().at(0));
        w.OpenGameFile(file.filePath());
    }

    w.show();

    return a.exec();
}
