#include "controllers/ConfiguratorController.hpp"
#include "models/ConfigurationJson.hpp"

#include <QLocale>
#include <QStringList>

namespace {
QString fromText(const char* text) {
    return QString::fromUtf8(text);
}

QVariantMap modelInfo(const ModelEntry& entry) {
    const auto car = entry.create();
    return {
        {"id", fromText(entry.id)},
        {"name", QString::fromStdString(car->getDescription())},
        {"description", fromText(entry.description)},
        {"layout", fromText(entry.layout)},
        {"engine", fromText(entry.engine)},
        {"drive", fromText(entry.drive)},
    };
}
}

ConfiguratorController::ConfiguratorController(QObject* parent) : QObject(parent) {}

QVariantList ConfiguratorController::carModels() const {
    QVariantList list;
    for (const auto& entry : models()) {
        list.append(modelInfo(entry));
    }
    return list;
}

QVariantMap ConfiguratorController::car() const {
    return modelInfo(configuration_.model());
}

QVariantList ConfiguratorController::options() const {
    QVariantList list;
    for (const auto& entry : features()) {
        const auto& details = entry.details;
        list.append(QVariantMap{
            {"id", fromText(details.id)}, {"name", fromText(details.name)},
            {"category", fromText(details.category)}, {"description", fromText(details.description)},
            {"icon", fromText(details.icon)}, {"cost", details.cost},
            {"selected", configuration_.hasFeature(details.id)},
        });
    }
    return list;
}

QVariantList ConfiguratorController::paintChoices() const {
    QVariantList list;
    for (const auto& paint : paints()) {
        const auto swatch = std::string_view(paint.id) == "factory"
            ? factorySwatch(configuration_.data().model) : paint.swatch;
        list.append(QVariantMap{{"id", fromText(paint.id)}, {"name", fromText(paint.name)},
                               {"swatch", fromText(swatch)}});
    }
    return list;
}

QVariantList ConfiguratorController::chain() const {
    QVariantList list;
    for (const auto& entry : configuration_.chain()) {
        list.append(QVariantMap{{"className", QString::fromStdString(entry.className)},
                               {"label", QString::fromStdString(entry.label)},
                               {"addedCost", entry.addedCost}, {"total", entry.total}});
    }
    return list;
}

QString ConfiguratorController::paintId() const {
    return QString::fromStdString(configuration_.data().paint);
}

QString ConfiguratorController::previewOptions() const {
    QStringList ids;
    for (const auto& id : configuration_.data().features) {
        ids.append(QString::fromStdString(id));
    }
    ids.sort();
    return ids.isEmpty() ? QStringLiteral("-") : ids.join(',');
}

QString ConfiguratorController::description() const {
    return QString::fromStdString(configuration_.vehicle().getDescription());
}

int ConfiguratorController::basePrice() const {
    return configuration_.model().create()->getCost();
}

int ConfiguratorController::optionsPrice() const {
    return totalPrice() - basePrice();
}

int ConfiguratorController::totalPrice() const {
    return configuration_.vehicle().getCost();
}

QString ConfiguratorController::message() const {
    return message_;
}

bool ConfiguratorController::messageIsError() const {
    return messageIsError_;
}

QString ConfiguratorController::formatPrice(int dollars) const {
    return QStringLiteral("$") + QLocale(QLocale::English, QLocale::UnitedStates).toString(dollars);
}

void ConfiguratorController::selectModel(const QString& id) {
    if (configuration_.selectModel(id.toStdString())) {
        emit configurationChanged();
    }
}

void ConfiguratorController::selectPaint(const QString& id) {
    if (configuration_.selectPaint(id.toStdString())) {
        emit configurationChanged();
    }
}

void ConfiguratorController::setFeature(const QString& id, bool enabled) {
    if (configuration_.setFeature(id.toStdString(), enabled)) {
        emit configurationChanged();
    }
}

void ConfiguratorController::reset() {
    configuration_.reset();
    emit configurationChanged();
    announce(QStringLiteral("Configuration reset."));
}

void ConfiguratorController::save(const QUrl& file) {
    const auto error = ConfigurationJson::save(file.toLocalFile(), configuration_);
    announce(error.isEmpty() ? QStringLiteral("Configuration saved.") : error, !error.isEmpty());
}

void ConfiguratorController::load(const QUrl& file) {
    const auto error = ConfigurationJson::load(file.toLocalFile(), configuration_);
    if (error.isEmpty()) {
        emit configurationChanged();
    }
    announce(error.isEmpty() ? QStringLiteral("Configuration loaded.") : error, !error.isEmpty());
}

void ConfiguratorController::announce(const QString& message, bool error) {
    message_ = message;
    messageIsError_ = error;
    emit messageChanged();
}
