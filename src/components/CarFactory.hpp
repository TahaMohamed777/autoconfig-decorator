#pragma once

#include "components/Car.hpp"

// Abstract creator. The configuration only depends on this interface.
class CarFactory {
public:
    virtual ~CarFactory() = default;
    virtual CarPtr createCar() const = 0;
};

// Creates the Chevrolet product.
class CorvetteFactory final : public CarFactory {
public:
    CarPtr createCar() const override { return std::make_unique<Corvette>(); }
};

// Creates the Ford product.
class MustangFactory final : public CarFactory {
public:
    CarPtr createCar() const override { return std::make_unique<Mustang>(); }
};

// Creates the BMW product.
class BMWFactory final : public CarFactory {
public:
    CarPtr createCar() const override { return std::make_unique<BMWM4>(); }
};
