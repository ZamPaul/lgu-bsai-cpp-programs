// ============================================================
// Purpose:    Fleet class — runtime polymorphism, pointer arrays,
//             aggregation, and object serialization to file
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

// ─────────────────────────────────────────────
//  Abstract Base: Vehicle
// ─────────────────────────────────────────────
class Vehicle
{
private:
    string regNumber;
    string driverName;

protected:
    string route;
    string fuelType;

public:
    Vehicle(const string &reg, const string &driver,
            const string &rt, const string &fuel)
        : regNumber(reg), driverName(driver), route(rt), fuelType(fuel) {}
    virtual ~Vehicle() {}

    string getRegNumber() const { return regNumber; }
    string getDriverName() const { return driverName; }
    string getRoute() const { return route; }

    virtual void displayInfo() const
    {
        cout << "  Reg     : " << regNumber << endl;
        cout << "  Driver  : " << driverName << endl;
        cout << "  Route   : " << route << endl;
        cout << "  Fuel    : " << fuelType << endl;
    }
    virtual float calculateCharge() const = 0;
    virtual void serialize(ostream &out) const
    {
        out << "Reg=" << regNumber << ";Driver=" << driverName
            << ";Route=" << route << ";Fuel=" << fuelType << ";";
    }
    virtual string getTypeName() const = 0;
};

// ─────────────────────────────────────────────
//  Car
// ─────────────────────────────────────────────
class Car : public Vehicle
{
    int passengerCount;
    float distanceKm, ratePerKm;

public:
    Car(const string &reg, const string &driver, const string &rt,
        const string &fuel, int pax, float dist, float rate)
        : Vehicle(reg, driver, rt, fuel), passengerCount(pax),
          distanceKm(dist), ratePerKm(rate) {}
    ~Car() override {}

    float calculateCharge() const override
    {
        return passengerCount * distanceKm * ratePerKm;
    }
    string getTypeName() const override { return "Car"; }

    void displayInfo() const override
    {
        cout << "\n  [CAR] Private Transport" << endl;
        Vehicle::displayInfo();
        cout << "  Pax=" << passengerCount
             << "  Dist=" << distanceKm << "km"
             << "  Rate=Rs" << ratePerKm << "/km" << endl;
        cout << "  >> Charge: Rs " << calculateCharge() << endl;
    }
    void serialize(ostream &out) const override
    {
        out << "Type=Car;";
        Vehicle::serialize(out);
        out << "Pax=" << passengerCount << ";Dist=" << distanceKm
            << ";Rate=" << ratePerKm << ";" << endl;
    }
};

// ─────────────────────────────────────────────
//  Bus
// ─────────────────────────────────────────────
class Bus : public Vehicle
{
    int seatingCapacity, numberOfStops;
    float farePerStop;

public:
    Bus(const string &reg, const string &driver, const string &rt,
        const string &fuel, int seats, int stops, float fare)
        : Vehicle(reg, driver, rt, fuel), seatingCapacity(seats),
          numberOfStops(stops), farePerStop(fare) {}
    ~Bus() override {}

    float calculateCharge() const override
    {
        return seatingCapacity * numberOfStops * farePerStop;
    }
    string getTypeName() const override { return "Bus"; }

    void displayInfo() const override
    {
        cout << "\n  [BUS] Public Transport" << endl;
        Vehicle::displayInfo();
        cout << "  Seats=" << seatingCapacity
             << "  Stops=" << numberOfStops
             << "  Fare=Rs" << farePerStop << "/stop" << endl;
        cout << "  >> Charge: Rs " << calculateCharge() << endl;
    }
    void serialize(ostream &out) const override
    {
        out << "Type=Bus;";
        Vehicle::serialize(out);
        out << "Seats=" << seatingCapacity << ";Stops=" << numberOfStops
            << ";FarePerStop=" << farePerStop << ";" << endl;
    }
};

// ─────────────────────────────────────────────
//  Truck
// ─────────────────────────────────────────────
class Truck : public Vehicle
{
    float cargoWeightTonnes, distanceKm, ratePerTonneKm;

public:
    Truck(const string &reg, const string &driver, const string &rt,
          const string &fuel, float weight, float dist, float rate)
        : Vehicle(reg, driver, rt, fuel), cargoWeightTonnes(weight),
          distanceKm(dist), ratePerTonneKm(rate) {}
    ~Truck() override {}

    float calculateCharge() const override
    {
        return cargoWeightTonnes * distanceKm * ratePerTonneKm;
    }
    string getTypeName() const override { return "Truck"; }

    void displayInfo() const override
    {
        cout << "\n  [TRUCK] Goods Transport" << endl;
        Vehicle::displayInfo();
        cout << "  Weight=" << cargoWeightTonnes << "t"
             << "  Dist=" << distanceKm << "km"
             << "  Rate=Rs" << ratePerTonneKm << "/tonne/km" << endl;
        cout << "  >> Charge: Rs " << calculateCharge() << endl;
    }
    void serialize(ostream &out) const override
    {
        out << "Type=Truck;";
        Vehicle::serialize(out);
        out << "WeightTonnes=" << cargoWeightTonnes << ";Dist=" << distanceKm
            << ";RatePerTonneKm=" << ratePerTonneKm << ";" << endl;
    }
};

// ─────────────────────────────────────────────
//  Bike
// ─────────────────────────────────────────────
class Bike : public Vehicle
{
    float parcelWeightKg, flatFee, weightSurchargePerKg;

public:
    Bike(const string &reg, const string &driver, const string &rt,
         const string &fuel, float weight, float flat, float surcharge)
        : Vehicle(reg, driver, rt, fuel), parcelWeightKg(weight),
          flatFee(flat), weightSurchargePerKg(surcharge) {}
    ~Bike() override {}

