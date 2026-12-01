#include "cpp/core/cursorhelper.h"
#include "cpp/core/gamecontroller.h"
#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

int main(int argc, char *argv[]) {
  QGuiApplication app(argc, argv);
  QQuickStyle::setStyle("Basic");

  CursorHelper cursorHelper;
  GameController gameController;
  QQmlApplicationEngine engine;

  int regularId = QFontDatabase::addApplicationFont(
      ":/qt/qml/GameTreeVisualizer/ui/assets/fonts/JetBrainsMono-Regular.ttf");
  QFontDatabase::addApplicationFont(
      ":/qt/qml/GameTreeVisualizer/ui/assets/fonts/JetBrainsMono-Bold.ttf");

  if (regularId != -1) {
    QString fontFamily =
        QFontDatabase::applicationFontFamilies(regularId).at(0);
    QFont globalFont(fontFamily, 11);
    app.setFont(globalFont);
  }

  qmlRegisterUncreatableType<GameController>("App.Controller", 1, 0,
                                             "Controller", "Enums only");

  engine.rootContext()->setContextProperty("controller", &gameController);
  engine.rootContext()->setContextProperty("cursorHelper", &cursorHelper);
  engine.rootContext()->setContextProperty("boardModel",
                                           gameController.boardModel());
  engine.rootContext()->setContextProperty("treeModel",
                                           gameController.treeModel());

  QObject::connect(
      &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
      []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

  // load qml
  engine.loadFromModule("GameTreeVisualizer", "Main");
  if (engine.rootObjects().isEmpty())
    return -1;

  return app.exec();
}
