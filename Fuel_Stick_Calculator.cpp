#include "framework.h"
#include "Fuel_Stick_Calculator.h"
#include <windows.h>
#include <commctrl.h>
#include <richedit.h>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <limits>
#include "AircraftBase.h"

#pragma comment(lib, "comctl32.lib")

// Define RichEdit constants if not already defined
#ifndef MSFTEDIT_CLASS
#define MSFTEDIT_CLASS L"RICHEDIT50W"
#endif

#ifndef EM_SETCHARFORMAT
#define EM_SETCHARFORMAT (WM_USER + 68)
#endif

#ifndef SCF_SELECTION
#define SCF_SELECTION 0x0001
#endif

#ifndef CFM_COLOR
#define CFM_COLOR 0x40000000
#endif

#ifndef CFM_BOLD
#define CFM_BOLD 0x00000001
#endif

#ifndef CFE_BOLD
#define CFE_BOLD 0x0001
#endif

#ifndef CFM_SIZE
#define CFM_SIZE 0x80000000
#endif

#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#define MAX_LOADSTRING 100
#define IDC_COMBO_AIRCRAFT 1001
#define IDC_EDIT_ARRIVAL 1002
#define IDC_EDIT_DEPARTURE 1003
#define IDC_EDIT_DENSITY 1004
#define IDC_BUTTON_CALCULATE 1005
#define IDC_BUTTON_CLEAR 1006
#define IDC_RICHEDIT_RESULTS 1007
#define IDC_STATIC_INFO 1008
#define IDC_EDIT_PITCH 1009
#define IDC_EDIT_ROLL 1010

// Global Variables
HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

// Control handles
HWND hComboAircraft;
HWND hEditArrival;
HWND hEditDeparture;
HWND hEditDensity;
HWND hEditPitch;
HWND hEditRoll;
HWND hButtonCalculate;
HWND hButtonClear;
HWND hRichEditResults;
HWND hStaticInfo;

// Aircraft Database
std::map<std::wstring, Aircraft> aircraftDatabase;

// Function declarations
ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
void InitializeAircraftData();
void CreateControls(HWND hWnd);
void OnAircraftSelectionChanged();
void OnCalculateClick();
void OnClearClick();
Aircraft GetBoeing_737_800();
Aircraft GetBoeing_757();
Aircraft GetAirbus_A220();
Aircraft GetAirbus_A320();
std::wstring FormatWithCommas(int number);

