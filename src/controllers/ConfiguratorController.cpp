#include "controllers/ConfiguratorController.hpp"
#include "models/ConfigurationJson.hpp"

#include <QLocale>
#include <QStringList>

namespace {
QString fromText(const char* text) {
    return QString::fromUtf8(text);
}

QString formatCents(int cents) {
    const QLocale usd(QLocale::English, QLocale::UnitedStates);
    const int absoluteCents = cents < 0 ? -cents : cents;
    return (cents < 0 ? QStringLiteral("−$") : QStringLiteral("$"))
        + usd.toString(absoluteCents / 100) + QStringLiteral(".")
        + QString::number(absoluteCents % 100).rightJustified(2, QLatin1Char('0'));
}

QVariantMap modelInfo(const ModelEntry& entry, const Car& base) {
    return {
        {"id", fromText(entry.id)},
        {"name", QString::fromStdString(base.getDescription())},
        {"description", fromText(entry.description)},
        {"layout", fromText(entry.layout)},
        {"engine", fromText(entry.engine)},
        {"drive", fromText(entry.drive)},
    };
}
}

ConfiguratorController::ConfiguratorController(QObject* parent) : QObject(parent) {
    connect(this, &ConfiguratorController::configurationChanged,
            this, &ConfiguratorController::paymentChanged);
}

QVariantList ConfiguratorController::carModels() const {
    QVariantList list;
    for (const auto& entry : models()) {
        list.append(modelInfo(entry, *entry.factory.createCar()));
    }
    return list;
}

QVariantMap ConfiguratorController::car() const {
    return modelInfo(configuration_.model(), configuration_.baseVehicle());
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
    return configuration_.baseVehicle().getCost();
}

int ConfiguratorController::optionsPrice() const {
    return totalPrice() - basePrice();
}

int ConfiguratorController::totalPrice() const {
    return configuration_.vehicle().getCost();
}

int ConfiguratorController::paymentMethod() const {
    return paymentMethod_;
}

// Quote the full price returned by the outermost decorator.
QVariantMap ConfiguratorController::paymentQuote() const {
    const auto quote = payment_.calculatePayment(totalPrice());
    return {
        {"vehicle", formatCents(quote.vehicleCents)},
        {"adjustment", (quote.adjustmentCents > 0 ? QStringLiteral("+") : QString())
            + formatCents(quote.adjustmentCents)},
        {"discount", quote.adjustmentCents < 0},
        {"payable", formatCents(quote.payableCents)},
        {"months", quote.months},
        {"monthly", formatCents(quote.monthlyCents)},
    };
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

// Change only the payment algorithm. The configured car stays in place.
void ConfiguratorController::selectPayment(int method) {
    if (method == paymentMethod_) {
        return;
    }
    switch (method) {
    case 0:
        payment_.setStrategy(std::make_unique<CashPayment>());
        break;
    case 1:
        payment_.setStrategy(std::make_unique<InstallmentPayment>());
        break;
    case 2:
        payment_.setStrategy(std::make_unique<BankFinancing>());
        break;
    default:
        return;
    }
    paymentMethod_ = method;
    emit paymentChanged();
}

void ConfiguratorController::reset() {
    configuration_.reset();
    payment_ = PaymentContext{};
    paymentMethod_ = 0;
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
