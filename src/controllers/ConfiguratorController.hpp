#pragma once

#include "models/Configuration.hpp"
#include "payments/PaymentStrategy.hpp"

#include <QObject>
#include <QUrl>
#include <QVariantList>
#include <QVariantMap>

class ConfiguratorController final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariantList carModels READ carModels CONSTANT)
    Q_PROPERTY(QVariantMap car READ car NOTIFY configurationChanged)
    Q_PROPERTY(QVariantList options READ options NOTIFY configurationChanged)
    Q_PROPERTY(QVariantList paintChoices READ paintChoices NOTIFY configurationChanged)
    Q_PROPERTY(QVariantList chain READ chain NOTIFY configurationChanged)
    Q_PROPERTY(QString paintId READ paintId NOTIFY configurationChanged)
    Q_PROPERTY(QString previewOptions READ previewOptions NOTIFY configurationChanged)
    Q_PROPERTY(QString description READ description NOTIFY configurationChanged)
    Q_PROPERTY(int basePrice READ basePrice NOTIFY configurationChanged)
    Q_PROPERTY(int optionsPrice READ optionsPrice NOTIFY configurationChanged)
    Q_PROPERTY(int totalPrice READ totalPrice NOTIFY configurationChanged)
    Q_PROPERTY(int paymentMethod READ paymentMethod NOTIFY paymentChanged)
    Q_PROPERTY(QVariantMap paymentQuote READ paymentQuote NOTIFY paymentChanged)
    Q_PROPERTY(QString message READ message NOTIFY messageChanged)
    Q_PROPERTY(bool messageIsError READ messageIsError NOTIFY messageChanged)

public:
    explicit ConfiguratorController(QObject* parent = nullptr);
    QVariantList carModels() const;
    QVariantMap car() const;
    QVariantList options() const;
    QVariantList paintChoices() const;
    QVariantList chain() const;
    QString paintId() const;
    QString previewOptions() const;
    QString description() const;
    int basePrice() const;
    int optionsPrice() const;
    int totalPrice() const;
    int paymentMethod() const;
    QVariantMap paymentQuote() const;
    QString message() const;
    bool messageIsError() const;

    Q_INVOKABLE QString formatPrice(int dollars) const;
    Q_INVOKABLE void selectModel(const QString& id);
    Q_INVOKABLE void selectPaint(const QString& id);
    Q_INVOKABLE void setFeature(const QString& id, bool enabled);
    Q_INVOKABLE void selectPayment(int method);
    Q_INVOKABLE void reset();
    Q_INVOKABLE void save(const QUrl& file);
    Q_INVOKABLE void load(const QUrl& file);

signals:
    void configurationChanged();
    void paymentChanged();
    void messageChanged();

private:
    void announce(const QString& message, bool error = false);
    Configuration configuration_;
    PaymentContext payment_;
    int paymentMethod_ = 0;
    QString message_;
    bool messageIsError_ = false;
};