void AppendToResults(const std::wstring& text, COLORREF color, bool bold) {
    // Keep your original implementation
    CHARFORMAT2 cf = { 0 };
    cf.cbSize = sizeof(CHARFORMAT2);
    cf.dwMask = CFM_COLOR | CFM_SIZE;
    cf.crTextColor = color;
    cf.yHeight = 200;

    if (bold) {
        cf.dwMask |= CFM_BOLD;
        cf.dwEffects = CFE_BOLD;
    }

    int len = GetWindowTextLength(hRichEditResults);
    SendMessage(hRichEditResults, EM_SETSEL, len, len);
    SendMessage(hRichEditResults, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
    SendMessage(hRichEditResults, EM_REPLACESEL, FALSE, (LPARAM)text.c_str());
}

std::wstring FormatWithCommas(int value) {
    // Keep your original implementation
    std::wstring str = std::to_wstring(value);
    int pos = str.length() - 3;
    while (pos > 0) {
        str.insert(pos, L",");
        pos -= 3;
    }
    return str;
}

void OnCalculate()
{
    // 1) Get selected aircraft
    int sel = (int)SendMessage(hComboAircraft, CB_GETCURSEL, 0, 0);
    if (sel == CB_ERR)
    {
        MessageBox(NULL, L"Please select an aircraft.",
            L"Input Error", MB_OK | MB_ICONWARNING);
        return;
    }

    wchar_t aircraftName[256] = {};
    SendMessage(hComboAircraft, CB_GETLBTEXT, sel, (LPARAM)aircraftName);

    auto itAircraft = aircraftDatabase.find(aircraftName);
    if (itAircraft == aircraftDatabase.end())
    {
        MessageBox(NULL, L"Aircraft configuration not found.",
            L"Error", MB_OK | MB_ICONERROR);
        return;
    }

    const Aircraft& aircraft = itAircraft->second;

    // 2) Read fuel weights (lbs)
    wchar_t buffer[256] = {};

    GetWindowText(hEditArrival, buffer, 256);
    int arrivalLbs = _wtoi(buffer);

    GetWindowText(hEditDeparture, buffer, 256);
    int departureLbs = _wtoi(buffer);

    if (departureLbs <= arrivalLbs)
    {
        MessageBox(NULL,
            L"Departure fuel must be greater than arrival fuel.",
            L"Input Error", MB_OK | MB_ICONWARNING);
        return;
    }

    int upliftLbs = departureLbs - arrivalLbs;

    // 3) Fuel density (lbs/gal)
    GetWindowText(hEditDensity, buffer, 256);
    std::wstring densityStr(buffer);

    double fuelDensity = 6.7;
    if (!densityStr.empty())
    {
        fuelDensity = _wtof(buffer);
        if (fuelDensity < 6.0 || fuelDensity > 7.5)
        {
            MessageBox(NULL,
                L"Fuel density should be between 6.0 and 7.5 lbs/gal.\n"
                L"Using 6.7 by default.",
                L"Input Warning", MB_OK | MB_ICONWARNING);
            fuelDensity = 6.7;
        }
    }

    // 4) Pitch and roll
    GetWindowText(hEditPitch, buffer, 256);
    double pitchDegrees = _wtof(buffer);

    GetWindowText(hEditRoll, buffer, 256);
    double rollDegrees = _wtof(buffer);

    // 5) Convert lbs → gallons (rounded)
    auto LbsToGallons = [fuelDensity](int lbs) -> int
        {
            return static_cast<int>((static_cast<double>(lbs) / fuelDensity) + 0.5);
        };

    auto GallonsToLbs = [fuelDensity](int gal) -> int
        {
            return static_cast<int>((static_cast<double>(gal) * fuelDensity) + 0.5);
        };

    int arrivalGallons = LbsToGallons(arrivalLbs);
    int departureGallons = LbsToGallons(departureLbs);
    int upliftGallons = departureGallons - arrivalGallons;

    // 6) Distribute by tank priority (wings first, then center, etc.)
    std::vector<TankAllocation> arrivalAlloc =
        DistributeFuelByPriority(aircraft, arrivalGallons);
    std::vector<TankAllocation> departureAlloc =
        DistributeFuelByPriority(aircraft, departureGallons);

    // Quick lookup map: tankIndex -> arrival gallons
    std::map<int, int> arrivalByTank;
    for (const auto& a : arrivalAlloc)
        arrivalByTank[a.tankIndex] = a.gallons;

    // 7) Clear results
    SetWindowText(hRichEditResults, L"");
    std::wstringstream ss;

    // Header
    ss << L"═══════════════════════════════════════════════════════════════════\n";
    AppendToResults(ss.str(), RGB(0, 0, 0), false);

    ss.str(L""); ss.clear();
    ss << L"  FUEL STICK CALCULATION - " << aircraft.manufacturer
        << L" " << aircraft.type << L"\n";
    AppendToResults(ss.str(), RGB(0, 0, 139), true);

    ss.str(L""); ss.clear();
    ss << L"═══════════════════════════════════════════════════════════════════\n\n";
    AppendToResults(ss.str(), RGB(0, 0, 0), false);

    // Summary block
    ss.str(L""); ss.clear();
    ss << L"Arrival Fuel:    " << FormatWithCommas(arrivalLbs) << L" lbs (≈ "
        << FormatWithCommas(arrivalGallons) << L" gal)\n";
    AppendToResults(ss.str(), RGB(0, 0, 0), false);

    ss.str(L""); ss.clear();
    ss << L"Departure Fuel:  " << FormatWithCommas(departureLbs) << L" lbs (≈ "
        << FormatWithCommas(departureGallons) << L" gal)\n";
    AppendToResults(ss.str(), RGB(0, 0, 0), false);

    ss.str(L""); ss.clear();
    ss << L"Required Uplift: " << FormatWithCommas(upliftLbs) << L" lbs (≈ "
        << FormatWithCommas(upliftGallons) << L" gal)\n";
    AppendToResults(ss.str(), RGB(0, 100, 0), true);

    ss.str(L""); ss.clear();
    ss << L"Fuel Density:    " << std::fixed << std::setprecision(2)
        << fuelDensity << L" lbs/gal\n";
    AppendToResults(ss.str(), RGB(0, 0, 0), false);

    if (pitchDegrees != 0.0 || rollDegrees != 0.0)
    {
        ss.str(L""); ss.clear();
        ss << L"Pitch Angle:     " << std::fixed << std::setprecision(1)
            << pitchDegrees << L"°\n";
        AppendToResults(ss.str(), RGB(0, 0, 0), false);

        ss.str(L""); ss.clear();
        ss << L"Roll Angle:      " << std::fixed << std::setprecision(1)
            << rollDegrees << L"°\n";
        AppendToResults(ss.str(), RGB(0, 0, 0), false);
    }

    // starting from values at max and min, reduce or increase to what data we have
    double minPitch = std::numeric_limits<double>::infinity();
    double maxPitch = std::numeric_limits<double>::lowest();
    double minRoll = std::numeric_limits<double>::infinity();
    double maxRoll = std::numeric_limits<double>::lowest();
    bool   hasData = false;

    for (const auto& tank : aircraft.tanks)
    {
        for (const auto& stick : tank.fuelSticks)
        {
            for (const auto& rd : stick.readingData)
            {
                hasData = true;
                if (rd.pitch < minPitch) minPitch = rd.pitch;
                if (rd.pitch > maxPitch) maxPitch = rd.pitch;
                if (rd.roll < minRoll)  minRoll = rd.roll;
                if (rd.roll > maxRoll)  maxRoll = rd.roll;
            }
        }
    }

    if (hasData)
    {
        bool pitchOut = (pitchDegrees < minPitch || pitchDegrees > maxPitch);
        bool rollOut = (rollDegrees  < minRoll || rollDegrees  > maxRoll);

        if (pitchOut || rollOut)
        {
            ss.str(L""); ss.clear();
            ss << L"\n⚠ Pitch/Roll outside calibration data – results are extrapolated.\n"
                << L"   Calibrated pitch range: " << minPitch << L"° to " << maxPitch << L"°\n"
                << L"   Calibrated roll  range: " << minRoll << L"° to " << maxRoll << L"°\n\n";
            AppendToResults(ss.str(), RGB(178, 34, 34), false);
        }
        else
        {
            ss.str(L""); ss.clear();
            ss << L"\nCalibration note: pitch/roll are within the data set.\n\n";
            AppendToResults(ss.str(), RGB(0, 100, 0), false);
        }
    }
    else
    {
        ss.str(L""); ss.clear();
        ss << L"\n(No calibration data found for pitch/roll on this aircraft; "
            L"simple interpolation is used.)\n\n";
        AppendToResults(ss.str(), RGB(178, 34, 34), false);
    }

    // Spacer line
    ss.str(L""); ss.clear();
    ss << L"\n";
    AppendToResults(ss.str(), RGB(0, 0, 0), false);

    // 9) Per-tank arrival vs departure (both gallons and lbs) + departure stick
    ss.str(L""); ss.clear();
    ss << L"Per-tank fuel (arrival vs departure) and departure stick reading:\n";
    AppendToResults(ss.str(), RGB(0, 0, 139), true);

    ss.str(L""); ss.clear();
    ss << L"  Tank          Arr(gal) Arr(lbs)  Dep(gal) Dep(lbs)  Δ(gal)  Δ(lbs)  Stick  Reading(in)\n";
    ss << L"  ----------------------------------------------------------------------------------------\n";
    AppendToResults(ss.str(), RGB(0, 0, 0), false);

    for (const auto& dep : departureAlloc)
    {
        int tankIdx = dep.tankIndex;
        const TankConfiguration& tank = aircraft.tanks[tankIdx];

        int depGal = dep.gallons;
        int arrGal = 0;
        auto itArr = arrivalByTank.find(tankIdx);
        if (itArr != arrivalByTank.end())
            arrGal = itArr->second;

        int depLbsTank = GallonsToLbs(depGal);
        int arrLbsTank = GallonsToLbs(arrGal);
        int deltaGal = depGal - arrGal;
        int deltaLbs = depLbsTank - arrLbsTank;

        const FuelStick* stick = tank.GetStickForFuelAmount(depGal);

        std::wstring stickNumber = L"—";
        double stickReading = 0.0;
        bool hasStick = false;

        if (stick)
        {
            stickNumber = stick->stickNumber;
            stickReading = stick->GetStickReading(
                depGal, pitchDegrees, rollDegrees, fuelDensity);
            hasStick = true;
        }

        ss.str(L""); ss.clear();
        ss << L"  " << std::left << std::setw(12) << tank.tankName
            << std::right
            << std::setw(8) << arrGal
            << std::setw(9) << arrLbsTank
            << std::setw(9) << depGal
            << std::setw(9) << depLbsTank
            << std::setw(8) << deltaGal
            << std::setw(8) << deltaLbs
            << L"   " << std::setw(5) << stickNumber;

        if (hasStick)
        {
            ss << L"   " << std::fixed << std::setprecision(2)
                << std::setw(8) << stickReading;
        }

        ss << L"\n";
        AppendToResults(ss.str(), RGB(0, 0, 0), false);
    }

    ss.str(L""); ss.clear();
    ss << L"\n";
    AppendToResults(ss.str(), RGB(0, 0, 0), false);
}


// Entry point
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_FUELSTICKCALCULATOR, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_FUELSTICKCALCULATOR));

    MSG msg;

    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}