    float calculateCharge() const override
    {
        return flatFee + (parcelWeightKg * weightSurchargePerKg);
    }
    string getTypeName() const override { return "Bike"; }

    void displayInfo() const override
    {
        cout << "\n  [BIKE] Parcel Delivery" << endl;
        Vehicle::displayInfo();
        cout << "  Weight=" << parcelWeightKg << "kg"
             << "  FlatFee=Rs" << flatFee
             << "  Surcharge=Rs" << weightSurchargePerKg << "/kg" << endl;
        cout << "  >> Charge: Rs " << calculateCharge() << endl;
    }
    void serialize(ostream &out) const override
    {
        out << "Type=Bike;";
        Vehicle::serialize(out);
        out << "ParcelKg=" << parcelWeightKg << ";FlatFee=" << flatFee
            << ";SurchargePerKg=" << weightSurchargePerKg << ";" << endl;
    }
};

// ─────────────────────────────────────────────
//  FLEET MANAGER CLASS
//  Demonstrates:
//    - Aggregation  (has-a Vehicle* via vector)
//    - Runtime polymorphism via Vehicle* pointer array
//    - Object serialization (whole fleet to file)
//    - Destructor cleaning up dynamically allocated objects
// ─────────────────────────────────────────────
class Fleet
{
private:
    string fleetName;
    vector<Vehicle *> vehicles; // aggregation: vector of base pointers

public:
    // ── Constructor ──
    explicit Fleet(const string &name) : fleetName(name)
    {
        cout << "[Fleet] '" << fleetName << "' created." << endl;
    }

    // ── Destructor: clean up heap-allocated vehicle objects ──
    ~Fleet()
    {
        cout << "\n[Fleet] Destroying fleet '" << fleetName << "'..." << endl;
        for (Vehicle *v : vehicles)
            delete v;
        vehicles.clear();
        cout << "[Fleet] All vehicles freed." << endl;
    }

    // ── Add a vehicle (takes ownership of pointer) ──
    void addVehicle(Vehicle *v)
    {
        vehicles.push_back(v);
        cout << "  Added: " << v->getRegNumber()
             << " (" << v->getTypeName() << ")" << endl;
    }

    // ── Display all vehicles via base pointer (runtime polymorphism) ──
    void displayAll() const
    {
        cout << "\n========================================" << endl;
        cout << "  Fleet: " << fleetName << "  (" << vehicles.size() << " vehicles)" << endl;
        cout << "========================================" << endl;
        for (const Vehicle *v : vehicles)
        {
            v->displayInfo(); // dispatches to correct override at runtime
        }
    }

    // ── Calculate and print charges for all vehicles ──
    void calculateAllCharges() const
    {
        cout << "\n--- Charge Summary for Fleet: " << fleetName << " ---" << endl;
        float total = 0;
        for (const Vehicle *v : vehicles)
        {
            float charge = v->calculateCharge();
            cout << "  " << v->getRegNumber()
                 << " [" << v->getTypeName() << "]"
                 << "  ->  Rs " << charge << endl;
            total += charge;
        }
        cout << "  TOTAL REVENUE: Rs " << total << endl;
    }

    // ── Serialize entire fleet to a text file ──
    void serializeToFile(const string &filename) const
    {
        ofstream file(filename);
        if (!file.is_open())
        {
            cerr << "Error: could not open " << filename << endl;
            return;
        }
        file << "Fleet=" << fleetName << ";Count=" << vehicles.size() << ";" << endl;
        for (const Vehicle *v : vehicles)
        {
            v->serialize(file);
        }
        file.close();
        cout << "\n[Serialized] Fleet saved to " << filename << endl;
    }

    // ── Deserialize: read back and display ──
    void printSerializedFile(const string &filename) const
    {
        ifstream in(filename);
        cout << "\n[Deserialized from " << filename << "]" << endl;
        string line;
        while (getline(in, line))
            cout << "  " << line << endl;
    }
};

// ─────────────────────────────────────────────
//  MAIN: Fleet manager full demo
// ─────────────────────────────────────────────
int main()
{
    cout << "===== Q3_3: Fleet Manager + Polymorphism Demo =====" << endl
         << endl;

    Fleet fleet("LGU Smart Transport Co.");

    // Add vehicles — Fleet owns these pointers
    cout << "\n--- Adding vehicles ---" << endl;
    fleet.addVehicle(new Car("CAR-101", "Ahmed Raza", "LHR->ISL", "Petrol", 4, 320.0f, 5.5f));
    fleet.addVehicle(new Bus("BUS-202", "Bilal Aslam", "LHR->FSD", "Diesel", 40, 10, 8.0f));
    fleet.addVehicle(new Truck("TRK-303", "Sajid Mehmood", "KHI->LHR", "Diesel", 6.0f, 1200.0f, 1.8f));
    fleet.addVehicle(new Bike("BIK-404", "Farhan Ali", "DHA->Gulb", "Petrol", 2.5f, 60.0f, 20.0f));

    // Display all — each call dispatches to correct subclass displayInfo()
    fleet.displayAll();

    // Charge summary — calculateCharge() dispatched polymorphically
    fleet.calculateAllCharges();

    // Serialize entire fleet to file
    fleet.serializeToFile("fleet_snapshot.txt");

    // Read back serialized data
    fleet.printSerializedFile("fleet_snapshot.txt");

    // Fleet destructor automatically called here — deletes all Vehicle*
    cout << "\n[Main] Leaving scope — Fleet destructor will fire:" << endl;

    cout << "\n===== End of Q3_3 =====" << endl;
    return 0;
}