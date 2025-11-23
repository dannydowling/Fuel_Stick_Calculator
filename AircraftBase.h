#pragma once
#include <string>
#include <vector>
#include <map>

// Forward declarations
struct FuelStick;
struct TankConfiguration;
struct Aircraft;

// Structure to hold a fuel reading for a specific pitch/roll/fuel amount combination
struct FuelReadingData {
    double pitch;           // Aircraft pitch in degrees (+ nose up, - nose down)
    double roll;            // Aircraft roll in degrees (+ right wing down, - left wing down)
    int fuelGallons;        // Actual fuel amount in gallons
    double stickReading;    // Expected stick reading in inches

    FuelReadingData() : pitch(0.0), roll(0.0), fuelGallons(0), stickReading(0.0) {}

    FuelReadingData(double p, double r, int gal, double reading)
        : pitch(p), roll(r), fuelGallons(gal), stickReading(reading) {
    }
};

// Fuel stick definition with compensation data
struct FuelStick {
    std::wstring stickNumber;       // e.g., "1L", "2C", "3R"
    int minGallons;                 // Minimum fuel amount for this stick
    int maxGallons;                 // Maximum fuel amount for this stick
    std::wstring description;       // Description of fuel level

    // Table of readings: organized by pitch, then roll, then fuel amount
    std::vector<FuelReadingData> readingData;

    // Default constructor
    FuelStick() : stickNumber(L""), minGallons(0), maxGallons(0), description(L"") {}

    FuelStick(std::wstring num, int minG, int maxG, std::wstring desc)
        : stickNumber(num), minGallons(minG), maxGallons(maxG), description(desc) {
    }

    // Add a reading data point
    void AddReading(double pitch, double roll, int gallons, double stickReading) {
        readingData.push_back(FuelReadingData(pitch, roll, gallons, stickReading));
    }

    // Check if fuel amount is in range for this stick
    bool IsInRange(int gallons) const {
        return gallons >= minGallons && gallons <= maxGallons;
    }

    // Get stick reading with interpolation
    double GetStickReading(int gallons, double pitch, double roll, double density) const;

    // Get effective fuel amount (accounting for pitch/roll)
    int GetEffectiveFuelAmount(int actualGallons, double pitch, double roll) const {
        // For this implementation, return actual gallons
        // The compensation is handled in GetStickReading
        return actualGallons;
    }
};

// Tank configuration
struct TankConfiguration {
    std::wstring tankName;          // e.g., "Left Main", "Center", "Right Main"
    int capacity;                   // Maximum capacity in gallons
    std::vector<FuelStick> fuelSticks;  // List of fuel sticks for this tank
    int fuelPriority;               // Fill priority (1=fill first, 2=fill second, etc.)
    std::wstring position;          // Tank position: "Left", "Right", "Center"

    // Default constructor
    TankConfiguration() : tankName(L""), capacity(0), fuelPriority(1), position(L"Center") {}

    TankConfiguration(std::wstring name, int cap, int priority, std::wstring pos)
        : tankName(name), capacity(cap), fuelPriority(priority), position(pos) {
    }

    // Get the appropriate stick for a given fuel amount
    const FuelStick* GetStickForFuelAmount(int gallons) const {
        for (const auto& stick : fuelSticks) {
            if (stick.IsInRange(gallons)) {
                return &stick;
            }
        }
        return nullptr;
    }
};

// Complete aircraft configuration
struct Aircraft {
    std::wstring type;              // e.g., "737-800", "A320"
    std::wstring manufacturer;      // e.g., "Boeing", "Airbus"
    std::vector<TankConfiguration> tanks;
    int totalCapacity;

    // Default constructor
    Aircraft() : type(L""), manufacturer(L""), totalCapacity(0) {}

    Aircraft(std::wstring t, std::wstring m)
        : type(t), manufacturer(m), totalCapacity(0) {
    }

    void CalculateTotalCapacity() {
        totalCapacity = 0;
        for (const auto& tank : tanks) {
            totalCapacity += tank.capacity;
        }
    }
};

// Utility structure for tank allocation
struct TankAllocation {
    int tankIndex;
    int gallons;
    std::wstring tankName;
};

// Helper function to distribute fuel by priority
std::vector<TankAllocation> DistributeFuelByPriority(
    const Aircraft& aircraft,
    int totalFuelGallons);