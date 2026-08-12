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
