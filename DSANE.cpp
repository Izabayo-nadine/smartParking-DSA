#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <ctime>
#include <cmath>
#include <iomanip>
#include <limits>
#include <regex>
#include <sstream>
#include <algorithm>

using namespace std;

/*
    SMART PARKING MANAGEMENT SYSTEM
    Kigali City Parking Project

    Default Tariffs:
    Motorcycle = 500 RWF/hour
    Car = 1000 RWF/hour
    Truck = 1000 RWF/hour
*/

// VEHICLE BASE CLASS
class Vehicle {
protected:
    string plateNumber;
    string vehicleType;

public:
    Vehicle() {}

    Vehicle(string plate, string type)
        : plateNumber(plate), vehicleType(type) {}

    virtual ~Vehicle() {}

    string getPlateNumber() const {
        return plateNumber;
    }

    string getVehicleType() const {
        return vehicleType;
    }

    virtual void displayInfo() const {
        cout << "Plate: " << plateNumber
             << " | Type: " << vehicleType;
    }
};

// Derived vehicle types (inheritance + polymorphism)

class Car : public Vehicle {
public:
    Car(string plate) : Vehicle(plate, "Car") {}

    void displayInfo() const override {
        cout << "Plate: " << plateNumber;
    }
};

class Truck : public Vehicle {
public:
    Truck(string plate) : Vehicle(plate, "Truck") {}

    void displayInfo() const override {
        cout << "Plate: " << plateNumber;
             
    }
};

class Motorcycle : public Vehicle {
public:
    Motorcycle(string plate) : Vehicle(plate, "Motorcycle") {}

    void displayInfo() const override {
        cout << "Plate: " << plateNumber;
             
    }
};

// Factory: creates the correct Vehicle subclass from a normalized type string
Vehicle* createVehicle(const string& plate, const string& normalizedType) {
    if (normalizedType == "Car")
        return new Car(plate);
    if (normalizedType == "Truck")
        return new Truck(plate);
    if (normalizedType == "Motorcycle")
        return new Motorcycle(plate);
    return nullptr;
}

// Represents a physical parking space with a type restriction and zone
class ParkingSlot {
private:
    int slotId;
    string supportedType;
    string zone;
    bool occupied;

public:
    ParkingSlot() {
        slotId = 0;
        occupied = false;
    }

    ParkingSlot(int id,
                string type,
                string zoneName)
    {
        slotId = id;
        supportedType = type;
        zone = zoneName;
        occupied = false;
    }

    int getSlotId() const {
        return slotId;
    }

    string getSupportedType() const {
        return supportedType;
    }

    string getZone() const {
        return zone;
    }

    bool isOccupied() const {
        return occupied;
    }

    bool isAvailable() const {
        return !occupied;
    }

    void occupy() {
        occupied = true;
    }

    void release() {
        occupied = false;
    }
};

// Tracks a vehicle currently parked (keyed by plate in activeVehicles map)
class ParkingRecord {
private:
    string plateNumber;
    string vehicleType;
    int slotId;
    time_t entryTime;

public:
    ParkingRecord() : slotId(0), entryTime(0) {}

    ParkingRecord(string plate,
                  string type,
                  int slot,
                  time_t entry)
    {
        plateNumber = plate;
        vehicleType = type;
        slotId = slot;
        entryTime = entry;
    }

    string getPlateNumber() const {
        return plateNumber;
    }

    string getVehicleType() const {
        return vehicleType;
    }

    int getSlotId() const {
        return slotId;
    }

    time_t getEntryTime() const {
        return entryTime;
    }
};

// Immutable record of a completed parking session (stored in history vector)
class ParkingTransaction {
private:
    string plateNumber;
    string vehicleType;
    int slotId;

    time_t entryTime;
    time_t exitTime;

    int durationHours;
    double fee;

public:
    ParkingTransaction(
        string plate,
        string type,
        int slot,
        time_t entry,
        time_t exitT,
        int duration,
        double amount)
    {
        plateNumber = plate;
        vehicleType = type;
        slotId = slot;
        entryTime = entry;
        exitTime = exitT;
        durationHours = duration;
        fee = amount;
    }

