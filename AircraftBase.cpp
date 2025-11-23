#include "AircraftBase.h"
#include <cmath>
#include <algorithm>
#include <limits>

// Helper function to calculate distance in 3D space (pitch, roll, gallons)
static double CalculateDistance(double pitch1, double roll1, int gal1,
    double pitch2, double roll2, int gal2) {
    // Normalize gallons to similar scale as angles (divide by 100)
    double galNorm1 = gal1 / 100.0;
    double galNorm2 = gal2 / 100.0;

    double dp = pitch1 - pitch2;
    double dr = roll1 - roll2;
    double dg = galNorm1 - galNorm2;

    return std::sqrt(dp * dp + dr * dr + dg * dg);
}

// FuelStick::GetStickReading - Get reading with interpolation
double FuelStick::GetStickReading(int gallons, double pitch, double roll, double density) const {
    // If no reading data, return simple estimate
    if (readingData.empty()) {
        return (gallons - minGallons) * 0.03; // Fallback: 0.03 inches per gallon
    }

    // Find the nearest data points and interpolate
    std::vector<std::pair<double, const FuelReadingData*>> nearestPoints;

    for (const auto& reading : readingData) {
        double dist = CalculateDistance(pitch, roll, gallons,
            reading.pitch, reading.roll, reading.fuelGallons);
        nearestPoints.push_back({ dist, &reading });
    }

    // Sort by distance
    std::sort(nearestPoints.begin(), nearestPoints.end(),
        [](const auto& a, const auto& b) { return a.first < b.first; });

    // Use up to 4 nearest points for interpolation
    int numPoints = std::min(4, static_cast<int>(nearestPoints.size()));

    if (numPoints == 0) {
        return (gallons - minGallons) * 0.03;
    }

    // If we have an exact match (distance very close to 0), use it directly
    if (nearestPoints[0].first < 0.01) {
        double baseReading = nearestPoints[0].second->stickReading;
        // Apply density correction (referenced to 6.7 lbs/gal)
        return baseReading * (6.7 / density);
    }

    // Inverse distance weighted interpolation
    double totalWeight = 0.0;
    double weightedSum = 0.0;

    for (int i = 0; i < numPoints; i++) {
        double dist = nearestPoints[i].first;
        if (dist < 0.01) dist = 0.01; // Avoid division by zero

        double weight = 1.0 / (dist * dist); // Inverse square distance
        totalWeight += weight;
        weightedSum += weight * nearestPoints[i].second->stickReading;
    }

    double interpolatedReading = weightedSum / totalWeight;

    // Apply density correction (referenced to 6.7 lbs/gal)
    return interpolatedReading * (6.7 / density);
}

// DistributeFuelByPriority implementation
std::vector<TankAllocation> DistributeFuelByPriority(
    const Aircraft& aircraft,
    int totalFuelGallons) {

    std::vector<TankAllocation> allocations;

    // Initialize all tanks with 0 gallons
    for (size_t i = 0; i < aircraft.tanks.size(); i++) {
        allocations.push_back({
            static_cast<int>(i),
            0,
            aircraft.tanks[i].tankName
            });
    }

    if (totalFuelGallons <= 0) {
        return allocations;
    }

    int remainingFuel = totalFuelGallons;

    // Group tanks by priority level
    std::map<int, std::vector<int>> priorityGroups;
    for (size_t i = 0; i < aircraft.tanks.size(); i++) {
        int priority = aircraft.tanks[i].fuelPriority;
        priorityGroups[priority].push_back(static_cast<int>(i));
    }

    // Process priority groups in order (std::map keeps them sorted by key)
    for (const auto& priorityPair : priorityGroups) {
        if (remainingFuel <= 0) break;

        const std::vector<int>& tankIndices = priorityPair.second;

        // Calculate total capacity for this priority level
        int groupCapacity = 0;
        for (int idx : tankIndices) {
            groupCapacity += aircraft.tanks[idx].capacity;
        }

        // How much fuel can this priority group take?
        int fuelToDistribute = (remainingFuel < groupCapacity) ? remainingFuel : groupCapacity;

        // Number of tanks in this group
        int numTanks = static_cast<int>(tankIndices.size());

        // Distribute fuel evenly among tanks in this priority group
        int basePerTank = fuelToDistribute / numTanks;
        int extraGallons = fuelToDistribute % numTanks;

        for (int i = 0; i < numTanks; i++) {
            int tankIdx = tankIndices[i];
            int tankCapacity = aircraft.tanks[tankIdx].capacity;

            // Each tank gets base amount
            int tankAllocation = basePerTank;

            // First few tanks get 1 extra gallon each (to handle remainder)
            if (i < extraGallons) {
                tankAllocation += 1;
            }

            // Don't exceed tank capacity
            if (tankAllocation > tankCapacity) {
                tankAllocation = tankCapacity;
            }

            // Update the allocation for this tank
            allocations[tankIdx].gallons = tankAllocation;

            // Reduce remaining fuel
            remainingFuel -= tankAllocation;
        }
    }

    return allocations;
}