// ============================================================
// Purpose:    Templates (compile-time polymorphism), Factory
//             Method pattern, and Singleton pattern
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
using namespace std;

// ─────────────────────────────────────────────
//  TEMPLATE UTILITY 1: printField<T>
//  Demonstrates compile-time polymorphism —
//  works for int, float, string without overloading
// ─────────────────────────────────────────────
template <typename T>
void printField(const string& label, const T& value, const string& unit = "") {
    cout << "  " << left << setw(20) << label
         << ": " << value << " " << unit << endl;
}

// ─────────────────────────────────────────────
//  TEMPLATE UTILITY 2: Pair<T, U>
//  Generic key-value container — reusable for
//  any type combination (e.g., string+float, string+int)
// ─────────────────────────────────────────────
template <typename T, typename U>
class Pair {
public:
    T key;
    U value;
    Pair(T k, U v) : key(k), value(v) {}
    void display() const {
        cout << "  [" << key << "] = " << value << endl;
    }
};

// ─────────────────────────────────────────────
//  TEMPLATE UTILITY 3: DataStore<T>
//  Generic vector-based store — reusable for
//  charges (float), names (string), counts (int)
// ─────────────────────────────────────────────
template <typename T>
class DataStore {
private:
    string     label;
    vector<T>  data;
public:
    explicit DataStore(const string& lbl) : label(lbl) {}

    void add(const T& item) { data.push_back(item); }

    void printAll() const {
        cout << "\n--- " << label << " ---" << endl;
        for (size_t i = 0; i < data.size(); ++i)
            cout << "  [" << i+1 << "] " << data[i] << endl;
    }

    T getAt(int idx) const { return data.at(idx); }
    int size()       const { return (int)data.size(); }
};

// ─────────────────────────────────────────────
//  Abstract Base: Vehicle
// ─────────────────────────────────────────────
class Vehicle {
private:
    string regNumber;
    string driverName;
protected:
    string route;
    string fuelType;
public:
    Vehicle(const string& reg, const string& driver,
            const string& rt, const string& fuel)
        : regNumber(reg), driverName(driver), route(rt), fuelType(fuel) {}
    virtual ~Vehicle() {}

    string getRegNumber()  const { return regNumber;  }
    string getDriverName() const { return driverName; }
    string getRoute()      const { return route;      }
    string getFuelType()   const { return fuelType;   }

    virtual void displayInfo() const {
        printField("Reg Number",  regNumber);
        printField("Driver",      driverName);
        printField("Route",       route);
        printField("Fuel Type",   fuelType);
    }
    virtual float       calculateCharge() const = 0;
    virtual string      getTypeName()     const = 0;
};

// ─────────────────────────────────────────────
//  Concrete Vehicle classes (compact)
// ─────────────────────────────────────────────
class Car : public Vehicle {
    int pax; float dist, rate;
public:
    Car(const string& r, const string& d, const string& rt,
        const string& f, int p, float di, float ra)
        : Vehicle(r,d,rt,f), pax(p), dist(di), rate(ra) {}
    float  calculateCharge() const override { return pax*dist*rate; }
    string getTypeName()     const override { return "Car"; }
    void displayInfo() const override {
        cout << "\n  [CAR] Private Transport" << endl;
        Vehicle::displayInfo();
        printField("Passengers",    pax,  "pax");
        printField("Distance",      dist, "km");
        printField("Rate/km",       rate, "Rs");
        printField("Charge",        calculateCharge(), "Rs");
    }
};

class Bus : public Vehicle {
    int seats, stops; float fare;
public:
    Bus(const string& r, const string& d, const string& rt,
        const string& f, int s, int st, float fa)
        : Vehicle(r,d,rt,f), seats(s), stops(st), fare(fa) {}
    float  calculateCharge() const override { return seats*stops*fare; }
    string getTypeName()     const override { return "Bus"; }
    void displayInfo() const override {
        cout << "\n  [BUS] Public Transport" << endl;
        Vehicle::displayInfo();
        printField("Seats",         seats, "");
        printField("Stops",         stops, "");
        printField("Fare/Stop",     fare,  "Rs");
        printField("Charge",        calculateCharge(), "Rs");
    }
};

class Truck : public Vehicle {
    float weight, dist, rate;
public:
    Truck(const string& r, const string& d, const string& rt,
          const string& f, float w, float di, float ra)
        : Vehicle(r,d,rt,f), weight(w), dist(di), rate(ra) {}
    float  calculateCharge() const override { return weight*dist*rate; }
    string getTypeName()     const override { return "Truck"; }
    void displayInfo() const override {
        cout << "\n  [TRUCK] Goods Transport" << endl;
        Vehicle::displayInfo();
        printField("Cargo Weight",  weight, "tonnes");
        printField("Distance",      dist,   "km");
        printField("Rate/t/km",     rate,   "Rs");
        printField("Charge",        calculateCharge(), "Rs");
    }
};

class Bike : public Vehicle {
    float weight, flatFee, surcharge;
public:
    Bike(const string& r, const string& d, const string& rt,
         const string& f, float w, float fl, float su)
        : Vehicle(r,d,rt,f), weight(w), flatFee(fl), surcharge(su) {}
    float  calculateCharge() const override { return flatFee + weight*surcharge; }
    string getTypeName()     const override { return "Bike"; }
    void displayInfo() const override {
        cout << "\n  [BIKE] Parcel Delivery" << endl;
        Vehicle::displayInfo();
        printField("Parcel Weight", weight,    "kg");
        printField("Flat Fee",      flatFee,   "Rs");
        printField("Surcharge/kg",  surcharge, "Rs");
        printField("Charge",        calculateCharge(), "Rs");
    }
};

