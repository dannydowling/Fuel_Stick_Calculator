#include "AircraftBase.h"

/*
 * QUICK START TEMPLATE - Boeing 737-800
 *
 * This simplified version shows the MINIMUM data needed to get started.
 * You can expand it later by adding more pitch/roll data points.
 *
 * MINIMUM DATA PER STICK:
 * - 3-5 level flight readings (pitch=0, roll=0)
 *
 * TO EXPAND:
 * - Add pitch variations: -5, -3, +3, +5 degrees
 * - Add roll variations: -5, -3, +3, +5 degrees
 * - Add combined pitch+roll scenarios
 *
 * See the full Boeing_737-800.cpp and DATA_ENTRY_GUIDE.md for details.
 */

Aircraft GetTemplate_QuickStart() {
    Aircraft aircraft(L"Template", L"Boeing");

    // ========================================================================
    // LEFT MAIN TANK - 2,770 gallons
    // ========================================================================
    TankConfiguration leftMain(L"Left Main", 2770, 1, L"Left");

    // Stick 1L: 0-400 gallons
    FuelStick stick1L(L"1L", 0, 400, L"Low level");
    stick1L.AddReading(0.0, 0.0, 0, 0.0);
    stick1L.AddReading(0.0, 0.0, 200, 5.0);
    stick1L.AddReading(0.0, 0.0, 400, 10.0);
    leftMain.fuelSticks.push_back(stick1L);

    // Stick 2L: 350-700 gallons
    FuelStick stick2L(L"2L", 350, 700, L"Lower-mid level");
    stick2L.AddReading(0.0, 0.0, 350, 0.0);
    stick2L.AddReading(0.0, 0.0, 525, 4.9);
    stick2L.AddReading(0.0, 0.0, 700, 9.8);
    leftMain.fuelSticks.push_back(stick2L);

    // Stick 3L: 650-1000 gallons
    FuelStick stick3L(L"3L", 650, 1000, L"Mid-low level");
    stick3L.AddReading(0.0, 0.0, 650, 0.0);
    stick3L.AddReading(0.0, 0.0, 825, 5.25);
    stick3L.AddReading(0.0, 0.0, 1000, 10.5);
    leftMain.fuelSticks.push_back(stick3L);

    // Stick 4L: 950-1400 gallons
    FuelStick stick4L(L"4L", 950, 1400, L"Mid level");
    stick4L.AddReading(0.0, 0.0, 950, 0.0);
    stick4L.AddReading(0.0, 0.0, 1175, 7.2);
    stick4L.AddReading(0.0, 0.0, 1400, 14.4);
    leftMain.fuelSticks.push_back(stick4L);

    // Stick 5L: 1350-1800 gallons
    FuelStick stick5L(L"5L", 1350, 1800, L"Mid-high level");
    stick5L.AddReading(0.0, 0.0, 1350, 0.0);
    stick5L.AddReading(0.0, 0.0, 1575, 7.65);
    stick5L.AddReading(0.0, 0.0, 1800, 15.3);
    leftMain.fuelSticks.push_back(stick5L);

    // Stick 6L: 1750-2300 gallons
    FuelStick stick6L(L"6L", 1750, 2300, L"Upper-mid level");
    stick6L.AddReading(0.0, 0.0, 1750, 0.0);
    stick6L.AddReading(0.0, 0.0, 2025, 9.9);
    stick6L.AddReading(0.0, 0.0, 2300, 19.8);
    leftMain.fuelSticks.push_back(stick6L);

    // Stick 7L: 2250-2770 gallons
    FuelStick stick7L(L"7L", 2250, 2770, L"High level");
    stick7L.AddReading(0.0, 0.0, 2250, 0.0);
    stick7L.AddReading(0.0, 0.0, 2510, 9.88);
    stick7L.AddReading(0.0, 0.0, 2770, 19.76);
    leftMain.fuelSticks.push_back(stick7L);

    // ========================================================================
    // CENTER TANK - 1,135 gallons
    // ========================================================================
    TankConfiguration center(L"Center", 1135, 2, L"Center");

    // Stick 1C: 0-200 gallons
    FuelStick stick1C(L"1C", 0, 200, L"Low level");
    stick1C.AddReading(0.0, 0.0, 0, 0.0);
    stick1C.AddReading(0.0, 0.0, 100, 3.0);
    stick1C.AddReading(0.0, 0.0, 200, 6.0);
    center.fuelSticks.push_back(stick1C);

    // Stick 2C: 150-400 gallons
    FuelStick stick2C(L"2C", 150, 400, L"Lower-mid level");
    stick2C.AddReading(0.0, 0.0, 150, 0.0);
    stick2C.AddReading(0.0, 0.0, 275, 4.0);
    stick2C.AddReading(0.0, 0.0, 400, 8.0);
    center.fuelSticks.push_back(stick2C);

    // Stick 3C: 350-600 gallons
    FuelStick stick3C(L"3C", 350, 600, L"Mid level");
    stick3C.AddReading(0.0, 0.0, 350, 0.0);
    stick3C.AddReading(0.0, 0.0, 475, 4.375);
    stick3C.AddReading(0.0, 0.0, 600, 8.75);
    center.fuelSticks.push_back(stick3C);

    // Stick 4C: 550-800 gallons
    FuelStick stick4C(L"4C", 550, 800, L"Mid-high level");
    stick4C.AddReading(0.0, 0.0, 550, 0.0);
    stick4C.AddReading(0.0, 0.0, 675, 4.625);
    stick4C.AddReading(0.0, 0.0, 800, 9.25);
    center.fuelSticks.push_back(stick4C);

    // Stick 5C: 750-1135 gallons
    FuelStick stick5C(L"5C", 750, 1135, L"High level");
    stick5C.AddReading(0.0, 0.0, 750, 0.0);
    stick5C.AddReading(0.0, 0.0, 942, 7.68);
    stick5C.AddReading(0.0, 0.0, 1135, 15.4);
    center.fuelSticks.push_back(stick5C);

    // ========================================================================
    // RIGHT MAIN TANK - 2,770 gallons
    // ========================================================================
    TankConfiguration rightMain(L"Right Main", 2770, 1, L"Right");

    // Stick 1R: 0-400 gallons
    FuelStick stick1R(L"1R", 0, 400, L"Low level");
    stick1R.AddReading(0.0, 0.0, 0, 0.0);
    stick1R.AddReading(0.0, 0.0, 200, 5.0);
    stick1R.AddReading(0.0, 0.0, 400, 10.0);
    rightMain.fuelSticks.push_back(stick1R);

    // Stick 2R: 350-700 gallons
    FuelStick stick2R(L"2R", 350, 700, L"Lower-mid level");
    stick2R.AddReading(0.0, 0.0, 350, 0.0);
    stick2R.AddReading(0.0, 0.0, 525, 4.9);
    stick2R.AddReading(0.0, 0.0, 700, 9.8);
    rightMain.fuelSticks.push_back(stick2R);

    // Stick 3R: 650-1000 gallons
    FuelStick stick3R(L"3R", 650, 1000, L"Mid-low level");
    stick3R.AddReading(0.0, 0.0, 650, 0.0);
    stick3R.AddReading(0.0, 0.0, 825, 5.25);
    stick3R.AddReading(0.0, 0.0, 1000, 10.5);
    rightMain.fuelSticks.push_back(stick3R);

    // Stick 4R: 950-1400 gallons
    FuelStick stick4R(L"4R", 950, 1400, L"Mid level");
    stick4R.AddReading(0.0, 0.0, 950, 0.0);
    stick4R.AddReading(0.0, 0.0, 1175, 7.2);
    stick4R.AddReading(0.0, 0.0, 1400, 14.4);
    rightMain.fuelSticks.push_back(stick4R);

    // Stick 5R: 1350-1800 gallons
    FuelStick stick5R(L"5R", 1350, 1800, L"Mid-high level");
    stick5R.AddReading(0.0, 0.0, 1350, 0.0);
    stick5R.AddReading(0.0, 0.0, 1575, 7.65);
    stick5R.AddReading(0.0, 0.0, 1800, 15.3);
    rightMain.fuelSticks.push_back(stick5R);

    // Stick 6R: 1750-2300 gallons
    FuelStick stick6R(L"6R", 1750, 2300, L"Upper-mid level");
    stick6R.AddReading(0.0, 0.0, 1750, 0.0);
    stick6R.AddReading(0.0, 0.0, 2025, 9.9);
    stick6R.AddReading(0.0, 0.0, 2300, 19.8);
    rightMain.fuelSticks.push_back(stick6R);

    // Stick 7R: 2250-2770 gallons
    FuelStick stick7R(L"7R", 2250, 2770, L"High level");
    stick7R.AddReading(0.0, 0.0, 2250, 0.0);
    stick7R.AddReading(0.0, 0.0, 2510, 9.88);
    stick7R.AddReading(0.0, 0.0, 2770, 19.76);
    rightMain.fuelSticks.push_back(stick7R);

    // ========================================================================
    // Assemble aircraft
    // ========================================================================
    aircraft.tanks.push_back(leftMain);
    aircraft.tanks.push_back(center);
    aircraft.tanks.push_back(rightMain);
    aircraft.CalculateTotalCapacity();

    return aircraft;
}

/*
 * TO EXPAND THIS TEMPLATE:
 *
 * For each stick where you want pitch compensation, add lines like:
 *
 *   stick1L.AddReading(-5.0, 0.0, 200, 5.3);   // 5° nose down
 *   stick1L.AddReading(-3.0, 0.0, 200, 5.15);  // 3° nose down
 *   stick1L.AddReading(3.0, 0.0, 200, 4.85);   // 3° nose up
 *   stick1L.AddReading(5.0, 0.0, 200, 4.7);    // 5° nose up
 *
 * For roll compensation:
 *
 *   // LEFT TANK:
 *   stick1L.AddReading(0.0, -3.0, 200, 5.4);   // Left wing down
 *   stick1L.AddReading(0.0, 3.0, 200, 4.6);    // Right wing down
 *
 *   // RIGHT TANK (note reversed values):
 *   stick1R.AddReading(0.0, -3.0, 200, 4.6);   // Left wing down
 *   stick1R.AddReading(0.0, 3.0, 200, 5.4);    // Right wing down
 *
 * See DATA_ENTRY_GUIDE.md for complete instructions!
 */