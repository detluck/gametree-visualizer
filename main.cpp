#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>

using namespace Qt::StringLiterals;

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    QQuickStyle::setStyle(u"Basic"_s);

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