// Register window class
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_FUELSTICKCALCULATOR));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_FUELSTICKCALCULATOR);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

// Initialize window instance
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    // Initialize Common Controls
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_WIN95_CLASSES | ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icex);

    // Load RichEdit library
    LoadLibrary(L"Msftedit.dll");

    InitializeAircraftData();

    HWND hWnd = CreateWindowW(szWindowClass, L"Aircraft Fuel Stick Calculator - Atlantic Aviation FBO",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, 0, 850, 900, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    CreateControls(hWnd);

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

// Create UI controls
void CreateControls(HWND hWnd)
{
    HFONT hFont = CreateFont(
        18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

    HFONT hTitleFont = CreateFont(
        24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

    // Title
    HWND hTitle = CreateWindowW(L"STATIC", L"Aircraft Fuel Stick Calculator",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        10, 10, 810, 40, hWnd, nullptr, hInst, nullptr);
    SendMessage(hTitle, WM_SETFONT, (WPARAM)hTitleFont, TRUE);

    // Group Box - Inputs
    HWND hGroupInput = CreateWindowW(L"BUTTON", L"Fuel Information",
        WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
        10, 60, 810, 330, hWnd, nullptr, hInst, nullptr);
    SendMessage(hGroupInput, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Aircraft Type Label
    CreateWindowW(L"STATIC", L"Aircraft Type:",
        WS_VISIBLE | WS_CHILD,
        30, 95, 160, 25, hWnd, nullptr, hInst, nullptr);

    // Aircraft Type Combo
    hComboAircraft = CreateWindowW(L"COMBOBOX", L"",
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        200, 92, 250, 200, hWnd, (HMENU)IDC_COMBO_AIRCRAFT, hInst, nullptr);
    SendMessage(hComboAircraft, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Add aircraft types
    SendMessage(hComboAircraft, CB_ADDSTRING, 0, (LPARAM)L"Boeing 737-800");
    SendMessage(hComboAircraft, CB_ADDSTRING, 0, (LPARAM)L"Boeing 757");
    SendMessage(hComboAircraft, CB_ADDSTRING, 0, (LPARAM)L"Airbus A220");
    SendMessage(hComboAircraft, CB_ADDSTRING, 0, (LPARAM)L"Airbus A320");

    // Aircraft Info Label
    hStaticInfo = CreateWindowW(L"STATIC", L"",
        WS_VISIBLE | WS_CHILD,
        200, 125, 600, 25, hWnd, (HMENU)IDC_STATIC_INFO, hInst, nullptr);
    SendMessage(hStaticInfo, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Arrival Fuel Label
    CreateWindowW(L"STATIC", L"Arrival Fuel (Total lbs):",
        WS_VISIBLE | WS_CHILD,
        30, 160, 250, 25, hWnd, nullptr, hInst, nullptr);

    // Arrival Fuel Edit
    hEditArrival = CreateWindowW(L"EDIT", L"0",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
        280, 157, 150, 28, hWnd, (HMENU)IDC_EDIT_ARRIVAL, hInst, nullptr);
    SendMessage(hEditArrival, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Departure Fuel Label
    CreateWindowW(L"STATIC", L"Departure Fuel (Total lbs):",
        WS_VISIBLE | WS_CHILD,
        30, 200, 250, 25, hWnd, nullptr, hInst, nullptr);

    // Departure Fuel Edit
    hEditDeparture = CreateWindowW(L"EDIT", L"0",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
        280, 197, 150, 28, hWnd, (HMENU)IDC_EDIT_DEPARTURE, hInst, nullptr);
    SendMessage(hEditDeparture, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Fuel Density Label
    CreateWindowW(L"STATIC", L"Fuel Density:",
        WS_VISIBLE | WS_CHILD,
        30, 240, 150, 25, hWnd, nullptr, hInst, nullptr);

    // Fuel Density Edit
    hEditDensity = CreateWindowW(L"EDIT", L"6.7",
        WS_VISIBLE | WS_CHILD | WS_BORDER,
        280, 237, 150, 28, hWnd, (HMENU)IDC_EDIT_DENSITY, hInst, nullptr);
    SendMessage(hEditDensity, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Density Unit Label
    CreateWindowW(L"STATIC", L"lbs/gallon (Std Jet-A = 6.7)",
        WS_VISIBLE | WS_CHILD,
        445, 240, 250, 25, hWnd, nullptr, hInst, nullptr);

    // Pitch Label
    CreateWindowW(L"STATIC", L"Aircraft Pitch:",
        WS_VISIBLE | WS_CHILD,
        30, 280, 150, 25, hWnd, nullptr, hInst, nullptr);

    // Pitch Edit
    hEditPitch = CreateWindowW(L"EDIT", L"0",
        WS_VISIBLE | WS_CHILD | WS_BORDER,
        280, 277, 150, 28, hWnd, (HMENU)IDC_EDIT_PITCH, hInst, nullptr);
    SendMessage(hEditPitch, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Pitch Unit Label
    CreateWindowW(L"STATIC", L"degrees (+ nose up, - nose down)",
        WS_VISIBLE | WS_CHILD,
        445, 280, 300, 25, hWnd, nullptr, hInst, nullptr);

    // Roll Label
    CreateWindowW(L"STATIC", L"Aircraft Roll:",
        WS_VISIBLE | WS_CHILD,
        30, 320, 150, 25, hWnd, nullptr, hInst, nullptr);

    // Roll Edit
    hEditRoll = CreateWindowW(L"EDIT", L"0",
        WS_VISIBLE | WS_CHILD | WS_BORDER,
        280, 317, 150, 28, hWnd, (HMENU)IDC_EDIT_ROLL, hInst, nullptr);
    SendMessage(hEditRoll, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Roll Unit Label
    CreateWindowW(L"STATIC", L"degrees (+ right wing down, - left wing down)",
        WS_VISIBLE | WS_CHILD,
        445, 320, 350, 25, hWnd, nullptr, hInst, nullptr);

    // Calculate Button
    hButtonCalculate = CreateWindowW(L"BUTTON", L"Calculate Stick Readings",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        30, 355, 250, 35, hWnd, (HMENU)IDC_BUTTON_CALCULATE, hInst, nullptr);
    SendMessage(hButtonCalculate, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Clear Button
    hButtonClear = CreateWindowW(L"BUTTON", L"Clear",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        300, 355, 130, 35, hWnd, (HMENU)IDC_BUTTON_CLEAR, hInst, nullptr);
    SendMessage(hButtonClear, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Group Box - Results
    HWND hGroupResults = CreateWindowW(L"BUTTON", L"Fuel Stick Readings",
        WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
        10, 400, 810, 390, hWnd, nullptr, hInst, nullptr);
    SendMessage(hGroupResults, WM_SETFONT, (WPARAM)hFont, TRUE);

    // Results RichEdit
    hRichEditResults = CreateWindowExW(
        0, MSFTEDIT_CLASS, L"",
        WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
        25, 430, 780, 600, hWnd, (HMENU)IDC_RICHEDIT_RESULTS, hInst, nullptr);

    HFONT hMonoFont = CreateFont(
        16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
    SendMessage(hRichEditResults, WM_SETFONT, (WPARAM)hMonoFont, TRUE);
    SendMessage(hRichEditResults, EM_SETBKGNDCOLOR, 0, RGB(255, 255, 255));

    SetWindowTextW(hRichEditResults, L"Enter fuel in lbs and click Calculate to see stick readings.");
}

// Window Procedure
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        int wmEvent = HIWORD(wParam);

        if (wmId == IDC_COMBO_AIRCRAFT && wmEvent == CBN_SELCHANGE) {
            OnAircraftSelectionChanged();
        }
        else if (wmId == IDC_BUTTON_CALCULATE) {
            OnCalculateClick();
        }
        else if (wmId == IDC_BUTTON_CLEAR) {
            OnClearClick();
        }
        else {
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}


void OnAircraftSelectionChanged() {
    int index = SendMessage(hComboAircraft, CB_GETCURSEL, 0, 0);
    if (index == CB_ERR) return;

    wchar_t buffer[256];
    SendMessage(hComboAircraft, CB_GETLBTEXT, index, (LPARAM)buffer);
    std::wstring selectedType(buffer);

    auto it = aircraftDatabase.find(selectedType);
    if (it != aircraftDatabase.end()) {
        const Aircraft& aircraft = it->second;
        std::wstringstream ss;
        ss << aircraft.manufacturer << L" " << aircraft.type
            << L" - Total Capacity: " << FormatWithCommas(aircraft.totalCapacity) << L" gallons";
        SetWindowTextW(hStaticInfo, ss.str().c_str());
    }
}

void OnClearClick() {
    SetWindowTextW(hEditArrival, L"0");
    SetWindowTextW(hEditDeparture, L"0");
    SetWindowTextW(hEditDensity, L"6.7");
    SetWindowTextW(hEditPitch, L"0");
    SetWindowTextW(hEditRoll, L"0");
    SendMessage(hComboAircraft, CB_SETCURSEL, -1, 0);
    SetWindowTextW(hStaticInfo, L"");
    SetWindowTextW(hRichEditResults, L"Enter fuel in lbs and click Calculate to see stick readings.");
}

void OnCalculateClick() {
    OnCalculate();
}

void InitializeAircraftData()
{
    aircraftDatabase.clear();
    aircraftDatabase[L"Boeing 737-800"] = GetBoeing_737_800();
    aircraftDatabase[L"Boeing 757"] = GetBoeing_757();
    aircraftDatabase[L"Airbus A220"] = GetAirbus_A220();
    aircraftDatabase[L"Airbus A320"] = GetAirbus_A320();
}

