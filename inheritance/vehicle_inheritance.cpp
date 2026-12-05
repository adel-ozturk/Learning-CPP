#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Vehicle {
private:
    std::string p_sBrand;
    int p_iYear;

protected:
    int p_iMaxSpeed;
    bool p_bEngineRunning;

public:
    Vehicle(const std::string& sBrand, int iYear, int iMaxSpeed)
        : p_sBrand(sBrand), p_iYear(iYear), p_iMaxSpeed(iMaxSpeed), p_bEngineRunning(false) {
        std::cout << p_iYear << " " << p_sBrand << " vehicle created" << std::endl;
    }

    virtual ~Vehicle() {
        std::cout << p_iYear << " " << p_sBrand << " vehicle destroyed" << std::endl;
    }

    virtual void vDisplayInfo() const {
        std::cout << p_iYear << " " << p_sBrand
                  << " | Max Speed: " << p_iMaxSpeed << " km/h"
                  << " | Engine: " << (p_bEngineRunning ? "Running" : "Off") << std::endl;
    }

    void vStartEngine() {
        if (!p_bEngineRunning) {
            p_bEngineRunning = true;
            std::cout << p_sBrand << " engine started" << std::endl;
        }
    }

    void vStopEngine() {
        if (p_bEngineRunning) {
            p_bEngineRunning = false;
            std::cout << p_sBrand << " engine stopped" << std::endl;
        }
    }

    std::string sGetBrand() const { return p_sBrand; }
    int iGetYear() const { return p_iYear; }
};

class Car : public Vehicle {
private:
    int p_iNumDoors;
    bool p_bTrunkOpen;

public:
    Car(const std::string& sBrand, int iYear, int iMaxSpeed, int iDoors)
        : Vehicle(sBrand, iYear, iMaxSpeed), p_iNumDoors(iDoors), p_bTrunkOpen(false) {
        std::cout << "Car with " << p_iNumDoors << " doors created" << std::endl;
    }

    ~Car() override {
        std::cout << "Car " << sGetBrand() << " destroyed" << std::endl;
    }

    void vDisplayInfo() const override {
        Vehicle::vDisplayInfo();
        std::cout << "  Type: Car | Doors: " << p_iNumDoors
                  << " | Trunk: " << (p_bTrunkOpen ? "Open" : "Closed") << std::endl;
    }

    void vOpenTrunk() {
        p_bTrunkOpen = true;
        std::cout << sGetBrand() << " trunk opened" << std::endl;
    }
};

class Truck : public Vehicle {
private:
    double p_dPayloadCapacity;
    double p_dCurrentLoad;

public:
    Truck(const std::string& sBrand, int iYear, int iMaxSpeed, double dCapacity)
        : Vehicle(sBrand, iYear, iMaxSpeed), p_dPayloadCapacity(dCapacity), p_dCurrentLoad(0.0) {
        std::cout << "Truck with " << p_dPayloadCapacity << " ton capacity created" << std::endl;
    }

    ~Truck() override {
        std::cout << "Truck " << sGetBrand() << " destroyed" << std::endl;
    }

    void vDisplayInfo() const override {
        Vehicle::vDisplayInfo();
        std::cout << "  Type: Truck | Capacity: " << p_dPayloadCapacity
                  << " tons | Current Load: " << p_dCurrentLoad << " tons" << std::endl;
    }

    bool bLoadCargo(double dWeight) {
        if (dWeight <= 0.0) {
            std::cout << "Invalid cargo weight." << std::endl;
            return false;
        }
        if (p_dCurrentLoad + dWeight <= p_dPayloadCapacity) {
            p_dCurrentLoad += dWeight;
            std::cout << "Loaded " << dWeight << " tons onto " << sGetBrand() << std::endl;
            return true;
        }
        std::cout << "Cannot load " << dWeight << " tons - exceeds capacity!" << std::endl;
        return false;
    }
};

int main() {
    std::cout << "=== Vehicle Inheritance Hierarchy ===" << std::endl;

    Car sedan("BMW", 2024, 250, 4);
    sedan.vStartEngine();
    sedan.vOpenTrunk();
    sedan.vDisplayInfo();
    sedan.vStopEngine();

    std::cout << std::endl;

    Truck freighter("MAN", 2023, 120, 18.0);
    freighter.vStartEngine();
    freighter.bLoadCargo(10.5);
    freighter.bLoadCargo(10.0); // Exceeds capacity
    freighter.vDisplayInfo();

    std::cout << "\n--- Polymorphic Fleet ---\n";
    std::vector<std::unique_ptr<Vehicle>> vecFleet;
    vecFleet.push_back(std::make_unique<Car>("Audi", 2025, 240, 4));
    vecFleet.push_back(std::make_unique<Truck>("Volvo", 2022, 110, 22.0));

    for (const auto& pVehicle : vecFleet) {
        pVehicle->vStartEngine();
        pVehicle->vDisplayInfo();
    }

    std::cout << "\n--- Destroying Vehicles ---\n";
    return 0;
}
