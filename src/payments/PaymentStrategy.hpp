#pragma once

#include <memory>

struct PaymentQuote {
    int vehicleCents;
    int adjustmentCents;
    int payableCents;
    int months;
    int monthlyCents;
};

class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;
    virtual PaymentQuote calculatePayment(int vehicleDollars) const = 0;
};

class CashPayment final : public PaymentStrategy {
public:
    PaymentQuote calculatePayment(int vehicleDollars) const override;
};

class InstallmentPayment final : public PaymentStrategy {
public:
    PaymentQuote calculatePayment(int vehicleDollars) const override;
};

class BankFinancing final : public PaymentStrategy {
public:
    PaymentQuote calculatePayment(int vehicleDollars) const override;
};

class PaymentContext {
public:
    void setStrategy(std::unique_ptr<PaymentStrategy> strategy);
    PaymentQuote calculatePayment(int vehicleDollars) const;

private:
    std::unique_ptr<PaymentStrategy> strategy_ = std::make_unique<CashPayment>();
};