    double getFee() const {
        return fee;
    }

    string getPlateNumber() const { return plateNumber; }
    string getVehicleType() const { return vehicleType; }
    int getSlotId() const { return slotId; }
    time_t getEntryTime() const { return entryTime; }
    time_t getExitTime() const { return exitTime; }
    int getDurationHours() const { return durationHours; }

    void display() const {
        cout << "\nPlate: " << plateNumber;
        cout << "\nType: " << vehicleType;
        cout << "\nSlot: " << slotId;
        cout << "\nHours: " << durationHours;
        cout << "\nFee: " << fee << " RWF";
        cout << "\n----------------------";
    }
};

// Central controller — owns all data and business logic
class ParkingManager {

private:

    unordered_map<int, ParkingSlot> parkingSlots;       // slot ID -> slot details
    unordered_map<string, ParkingRecord> activeVehicles; // plate -> active session
    vector<ParkingTransaction> history;                  // completed exits
    unordered_map<string, double> tariffs;               // vehicle type -> RWF/hour

public:

    ParkingManager() {

        tariffs["Motorcycle"] = 500;
        tariffs["Car"] = 1000;
        tariffs["Truck"] = 1000;
    }

    // --- Input validation helpers ---

    // Converts input to lowercase so "car", "Car", and "CAR" are all accepted
    string toLowerCase(const string& s) {
        string result = s;
        for (char& c : result) {
            if (c >= 'A' && c <= 'Z')
                c = static_cast<char>(c - 'A' + 'a');
        }
        return result;
    }

    // Maps user input to canonical type names: Car, Truck, Motorcycle
    bool normalizeVehicleType(const string& type, string& normalized) {
        string lower = toLowerCase(type);

        if (lower == "car") {
            normalized = "Car";
            return true;
        }
        if (lower == "truck") {
            normalized = "Truck";
            return true;
        }
        if (lower == "motorcycle") {
            normalized = "Motorcycle";
            return true;
        }
        return false;
    }

    

    bool isValidVehicleType(const string& type) {
        string normalized;
        return normalizeVehicleType(type, normalized);
    }

    // Zone names may only contain letters, spaces, and hyphens
    bool isValidZone(const string& zone) {

        regex pattern("^[A-Za-z -]+$");

        return regex_match(zone, pattern);
    }

