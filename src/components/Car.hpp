#pragma once

#include <memory>
#include <string>

// Shared contract for factory products and decorated cars.
class Car {
public:
    virtual ~Car() = default;
    virtual std::string getDescription() const = 0;
    virtual int getCost() const = 0;
};

using CarPtr = std::unique_ptr<Car>;

// Base Chevrolet model.
class Corvette final : public Car {
public:
    std::string getDescription() const override { return "Chevrolet Corvette"; }
    int getCost() const override { return 70'000; }
};

// Base Ford model.
class Mustang final : public Car {
public:
    std::string getDescription() const override { return "Ford Mustang"; }
    int getCost() const override { return 45'000; }
};

// Base BMW model.
class BMWM4 final : public Car {
public:
    std::string getDescription() const override { return "BMW M4"; }
    int getCost() const override { return 80'000; }
};
