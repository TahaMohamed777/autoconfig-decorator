#include "models/Configuration.hpp"

#include <algorithm>
#include <unordered_set>
#include <utility>

Configuration::Configuration() {
    replace({});
}

const ConfigurationData& Configuration::data() const {
    return data_;
}

const Car& Configuration::vehicle() const {
    return *car_;
}

// Follow the wrapped cars to read the base model already in use.
const Car& Configuration::baseVehicle() const {
    const Car* current = car_.get();
    while (const auto* decorator = dynamic_cast<const CarDecorator*>(current)) {
        current = &decorator->wrappedCar();
    }
    return *current;
}

const ModelEntry& Configuration::model() const {
    return *findModel(data_.model);
}

bool Configuration::hasFeature(std::string_view id) const {
    const auto& ids = data_.features;
    return std::find(ids.begin(), ids.end(), id) != ids.end();
}

bool Configuration::selectModel(std::string_view id) {
    auto next = data_;
    next.model = id;
    return replace(std::move(next));
}

bool Configuration::selectPaint(std::string_view id) {
    if (!hasPaint(id)) {
        return false;
    }
    data_.paint = id;
    return true;
}

bool Configuration::setFeature(std::string_view id, bool enabled) {
    if (!findFeature(id)) {
        return false;
    }
    if (hasFeature(id) == enabled) {
        return true;
    }
    auto next = data_;
    if (enabled) {
        next.features.emplace_back(id);
    } else {
        auto& ids = next.features;
        ids.erase(std::remove(ids.begin(), ids.end(), id), ids.end());
    }
    return replace(std::move(next));
}

bool Configuration::replace(ConfigurationData next) {
    const auto* selected = findModel(next.model);
    if (!selected || !hasPaint(next.paint)) {
        return false;
    }
    // Create the base product through the selected factory, then wrap it.
    auto car = selected->factory.createCar();
    std::unordered_set<std::string> seen;
    for (const auto& id : next.features) {
        const auto* feature = findFeature(id);
        if (!feature || !seen.insert(id).second) {
            return false;
        }
        car = feature->wrap(std::move(car));
    }
    data_ = std::move(next);
    car_ = std::move(car);
    return true;
}

void Configuration::reset() {
    replace({});
}

std::vector<ChainStep> Configuration::chain() const {
    std::vector<ChainStep> result;
    const Car* current = car_.get();
    while (const auto* decorator = dynamic_cast<const CarDecorator*>(current)) {
        const auto& detail = decorator->details();
        result.push_back({detail.className, detail.name, detail.cost, decorator->getCost()});
        current = &decorator->wrappedCar();
    }
    result.push_back({model().className, current->getDescription(), current->getCost(), current->getCost()});
    std::reverse(result.begin(), result.end());
    return result;
}