    // Reads a full line — required for plate numbers that contain spaces
    void readInputLine(string& line) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, line);
    }

    bool isValidPlate(const string& plate, const string& normalizedType) {

        if (plate.empty())
            return false;

        // Car/Truck: RA + letter + space + 3 digits + space + letter  (e.g. RAB 123 A)
        regex carTruckPattern("^RA[A-Za-z] [0-9]{3} [A-Za-z]$");
        // Motorcycle: R + letter + space + 3 digits + space + letter  (e.g. RA 123 B)
        regex motorcyclePattern("^R[A-Za-z] [0-9]{3} [A-Za-z]$");

        if (normalizedType == "Car" || normalizedType == "Truck")
            return regex_match(plate, carTruckPattern);

        if (normalizedType == "Motorcycle")
            return regex_match(plate, motorcyclePattern);

        return false;
    }

    // Formats a Unix timestamp for display (YYYY-MM-DD HH:MM:SS)
    string formatDateTime(time_t timestamp) const {
        tm* local = localtime(&timestamp);
        if (!local)
            return "N/A";

        ostringstream formatted;
        formatted << put_time(local, "%Y-%m-%d %H:%M:%S");
        return formatted.str();
    }

    // Used by daily revenue report to filter transactions by exit date
    bool isSameDay(time_t first, time_t second) const {
        tm firstDay {};
        tm secondDay {};

        if (tm* firstPtr = localtime(&first))
            firstDay = *firstPtr;
        else
            return false;

        if (tm* secondPtr = localtime(&second))
            secondDay = *secondPtr;
        else
            return false;

        return firstDay.tm_year == secondDay.tm_year
            && firstDay.tm_yday == secondDay.tm_yday;
    }

    // Billing: partial hours round up (ceiling); minimum charge is 1 hour
    int calculateBillableHours(time_t entry, time_t exitTime) const {
        double seconds =
            static_cast<double>(exitTime) - static_cast<double>(entry);
        if (seconds < 0)
            seconds = 0;

        double minutes = seconds / 60.0;
        int hours = static_cast<int>(ceil(minutes / 60.0));
        if (hours <= 0)
            hours = 1;
        return hours;
    }

    // --- Slot management ---

    void addParkingSlot() {

        int id;
        string type;
        string zone;

        cout << "\nSlot ID: ";
        cin >> id;

        if(id <= 0) {
            cout << "Invalid Slot ID.\n";
            return;
        }

        if(parkingSlots.count(id)) {
            cout << "Slot ID already exists.\n";
            return;
        }

        cout << "Vehicle Type (Car/Truck/Motorcycle): ";
        cin >> type;

        string normalizedType;
        if(!normalizeVehicleType(type, normalizedType)) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        cin.ignore();

        cout << "Zone: ";
        getline(cin, zone);

        if(!isValidZone(zone)) {
            cout << "Invalid zone name.\n";
            return;
        }

        parkingSlots[id] =
            ParkingSlot(id, normalizedType, zone);

        cout << "Parking Slot Added Successfully.\n";
        cout << "Status: Available\n";
    }

    // Renders all slots as a table; column widths adjust to content length
    void displayAllSlots() {
        if (parkingSlots.empty()) {
            cout << "\nNo parking slots configured.\n";
            return;
        }

        vector<int> slotIds;
        slotIds.reserve(parkingSlots.size());
        for (const auto& slot : parkingSlots)
            slotIds.push_back(slot.first);

        // Sort IDs so rows appear in ascending order regardless of map iteration
        sort(slotIds.begin(), slotIds.end());

        // Dynamically size columns to fit the longest zone/type name
        size_t zoneColWidth = 4;
        size_t typeColWidth = 4;
        for (int id : slotIds) {
            const ParkingSlot& slot = parkingSlots.at(id);
            zoneColWidth = max(zoneColWidth, slot.getZone().length());
            typeColWidth = max(typeColWidth, slot.getSupportedType().length());
        }

        const size_t idColWidth = 7;
        const size_t statusColWidth = 9;

        // Lambda draws a table border row (+---+---+...)
        auto printRow = [&](char left, char fill, char mid, char right) {
            cout << left
                 << string(idColWidth + 2, fill) << mid
                 << string(typeColWidth + 2, fill) << mid
                 << string(zoneColWidth + 2, fill) << mid
                 << string(statusColWidth + 2, fill) << right << "\n";
        };

        cout << "\nALL PARKING SLOTS\n";
        printRow('+', '-', '+', '+');
        cout << "| " << left << setw(idColWidth) << "Slot ID"
             << " | " << setw(typeColWidth) << "Type"
             << " | " << setw(zoneColWidth) << "Zone"
             << " | " << setw(statusColWidth) << "Status" << " |\n";
        printRow('+', '-', '+', '+');

        for (int id : slotIds) {
            const ParkingSlot& slot = parkingSlots.at(id);
            cout << "| " << left << setw(idColWidth) << slot.getSlotId()
                 << " | " << setw(typeColWidth) << slot.getSupportedType()
                 << " | " << setw(zoneColWidth) << slot.getZone()
                 << " | " << setw(statusColWidth)
                 << (slot.isAvailable() ? "Available" : "Occupied")
                 << " |\n";
        }

        printRow('+', '-', '+', '+');
    }

    // --- Vehicle entry / exit ---

    void registerVehicleEntry() {

        string plate;
        string type;

        cout << "\nPlate Number: ";
        readInputLine(plate);

        cout << "Vehicle Type (Car/Truck/Motorcycle): ";
        cin >> type;

        string normalizedType;
        if(!normalizeVehicleType(type, normalizedType)) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        if(!isValidPlate(plate, normalizedType)) {
            cout << "Invalid plate number.\n";
            return;
        }

        if(activeVehicles.count(plate)) {
            cout << "Vehicle already parked.\n";
            return;
        }

        // Demonstrate polymorphism, then discard — persistent state lives in ParkingRecord
        Vehicle* vehicle = createVehicle(plate, normalizedType);
        if (!vehicle) {
            cout << "Unable to create vehicle record.\n";
            return;
        }

        vehicle->displayInfo();
        cout << "\n";
        delete vehicle;

        // First-fit: assign the first available slot matching the vehicle type
        int allocatedSlot = -1;

        for(auto &slot : parkingSlots) {

            if(slot.second.isAvailable() &&
               slot.second.getSupportedType() == normalizedType)
            {
                allocatedSlot =
                    slot.second.getSlotId();

                break;
            }
        }

        if(allocatedSlot == -1) {
            cout << "No suitable parking slot available.\n";
            return;
        }

        time_t entryTime = time(nullptr);

        parkingSlots[allocatedSlot].occupy();

        activeVehicles[plate] =
            ParkingRecord(
                plate,
                normalizedType,
                allocatedSlot,
                entryTime
            );

        cout << "Vehicle Parked Successfully.\n";
        cout << "Allocated Slot: " << allocatedSlot << "\n";
        cout << "Entry Time: " << formatDateTime(entryTime) << "\n";
    }

    void registerVehicleExit() {

        string plate;

        cout << "\nPlate Number: ";
        readInputLine(plate);

        auto vehicle =
            activeVehicles.find(plate);

        if(vehicle == activeVehicles.end()) {

            cout << "Vehicle not found.\n";
            return;
        }

        ParkingRecord record =
            vehicle->second;

        time_t exitTime = time(nullptr);
        time_t entryTime = record.getEntryTime();
        int hours = calculateBillableHours(entryTime, exitTime);

        double fee =
            hours *
            tariffs[record.getVehicleType()];

        cout << "\n========= RECEIPT =========";
        cout << "\nPlate: " << record.getPlateNumber();
        cout << "\nVehicle Type: " << record.getVehicleType();
        cout << "\nSlot: " << record.getSlotId();
        cout << "\nEntry Time: "
             << formatDateTime(record.getEntryTime());
        cout << "\nExit Time: "
             << formatDateTime(exitTime);
        cout << "\nHours Charged: " << hours;
        cout << "\nRate: "
             << tariffs[record.getVehicleType()]
             << " RWF/hour";
        cout << "\nParking Fee: " << fee << " RWF\n";

        // Archive transaction, free the slot, and remove from active list
        history.push_back(
            ParkingTransaction(
                record.getPlateNumber(),
                record.getVehicleType(),
                record.getSlotId(),
                record.getEntryTime(),
                exitTime,
                hours,
                fee
            )
        );

        parkingSlots[
            record.getSlotId()
        ].release();

        activeVehicles.erase(plate);

        cout << "Vehicle Exited successfully.\n";
    }

    // --- Tariff management ---

    void updateTariff() {

        string type;
        double price;

        cout << "\nVehicle Type: ";
        cin >> type;

        string normalizedType;
        if(!normalizeVehicleType(type, normalizedType)) {
            cout << "Invalid Type.\n";
            return;
        }

        cout << "New Price Per Hour: ";
        cin >> price;

        if(price <= 0) {
            cout << "Invalid Price.\n";
            return;
        }

        tariffs[normalizedType] = price;

        cout << "Price Updated Successfully.\n";
        cout << normalizedType << " is now "
             << price << " RWF/hour.\n";
        
    }

    void displayCurrentTariffs() {
        cout << "\nCURRENT PARKING TARIFFS (RWF/hour)\n";
        cout << "Motorcycle: " << tariffs["Motorcycle"] << "\n";
        cout << "Car: " << tariffs["Car"] << "\n";
        cout << "Truck: " << tariffs["Truck"] << "\n";
    }

    // --- Reports ---

    void displayAvailableSlots() {

        bool found = false;

        cout << "\nAVAILABLE SLOTS\n";

        vector<int> slotIds;
        for (const auto& slot : parkingSlots)
            slotIds.push_back(slot.first);
        sort(slotIds.begin(), slotIds.end());

        for (int id : slotIds) {
            const ParkingSlot& slot = parkingSlots.at(id);
            if (slot.isAvailable()) {
                found = true;
                cout << "\nSlot ID: " << slot.getSlotId()
                     << "\nType: " << slot.getSupportedType()
                     << "\nZone: " << slot.getZone()
                     << "\nStatus: Available"
                     << "\n----------------";
            }
        }

        if(!found)
            cout << "No Available Slots.\n";
    }

    void displayParkedVehicles() {

        if(activeVehicles.empty()) {

            cout << "\nNo Vehicles Currently Parked.\n";
            return;
        }

        cout << "\nPARKED VEHICLES\n";

        for (const auto& v : activeVehicles) {
            cout << "\nPlate: " << v.second.getPlateNumber()
                 << "\nType: " << v.second.getVehicleType()
                 << "\nSlot: " << v.second.getSlotId()
                 << "\nEntry Time: "
                 << formatDateTime(v.second.getEntryTime())
                 << "\n----------------";
        }
    }

    void displayHistory() {

        if(history.empty()) {

            cout << "\nNo History Available.\n";
            return;
        }

        cout << "\nTRANSACTION HISTORY\n";

        for (const auto& t : history) {
            t.display();
            cout << "\nEntry: " << formatDateTime(t.getEntryTime());
            cout << "\nExit: " << formatDateTime(t.getExitTime());
        }
    }

    // Sums fees for transactions whose exit time falls on today's date
    void displayRevenue() {
        time_t now = time(nullptr);
        double dailyTotal = 0.0;
        int transactionCount = 0;

        for (const auto& t : history) {
            if (isSameDay(t.getExitTime(), now)) {
                dailyTotal += t.getFee();
                transactionCount++;
            }
        }

        cout << "\nDAILY REVENUE REPORT ("
             << formatDateTime(now).substr(0, 10) << ")\n";
        cout << "Transactions Today: " << transactionCount << "\n";
        cout << "Total Revenue: " << dailyTotal << " RWF\n";
    }
};
// --- Application entry point ---

