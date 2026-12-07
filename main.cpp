#include "cpp/core/gamecontroller.h"
#include "cpp/game/othellostate.h"

#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

using namespace Qt::StringLiterals;

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    QQuickStyle::setStyle(u"Basic"_s);

    gtv::core::GameController gameController;
    QQmlApplicationEngine engine;

    int regularId = QFontDatabase::addApplicationFont(
        u":/qt/qml/GameTreeVisualizer/ui/assets/fonts/JetBrainsMono-Regular.ttf"_s);
    QFontDatabase::addApplicationFont(
        u":/qt/qml/GameTreeVisualizer/ui/assets/fonts/JetBrainsMono-Bold.ttf"_s);

    if (regularId != -1) {
        QString fontFamily = QFontDatabase::applicationFontFamilies(regularId).at(0);
        QFont globalFont(fontFamily, 11);
        app.setFont(globalFont);
    }

    qmlRegisterUncreatableMetaObject(gtv::game::staticMetaObject,
                                     "App.Game",
                                     1,
                                     0,
                                     "Game",
                                     "Enums only");

    qmlRegisterUncreatableType<gtv::core::GameController>("App.Controller",
                                                          1,
                                                          0,
                                                          "Controller",
                                                          "Enums only");

    engine.rootContext()->setContextProperty(u"controller"_s, &gameController);
    engine.rootContext()->setContextProperty(u"boardModel"_s, gameController.boardModel());
    engine.rootContext()->setContextProperty(u"treeModel"_s, gameController.treeModel());

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    // load qml
    engine.loadFromModule("GameTreeVisualizer", "Main");
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
