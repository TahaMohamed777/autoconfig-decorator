#include "decorators/CarDecorator.hpp"

#include <stdexcept>
#include <utility>

CarDecorator::CarDecorator(CarPtr car) : wrapped_(std::move(car)) {
    if (!wrapped_) {
        throw std::invalid_argument("A decorator needs a car to wrap.");
    }
}

std::string CarDecorator::getDescription() const {
    return wrapped_->getDescription() + " + " + details().name;
}

int CarDecorator::getCost() const {
    return wrapped_->getCost() + details().cost;
}

const Car& CarDecorator::wrappedCar() const {
    return *wrapped_;
}
