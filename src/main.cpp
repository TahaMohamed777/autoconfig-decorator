#include "controllers/CarImageProvider.hpp"
#include "controllers/ConfiguratorController.hpp"
#include "controllers/StudioPhoto.hpp"

#include <QDebug>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QTimer>

namespace {
bool verifyVehiclePreviews(CarImageProvider& images) {
    for (const auto* name : {"forged-wheel", "leather-grain", "speaker-mesh", "carbon-weave"}) {
        const QImage material(QStringLiteral(":/autoconfig/assets/cars/finishes/%1.png")
                                  .arg(QLatin1String(name)));
        if (material.isNull()) {
            qWarning() << "Missing preview material:" << name;
            return false;
        }
    }
    for (const QString model : {QStringLiteral("corvette"), QStringLiteral("mustang"), QStringLiteral("m4")}) {
        for (const QString view : {QStringLiteral("front"), QStringLiteral("side"), QStringLiteral("rear"),
                                  QStringLiteral("interior")}) {
            const auto prefix = model + "/" + view + "/";
            const auto studio = images.requestImage(prefix + "factory/-", nullptr, {});
            const auto black = images.requestImage(prefix + "black/-", nullptr, {});
            if (studio.width() < StudioPhoto::referenceWidth * 2 || black.isNull() || studio == black) {
                qWarning() << "Paint preview failed:" << prefix;
                return false;
            }
            const QStringList options = view == "interior"
                ? QStringList{"leather", "gps", "audio", "ambient"}
                : QStringList{"wheels", "sunroof", "carbon", "performance"};
            for (const auto& option : options) {
                const auto changed = images.requestImage(prefix + "black/" + option, nullptr, {});
                if (changed.isNull() || changed == black) {
                    qWarning() << "Option preview failed:" << prefix << option;
                    return false;
                }
            }
        }
    }
    return true;
}
}

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("AutoConfig"));
    QQuickStyle::setStyle(QStringLiteral("Basic"));
    ConfiguratorController controller;
    const bool smokeTest = app.arguments().contains(QStringLiteral("--smoke-test"));
    bool qmlWarning = false;
    QQmlApplicationEngine engine;
    if (smokeTest) {
        QObject::connect(&engine, &QQmlEngine::warnings, &app,
                         [&qmlWarning](const auto&) { qmlWarning = true; });
    }
    auto* images = new CarImageProvider;
    engine.addImageProvider(QStringLiteral("cars"), images);
    if (smokeTest && !verifyVehiclePreviews(*images)) {
        return 1;
    }
    engine.setInitialProperties({{"controller", QVariant::fromValue(&controller)}});
    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/AutoConfigUi/Main.qml")));
    if (engine.rootObjects().isEmpty()) {
        return 1;
    }
    if (smokeTest) {
        auto* root = engine.rootObjects().front();
        QTimer::singleShot(100, &app, [&controller, root] {
            root->setProperty("category", QStringLiteral("Technology"));
            controller.setFeature("gps", true);
            controller.setFeature("leather", true);
            controller.setFeature("audio", true);
            root->setProperty("category", QStringLiteral("Order Summary"));
        });
        QTimer::singleShot(700, &app, [&app, &qmlWarning, root, &controller] {
            const auto displayedTotal = root->property("displayedTotal").toString();
            const bool passed = !qmlWarning && displayedTotal == "$74,500" && controller.totalPrice() == 74'500;
            if (!passed) {
                qWarning() << "AutoConfig smoke check failed. UI total:" << displayedTotal
                           << "C++ total:" << controller.totalPrice() << "QML warnings:" << qmlWarning;
            }
            app.exit(passed ? 0 : 1);
        });
    }
    return app.exec();
}