// ─────────────────────────────────────────────
//  DESIGN PATTERN 1: FACTORY METHOD
//  Centralises Vehicle creation logic.
//  Client code never calls 'new' directly —
//  the factory decides which subclass to create.
// ─────────────────────────────────────────────
class VehicleFactory {
public:
    // Factory Method: creates correct subclass based on type string
    static Vehicle* create(const string& type,
                           const string& reg, const string& driver,
                           const string& rt,  const string& fuel)
    {
        if (type == "Car")   return new Car  (reg,driver,rt,fuel, 4, 300.0f, 5.0f);
        if (type == "Bus")   return new Bus  (reg,driver,rt,fuel,40,  8,    7.5f);
        if (type == "Truck") return new Truck(reg,driver,rt,fuel, 5.0f, 800.0f, 2.0f);
        if (type == "Bike")  return new Bike (reg,driver,rt,fuel, 3.0f, 50.0f, 12.0f);
        cerr << "Unknown vehicle type: " << type << endl;
        return nullptr;
    }
};

// ─────────────────────────────────────────────
//  DESIGN PATTERN 2: SINGLETON
//  FleetRegistry — only ONE instance can exist.
//  Ensures a single central registry of all vehicles.
// ─────────────────────────────────────────────
class FleetRegistry {
private:
    vector<Vehicle*> vehicles;
    int totalCreated;

    // Private constructor — prevents external instantiation
    FleetRegistry() : totalCreated(0) {
        cout << "[FleetRegistry] Singleton instance created." << endl;
    }

    // Delete copy constructor and assignment to enforce singleton
    FleetRegistry(const FleetRegistry&)            = delete;
    FleetRegistry& operator=(const FleetRegistry&) = delete;

public:
    // Static method returns the single global instance
    static FleetRegistry& getInstance() {
        static FleetRegistry instance;  // created once, destroyed at program end
        return instance;
    }

    ~FleetRegistry() {
        for (Vehicle* v : vehicles) delete v;
    }

    void registerVehicle(Vehicle* v) {
        vehicles.push_back(v);
        ++totalCreated;
        cout << "  [Registry] Registered: " << v->getRegNumber()
             << " (" << v->getTypeName() << ")" << endl;
    }

    void printSummary() const {
        cout << "\n========= Fleet Registry Summary =========" << endl;
        cout << "  Total Vehicles Registered: " << totalCreated << endl;
        for (const Vehicle* v : vehicles) {
            cout << "  " << v->getRegNumber()
                 << "  [" << v->getTypeName() << "]"
                 << "  Route: " << v->getRoute()
                 << "  Charge: Rs " << v->calculateCharge() << endl;
        }
    }
};

// ─────────────────────────────────────────────
//  MAIN: Templates + Factory + Singleton demo
// ─────────────────────────────────────────────
int main() {
    cout << "===== Q3_4: Templates + Factory + Singleton Demo =====" << endl;

    // ── 1. Template utility: printField for different types ──
    cout << "\n--- Template printField (compile-time polymorphism) ---" << endl;
    printField<string>("Vehicle Type", string("Car"));
    printField<int>   ("Passengers",   4);
    printField<float> ("Charge",       1760.0f, "Rs");

    // ── 2. Template Pair ──
    cout << "\n--- Template Pair ---" << endl;
    Pair<string, float> p1("CAR-101", 1760.0f);
    Pair<string, int>   p2("BUS-202", 40);
    p1.display();
    p2.display();

    // ── 3. Template DataStore ──
    cout << "\n--- Template DataStore<float> for charges ---" << endl;
    DataStore<float> chargeLog("Charge Log (Rs)");
    chargeLog.add(1760.0f);
    chargeLog.add(2400.0f);
    chargeLog.add(17280.0f);
    chargeLog.add(110.0f);
    chargeLog.printAll();

    DataStore<string> routeLog("Route Log");
    routeLog.add("LHR->ISL");
    routeLog.add("LHR->FSD");
    routeLog.add("KHI->LHR");
    routeLog.add("DHA->Gulberg");
    routeLog.printAll();

    // ── 4. Factory Method: create vehicles without 'new' in client ──
    cout << "\n--- Factory Method Pattern ---" << endl;
    Vehicle* v1 = VehicleFactory::create("Car",   "CAR-101","Ahmed","LHR->ISL","Petrol");
    Vehicle* v2 = VehicleFactory::create("Bus",   "BUS-202","Bilal","LHR->FSD","Diesel");
    Vehicle* v3 = VehicleFactory::create("Truck", "TRK-303","Sajid","KHI->LHR","Diesel");
    Vehicle* v4 = VehicleFactory::create("Bike",  "BIK-404","Farhan","DHA->G","Petrol");

    v1->displayInfo();
    v2->displayInfo();

    // ── 5. Singleton: register vehicles in the central registry ──
    cout << "\n--- Singleton FleetRegistry ---" << endl;
    FleetRegistry& registry = FleetRegistry::getInstance();
    registry.registerVehicle(v1);
    registry.registerVehicle(v2);
    registry.registerVehicle(v3);
    registry.registerVehicle(v4);

    registry.printSummary();

    // Confirm singleton — both references point to the same object
    FleetRegistry& registry2 = FleetRegistry::getInstance();
    cout << "\n  Same singleton? "
         << (&registry == &registry2 ? "YES" : "NO") << endl;

    cout << "\n===== End of Q3_4 =====" << endl;
    return 0;
}