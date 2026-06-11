# Smart Parking Management System

Kigali City Parking Project — console-based parking management with slot configuration, vehicle entry/exit, fee calculation, and transaction history.

## Compile and Run

**Requirements:** C++ compiler with C++11 or later (e.g. MinGW g++, MSVC, or Clang).

```bash
g++ dsane.cpp -o dsa.exe
./dsa.exe
```

On Windows (PowerShell):

```powershell
g++ -std=c++17 -o dsa.exe DSANE.cpp
.\dsa.exe
```

> Close any running `dsa.exe` before recompiling if you get a "Permission denied" error.

## Default Parking Rates (per hour)

| Vehicle Type | Rate (RWF) |
|--------------|------------|
| Motorcycle   | 500        |
| Car          | 1,000      |
| Truck        | 1,000      |

Rates can be changed at runtime via **Menu Option 4**. Completed transactions keep the fee calculated at exit time; price updates only affect future exits.

**Billing rule:** Partial hours are rounded up (e.g. 15 minutes → 1 hour, 1 hour 20 minutes → 2 hours). Minimum charge is 1 hour.

## Plate Number Format

Valid plates must match: **RA + one letter, space, 3 digits, space, 1 letter**

Examples: `rac 302 d`, `rad 302 c`

## Menu Options

| # | Action |
|---|--------|
| 1 | Configure Parking Slot — add a slot (ID, vehicle type, zone) |
| 2 | Register Vehicle Entry — park a vehicle and allocate a slot |
| 3 | Register Vehicle Exit — release slot, calculate fee, save transaction |
| 4 | Update Parking Prices — change hourly rate for a vehicle type |
| 5 | Display Available Slots — list free slots |
| 6 | Display Parked Vehicles — list currently parked vehicles |
| 7 | Display Vehicle History — show completed parking transactions |
| 8 | Daily Revenue Report — total revenue from completed transactions |
| 9 | Exit |

## Test Inputs (Demo Walkthrough)

Run through these steps to demonstrate all features:

### 1. Configure slots (Option 1)

```
Slot ID: 1
Vehicle Type: Car
Zone: Downtown

Slot ID: 2
Vehicle Type: Motorcycle
Zone: Airport

Slot ID: 3
Vehicle Type: Truck
Zone: Industrial
```

### 2. Register vehicle entry (Option 2)

```
Plate Number: rac 302 d
Vehicle Type: Car
→ Allocated Slot: 1
```

Try duplicate entry with the same plate — expect: *"Vehicle already parked."*

Try invalid plate `ABC123` — expect: *"Invalid plate number."*

### 3. Display parked vehicles (Option 6)

Should show `rac 302 d` in slot 1.

### 4. Display available slots (Option 5)

Slots 2 and 3 should appear; slot 1 is occupied.

### 5. Update price (Option 4)

```
Vehicle Type: Car
New Price Per Hour: 1500
```

### 6. Register vehicle exit (Option 3)

```
Plate Number: rac 302 d
→ Receipt with hours charged and fee (uses current Car rate at exit)
```

### 7. Display history (Option 7) and revenue (Option 8)

History shows the completed transaction with stored fee. Revenue reflects total collected.

### 8. No-slot scenario

Fill all slots of one type, then try entry for that type — expect: *"No parking slot available."*

## Data Structure Choices

| Structure | Use | Justification |
|-----------|-----|---------------|
| `unordered_map<int, ParkingSlot>` | Parking slots by ID | O(1) lookup, insert, update by unique slot ID |
| `unordered_map<string, ParkingRecord>` | Active parked vehicles by plate | O(1) check for duplicate entry and fast exit lookup |
| `unordered_map<string, double>` | Tariffs by vehicle type | O(1) rate lookup at exit |
| `vector<ParkingTransaction>` | Completed transaction history | Sequential storage; efficient append and full traversal for reports |

## OOP Design

- **Encapsulation:** `ParkingSlot`, `ParkingRecord`, `ParkingTransaction` hide internal state behind getters and methods.
- **Inheritance:** `Car`, `Truck`, `Motorcycle` extend `Vehicle` with type-specific construction.
- **Abstraction:** `ParkingManager` coordinates slots, vehicles, tariffs, and history behind a single API.
- **Polymorphism:** `Vehicle` uses a virtual destructor, enabling safe extension through derived vehicle types.

## Input Validation

- Slot ID must be positive and unique
- Vehicle type must be Car, Truck, or Motorcycle
- Zone name allows letters, spaces, and hyphens
- Plate number must match the RA format described above
- Tariff updates must be a positive value
- Invalid menu input is handled gracefully
