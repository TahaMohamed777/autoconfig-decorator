# AutoConfig project report

## Problem Description

A buyer needs to compare car models and understand the effect of each optional feature on the price. A configurator must support arbitrary combinations, show the effect of removing an option and restore a saved configuration reliably. Creating a car subclass for every option combination would make the design difficult to extend.

## Application Overview

AutoConfig is a local C++17 and Qt 6 desktop app. It offers a Corvette, Mustang and BMW M4, nine paint choices, four synchronized photo views per model, and eight options. It shows an itemized USD quote, saves and restores choices in JSON, and displays the nested object chain in the Design Pattern Inspector. The gallery composites changes onto the corresponding studio views. Preview images and prices are illustrative.

## Selected Design Pattern

**Decorator** keeps the common Car contract available while allowing independent features to be stacked at runtime. GPS, upholstery and audio can each contribute a description and price while preserving the behavior supplied by the base component and inner wrappers.

## Design Problem

Delivering any combination through inheritance alone would require subclasses for combinations such as CorvetteWithGPSAndLeather, repeated across models. Centralized option conditionals would also tie every pricing rule to the configuration manager. Wrapping a `Car` lets the configurator handle every model and decorated combination through the same interface.

## Pattern Components and Roles

| Pattern role | Implementation | Responsibility |
| --- | --- | --- |
| Component | `Car` | Defines `getDescription()` and `getCost()`. |
| Concrete components | `Corvette`, `Mustang`, `BMWM4` | Supply the base model description and price. |
| Abstract decorator | `CarDecorator` | Implements `Car`, owns another `Car` through a unique pointer, delegates both operations, and extends their results using the concrete decorator's details. |
| Concrete decorators | `GPSDecorator`, `SunroofDecorator`, `LeatherSeatsDecorator`, `PremiumAudioDecorator`, `SportsWheelsDecorator`, `CarbonFiberDecorator`, `AmbientLightingDecorator`, `PerformanceDecorator` | Each supplies its own name, fee and catalog metadata. |
| Client | `Configuration` | Instantiates a base car and rebuilds an ordered chain when options change. |
| Presentation adapter | `ConfiguratorController` | Exposes validated state and calculated prices to QML. |

## UML Class Diagram

![UML class diagram](decorator.svg)

The hollow arrows show inheritance. The filled diamond shows that a decorator owns one wrapped Car. This mirrors the course's Beverage and CondimentDecorator example. A `CarDecorator` **is a** `Car` by inheritance and **has a** `Car` by composition. The contained object can itself be another decorator, which gives the chain its behavior.

## Implementation

The pattern classes are in [src/components](../src/components) and [src/decorators](../src/decorators). The [catalog and configuration model](../src/models) create the chain from IDs and manage persistence. The [README](../README.md) gives Windows build and run steps.

![Architecture diagram](architecture.svg)

## Component Interaction

1. The user adds GPS Navigation in QML. The controller forwards its option ID to `Configuration`.
2. The model validates the ID, updates the ordered selection, creates a fresh Corvette and applies each selected wrapper from the catalog.
3. The controller calls `getCost()` on the outermost `Car`. Each wrapper asks its inner object for the running price and adds its own fee.
4. The controller emits a change signal. QML refreshes the total and requests a photo using the current model, camera, paint and option IDs. The inspector walks the actual object chain and lets the user step through each call and return using the decorators' real subtotals.
5. Removing a feature rebuilds the chain by replaying the remaining IDs. Loading applies the same validation and chain construction to saved IDs. Saved files carry a version, model, paint and ordered option IDs. The domain model recalculates all prices.

## Benefits of Using the Pattern

- **Open/Closed Principle.** A new feature can be implemented as a new decorator and registered in the catalog. The base models, configuration algorithm and other options keep their existing code.
- **Low coupling.** The UI reads a controller interface. Each base car implements just the shared Car contract.
- **High cohesion.** Each option defines one feature's metadata and cost. The abstract decorator owns the shared delegation logic. Configuration owns selection and chain assembly.
- **Ownership.** Virtual destruction and unique ownership release the entire chain together.

## Conclusion

AutoConfig demonstrates runtime composition through visible changes in the quote and its object chain. The demonstration combines GPS, leather seats and premium audio on a Corvette for **$74,500**, then removes GPS for a new total of **$73,300**. Its test suite covers pricing, construction and removal, model changes, reset, duplicate prevention, JSON round trips and invalid files.
