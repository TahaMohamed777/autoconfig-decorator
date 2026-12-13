#pragma once

#include "components/Car.hpp"

class CarFactory {
public:
    virtual ~CarFactory() = default;
    virtual CarPtr createCar() const = 0;
};

class CorvetteFactory final : public CarFactory {
public:
    CarPtr createCar() const override { return std::make_unique<Corvette>(); }
};

class MustangFactory final : public CarFactory {
public:
    CarPtr createCar() const override { return std::make_unique<Mustang>(); }
};

class BMWFactory final : public CarFactory {
public:
    CarPtr createCar() const override { return std::make_unique<BMWM4>(); }
};
