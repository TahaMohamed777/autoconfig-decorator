#include "controllers/CarImageProvider.hpp"
#include "controllers/ConfiguratorController.hpp"
#include "controllers/StudioPhoto.hpp"

#include <QDebug>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QTimer>

namespace {
// Repeater delegates belong to the visual tree and can have a different QObject parent.
QQuickItem* findVisualItem(QQuickItem* item, const QString& name) {
    if (item->objectName() == name) {
        return item;
    }
    for (auto* child : item->childItems()) {
        if (auto* found = findVisualItem(child, name)) {
            return found;
        }
    }
    return nullptr;
}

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
            root->setProperty("category", QStringLiteral("Order Summary"));
        });
        QTimer::singleShot(700, &app, [&app, &qmlWarning, root, &controller] {
            auto* payable = root->findChild<QObject*>(QStringLiteral("displayedPayable"));
            auto* monthly = root->findChild<QObject*>(QStringLiteral("displayedMonthly"));
            auto* window = qobject_cast<QQuickWindow*>(root);
            auto* installments = findVisualItem(window->contentItem(), QStringLiteral("paymentMethod1"));
            auto* bank = findVisualItem(window->contentItem(), QStringLiteral("paymentMethod2"));
            const auto payableIs = [payable](const QString& amount) {
                return payable && payable->property("text").toString() == amount;
            };
            const auto monthlyHas = [monthly](const QString& amount) {
                return monthly && monthly->property("visible").toBool()
                    && monthly->property("text").toString().contains(amount);
            };
            const bool cashPassed = payableIs(QStringLiteral("$69,350.00"))
                && monthly && !monthly->property("visible").toBool();
            const bool installmentsPassed = installments && QMetaObject::invokeMethod(installments, "clicked")
                && payableIs(QStringLiteral("$80,300.00")) && monthlyHas(QStringLiteral("$3,345.83"));
            const bool bankPassed = bank && QMetaObject::invokeMethod(bank, "clicked")
                && payableIs(QStringLiteral("$83,950.00")) && monthlyHas(QStringLiteral("$2,331.94"));
            controller.selectModel(QStringLiteral("mustang"));
            const bool requotePassed = payableIs(QStringLiteral("$55,200.00")) && controller.totalPrice() == 48'000;
            const bool passed = !qmlWarning && cashPassed && installmentsPassed && bankPassed && requotePassed;
            if (!passed) {
                qWarning() << "AutoConfig smoke check failed (cash, installments, bank, requote, warnings):"
                           << cashPassed << installmentsPassed << bankPassed << requotePassed << qmlWarning
                           << "Payment controls found:" << (installments != nullptr) << (bank != nullptr)
                           << "Active method:" << controller.paymentMethod() << "Quote:" << controller.paymentQuote();
            }
            app.exit(passed ? 0 : 1);
        });
    }
    return app.exec();
}
