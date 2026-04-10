# Parking Lot System (C++ – Low Level Design)

A clean, extensible parking lot system demonstrating **object responsibility, ownership modeling, and policy-based design**.

---

## ⚡ What this shows

* Separation of concerns (parking vs pricing)
* Explicit ownership modeling using smart pointers
* Extensible design via policy abstraction
* Dependency injection in practice

---

## 🧩 System Design

### 🔄 Execution Pipeline

```mermaid
flowchart LR
    A[ParkingLot] --> B[Levels]
    B --> C[Slots]
    A --> D[PricingPolicy]
    A -. tracks .-> E[Vehicles]
```

---

## 🧠 Core Idea

The system isolates **what changes** (pricing rules) from **what remains stable** (parking flow).

This is achieved using a **policy-based design**, allowing pricing logic to evolve independently without modifying core system behavior.

---

## 🏗️ Core Components

### ParkingLot

* Coordinates parking and unparking
* Tracks entry time and parked vehicles
* Delegates pricing to policy

### Level

* Owns parking slots
* Finds available slot for a vehicle

### Slot

* Represents a physical parking unit
* Holds at most one vehicle

### Vehicle (Abstract)

* Defines space requirements
* Implementations: Bike, Car, Truck

### PricingPolicy (Abstract)

* Defines charge calculation logic
* Enables pluggable pricing strategies

---

## 💰 Pricing Strategies

### 1. Vehicle-Based Pricing

* Bike → ₹5/hour
* Car → ₹10/hour
* Truck → ₹20/hour

### 2. Time-Slab Pricing

* First hour → ₹5
* Additional hour → ₹15
* Minimum billing → 1 hour

---

## 🔌 Dependency Injection

```cpp
ParkingLot(std::unique_ptr<PricingPolicy> policy);
```

* Expresses **exclusive ownership**
* Makes pricing configurable
* Avoids conditional logic in core flow

---

## ⚙️ Key Design Decisions

* Pricing extracted as a separate abstraction
* ParkingLot owns Levels → Levels own Slots
* Vehicles are externally owned (non-owning tracking)
* Policy injected at construction time
* Design evolved from requirements, not patterns

---

## 🔍 Implementation Signals

This implementation enforces design decisions directly in code:

* Ownership modeled via `std::unique_ptr` (ParkingLot → Levels → Slots)
* Vehicles tracked as non-owning references (`Vehicle*`)
* Pricing behavior injected via polymorphism (`PricingPolicy`)
* No conditional branching for pricing logic

This ensures the design is not just conceptual, but **structurally enforced**.

---

## ⚠️ Design Tradeoffs

* Vehicles are externally owned (no lifecycle management)
* No concurrency handling (single-threaded assumption)
* Pricing policy cannot be changed at runtime

These tradeoffs keep the system minimal while highlighting core design principles.

---

## 📌 Why This Project Exists

This project was built to practice **low-level design in a structured way**:

* identifying responsibilities
* modeling ownership explicitly
* isolating variation points

It demonstrates how simple systems can be made **flexible and extensible** through clear boundaries.

---

## 📎 Summary

This project shows how identifying **what changes vs what stays stable** leads to maintainable system design.

> Good design is not about adding patterns —
> it’s about placing boundaries correctly.