int main() {

    ParkingManager manager;

    int choice;

    // One-time welcome banner shown before the menu loop
    cout << "\n   WELCOME TO SMART PARKING MANAGEMENT SYSTEM";
    cout << "\n          Kigali City Parking Project";
    cout << "\n----------------------------------------------";
    cout << "\nManage slots, vehicle entry/exit, and billing.";
    cout << "\nSelect an option from the menu below to begin.\n";

    do {

        // Menu redisplays after every operation until the user chooses Exit (11)
        cout << "\n---------------------------------------------";
        cout << "\nMENU OPTIONS";
        cout << "\n-------------";

        cout << "\n1. Create Parking Slot";
        cout << "\n2. Get All Parking Slots Information";
        cout << "\n3. Register Entering Vehicle";
        cout << "\n4. Register Vehicle Exit";
        cout << "\n5. Update Parking Prices";
        cout << "\n6. View Current Tariffs";
        cout << "\n7. Display Available Slots";
        cout << "\n8. Display Parked Vehicles";
        cout << "\n9. Display Vehicle History";
        cout << "\n10. Daily Revenue Report";
        cout << "\n11. Exit";

        cout << "\n\nChoose Option: ";

        cin >> choice;

        if(cin.fail()) {

            // Recover from non-numeric menu input without crashing
            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Invalid Input.\n";
            continue;
        }

        switch(choice) {

        case 1:
            manager.addParkingSlot();
            break;

        case 2:
            manager.displayAllSlots();
            break;

        case 3:
            manager.registerVehicleEntry();
            break;

        case 4:
            manager.registerVehicleExit();
            break;

        case 5:
            manager.updateTariff();
            break;

        case 6:
            manager.displayCurrentTariffs();
            break;

        case 7:
            manager.displayAvailableSlots();
            break;

        case 8:
            manager.displayParkedVehicles();
            break;

        case 9:
            manager.displayHistory();
            break;

        case 10:
            manager.displayRevenue();
            break;

        case 11:
            cout << "Thank You for using our smart parking system.\n";
            break;

        default:
            cout << "Invalid Option.\n";
        }

    } while(choice != 11);

    return 0;
}

