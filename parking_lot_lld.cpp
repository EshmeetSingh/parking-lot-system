/*
    The following is a basic implementation of a parking lot.

    Core Objects:
    1. Parking Lot
    2. Level
    3. Slot
    4. Vehicle

    Core Policies:
    1. Pricing Policy

    Core Object Roles:
    1. A Parking Lot's job is to coordinate the parking process and calculate time for which the vehicle is parked in it.
    2. A Level's job is to find a free slot for parking.
    3. A Slot's job is to accomodate a vehicle if it isn't accomodating any other vehicle.
    4. A Vehicle's job is to know what it's accomodation capacity is.
    5. A Policy's job is to calculate the parking charge based on the rules it defines.

    Core Ownerships:
    1. Parking Lot Owns Levels.
    2. Level Owns Slots.
*/

#include <vector>
#include <unordered_map>
#include <memory>
#include <chrono>
#include <iostream>
#include <string>
#include <cmath>
#include <thread>

class Vehicle{
public:
    virtual ~Vehicle() = default;
    virtual int requiredCapacity() const = 0;
    virtual std::string getType() const = 0;
};

class Bike : public Vehicle{
public:
    int requiredCapacity() const override{
        return 1;
    }

    std::string getType() const override{
        return "Bike";
    }
};

class Car : public Vehicle{
public:
    int size;
    Car(int s): size(s){}

    int requiredCapacity() const override{
        return size;
    }

    std::string getType() const override{
        return "Car";
    }
};

class Truck : public Vehicle{
public:
    int size;
    Truck(int s): size(s){}

    int requiredCapacity() const override{
        return size*2;
    }

    std::string getType() const override{
        return "Truck";
    }
};

class Slot{
public:
    int capacity;
    Vehicle* vehicle;

    Slot(int c) : capacity(c), vehicle(nullptr) {}

    bool canFit(Vehicle* v) const{
        return vehicle == nullptr && v->requiredCapacity() <= capacity;
    }

    void parkVehicle(Vehicle* v){
        vehicle = v;
    }

    void unparkVehicle(){
        vehicle = nullptr;
    }
};

struct ParkingInfo{
    std::chrono::steady_clock::time_point entry_time;
    Slot* slot;
    Vehicle* vehicle;
};

class Level{
public:
    std::vector<std::unique_ptr<Slot>> slots;

    Slot* findSlot(Vehicle* v) const {
        for(auto& slot: slots){
            if(slot->canFit(v)){
                return slot.get();
            }
        }
        return nullptr;
    }
};

class PricingPolicy {
public:
    virtual double calculate(const Vehicle& v, long minutes) = 0;
    virtual ~PricingPolicy() = default;
};

class VehicleTypePricingPolicy : public PricingPolicy{
    std::unordered_map<std::string, double> ratePerHour;
    double defaultRate;
public:
    VehicleTypePricingPolicy() : ratePerHour({
        {"Bike", 5},
        {"Car", 10},
        {"Truck", 20}
    }), defaultRate(8) {}

    double calculate(const Vehicle& v, long minutes) override{
        double hours = std::ceil(minutes/ 60.0);
        if(hours < 1) hours = 1;
        std::string vehicleType = v.getType();
        auto it = ratePerHour.find(vehicleType);
        double rate = it != ratePerHour.end() ? it->second : defaultRate;

        return hours*rate;
    }
};

class TimeSlabPricingPolicy : public PricingPolicy{
    double firstHourRate;
    double additionalHourRate;
public:
    TimeSlabPricingPolicy() : firstHourRate(5), additionalHourRate(15) {}

    double calculate(const Vehicle& v, long minutes) override{
        (void)v; //Since it's gonna be unused
        double hours = std::ceil(minutes/ 60.0);
        if(hours < 1) hours = 1;

        double price;
        if(hours == 1) price = firstHourRate;
        else price = firstHourRate + (hours-1)*additionalHourRate;

        return price;
    }
};

class ParkingLot{
public:
    std::vector<std::unique_ptr<Level>> levels;
    std::unordered_map<Vehicle*, ParkingInfo> parkedVehicles;
    // Vehicles are externally owned; ParkingLot does not manage lifetime
    std::unique_ptr<PricingPolicy> pricingPolicy;

    ParkingLot(std::unique_ptr<PricingPolicy> policy): pricingPolicy(std::move(policy)) {}

    bool parkVehicle(Vehicle* v){
        if(parkedVehicles.find(v) != parkedVehicles.end()) return false;
        for(auto& level: levels){
            Slot* slot = level->findSlot(v);

            if(slot){
                slot->parkVehicle(v);
                ParkingInfo info;
                info.slot = slot;
                info.vehicle = v;
                info.entry_time = std::chrono::steady_clock::now();
                parkedVehicles[v] = info;
                return true;
            }
        }
        return false;
    }

    bool unparkVehicle(Vehicle* v){
        auto it = parkedVehicles.find(v);
        if(it == parkedVehicles.end()) return false;

        ParkingInfo& info = it->second;
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::minutes> (now - info.entry_time);
        long minutes = duration.count();

        double charge = pricingPolicy->calculate(*v, minutes);

        info.slot->unparkVehicle();
        parkedVehicles.erase(it);

        std::cout << "Charge: Rs." << charge << std::endl;
        return true;
    }
};

/*
    The following is a basic and minimal driver code for the implementation above.
    
    The purpose here is to demonstrate that the implementation can handle multiple pricing policies with ease.

    Since there is no constructor to create slots in a level or levels in parking lot that job has to be done by the driver itself.

    Also, as per implementation there is no way for a parking lot to change it's pricing policy during program execution so we will need a new parking lot to demonstrate each parking policy.

    For the current demo we will park a car of size 2 in a slot of capacity 2. However other options are also created for experimentation.
*/

int main(){
    //Vehicles
    Bike b;
    Car c(2);
    Truck t(3);

    //Levels and Slots
    auto level1 = std::make_unique<Level>();
    level1->slots.push_back(std::make_unique<Slot>(2));
    level1->slots.push_back(std::make_unique<Slot>(4));
    level1->slots.push_back(std::make_unique<Slot>(8));

    auto level2 = std::make_unique<Level>();
    level2->slots.push_back(std::make_unique<Slot>(2));
    level2->slots.push_back(std::make_unique<Slot>(4));
    level2->slots.push_back(std::make_unique<Slot>(8));

    //Policy Demo 1: Vehicle Type Based Pricing Policy

    std::cout << "\n--------Vehicle Type based Pricing Policy--------\n"<<std::endl;

    ParkingLot lot1(std::make_unique<VehicleTypePricingPolicy>());
    lot1.levels.push_back(std::move(level1));

    lot1.parkVehicle(&c);
    lot1.unparkVehicle(&c);


    //Policy Demo 2: Time Slab Based Pricing Policy

    std::cout << "\n--------Time Slab based Pricing Policy--------\n"<<std::endl;

    ParkingLot lot2(std::make_unique<TimeSlabPricingPolicy>());
    lot2.levels.push_back(std::move(level2));

    lot2.parkVehicle(&c);

    //Time Simulation of 2 seconds for the demo
    std::this_thread::sleep_for(std::chrono::seconds(2));

    lot2.unparkVehicle(&c);
    return 0;
}