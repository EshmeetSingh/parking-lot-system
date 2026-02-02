# Parking Lot System (C++ – Low Level Design)

This repository contains a **clean, extensible implementation of a Parking Lot system** written in C++, focusing on **object responsibilities, ownership, and policy-based design**.

The goal of this project is **not** to maximize features, but to demonstrate **clear design thinking and extensibility** in a Low Level Design (LLD) setting.

---

## 📌 Problem Overview

Design a parking lot system that can:

* Park and unpark vehicles
* Support multiple vehicle types
* Track parking duration
* Calculate parking charges
* Allow **different pricing rules without modifying core logic**

---

## 🧠 Design Philosophy

This implementation follows a few guiding principles:

* **Single Responsibility**: Each class has one clear job
* **Explicit Ownership**: Object ownership is intentional and documented
* **Separation of Concerns**: Parking flow and pricing logic are decoupled
* **Incremental Extensibility**: New pricing rules can be added without changing `ParkingLot`

The system was evolved step-by-step by **identifying design pressure**, not by applying patterns upfront.

---

## 🧩 Core Objects & Responsibilities

### 1. `ParkingLot`

* Central coordinator of the parking process
* Tracks parked vehicles and entry time
* Computes parking duration
* Delegates charge calculation to a pricing policy

### 2. `Level`

* Owns parking slots
* Finds a suitable free slot for a vehicle

### 3. `Slot`

* Represents a physical parking slot
* Knows its capacity
* Holds at most one vehicle at a time

### 4. `Vehicle` (Abstract)

* Represents a parked vehicle
* Knows how much space it requires
* Concrete types: `Bike`, `Car`, `Truck`

### 5. `PricingPolicy` (Abstract)

* Defines how parking charges are calculated
* Allows pricing logic to vary independently

---

## 🔐 Ownership Model

```
ParkingLot
 ├── owns → Levels
 │        └── own → Slots
 ├── owns → PricingPolicy
 └── tracks (non-owning) → Vehicles
```

> Vehicles are **externally owned**.
> The parking lot does **not** manage vehicle lifetime.

---

## 💰 Pricing Policy Design

Pricing logic is extracted into a dedicated abstraction:

```cpp
class PricingPolicy {
public:
    virtual double calculate(const Vehicle& v, long minutes) = 0;
    virtual ~PricingPolicy() = default;
};
```

This allows multiple pricing strategies without modifying `ParkingLot`.

### Implemented Policies

#### 1. Vehicle Type Pricing

* Bike → ₹5/hour
* Car → ₹10/hour
* Truck → ₹20/hour
* Unknown vehicle → default rate

#### 2. Time Slab Pricing

* First hour → ₹5
* Each additional hour → ₹15
* Minimum billing → 1 hour

Both policies share the same interface and can be swapped at construction time.

---

## 🔄 Dependency Injection

`ParkingLot` receives its pricing policy via constructor injection:

```cpp
ParkingLot(std::unique_ptr<PricingPolicy> policy);
```

* Expresses **exclusive ownership**
* Prevents accidental sharing
* Makes pricing behavior configurable without code changes

---

## ▶️ Driver Demonstration

The driver (`main`) demonstrates:

* Creation of minimal parking infrastructure
* Parking and unparking the same vehicle
* Switching pricing behavior by injecting different policies
* No changes required inside `ParkingLot`

Each parking lot instance operates with **one pricing policy at a time**, reinforcing clean separation.

---

## 🧪 Why This Design Works Well

* Adding a new pricing rule requires:

  * Creating a new `PricingPolicy` implementation
  * Zero changes to parking flow logic
* Parking logic remains simple and readable
* Responsibilities are easy to explain in interviews
* Design scales naturally without over-engineering

---

## 🚀 Possible Extensions

* Slot/Level construction via constructors or builders
* Runtime pricing policy switching
* Ticket generation
* Multiple parking lots
* Unit testing via mock pricing policies

---

## 📎 Summary

This project demonstrates how a simple system can be evolved into a **flexible and maintainable design** by:

* Identifying variation points
* Extracting responsibilities
* Validating abstractions with real use cases

It is intentionally kept minimal to highlight **design clarity over complexity**.

---
