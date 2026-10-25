// ============================================================
// Purpose:    Full inheritance hierarchy — Car, Bus, Truck, Bike
// ============================================================

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// ─────────────────────────────────────────────
//  ABSTRACT BASE CLASS: Vehicle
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
        cout << "-----------------------------"   << endl;
        cout << "Reg Number  : " << regNumber     << endl;
        cout << "Driver      : " << driverName    << endl;
        cout << "Route       : " << route         << endl;
        cout << "Fuel Type   : " << fuelType      << endl;
    }

    virtual float calculateCharge() const = 0;

    virtual void serialize(ostream& out) const {
        out << "Reg="    << regNumber  << ";"
            << "Driver=" << driverName << ";"
            << "Route="  << route      << ";"
            << "Fuel="   << fuelType   << ";";
    }
};

// ─────────────────────────────────────────────
//  SUBCLASS 1: Car  — Private Passenger Transport
//  Charge = passengerCount * distanceKm * ratePerKm
// ─────────────────────────────────────────────
class Car : public Vehicle {
private:
    int   passengerCount;
    float distanceKm;
    float ratePerKm;

public:
    Car(const string& reg, const string& driver,
        const string& rt, const string& fuel,
        int pax, float dist, float rate)
        : Vehicle(reg, driver, rt, fuel),
          passengerCount(pax), distanceKm(dist), ratePerKm(rate) {}

    ~Car() override {}

    float calculateCharge() const override {
        return passengerCount * distanceKm * ratePerKm;
    }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Type        : Car (Private Transport)"   << endl;
        cout << "Passengers  : " << passengerCount        << endl;
        cout << "Distance    : " << distanceKm << " km"   << endl;
        cout << "Rate/km     : Rs " << ratePerKm          << endl;
        cout << "Total Charge: Rs " << calculateCharge()  << endl;
    }

    void serialize(ostream& out) const override {
        out << "Type=Car;";
        Vehicle::serialize(out);
        out << "Passengers=" << passengerCount << ";"
            << "DistanceKm=" << distanceKm     << ";"
            << "RatePerKm="  << ratePerKm      << ";" << endl;
    }
};

// ─────────────────────────────────────────────
//  SUBCLASS 2: Bus  — Public Passenger Transport
//  Charge = seatingCapacity * numberOfStops * farePerStop
// ─────────────────────────────────────────────
class Bus : public Vehicle {
private:
    int   seatingCapacity;
    int   numberOfStops;
    float farePerStop;

public:
    Bus(const string& reg, const string& driver,
        const string& rt, const string& fuel,
        int seats, int stops, float fare)
        : Vehicle(reg, driver, rt, fuel),
          seatingCapacity(seats), numberOfStops(stops), farePerStop(fare) {}

    ~Bus() override {}

    float calculateCharge() const override {
        return seatingCapacity * numberOfStops * farePerStop;
    }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Type        : Bus (Public Transport)"   << endl;
        cout << "Seats       : " << seatingCapacity      << endl;
        cout << "Stops       : " << numberOfStops        << endl;
        cout << "Fare/Stop   : Rs " << farePerStop       << endl;
        cout << "Total Charge: Rs " << calculateCharge() << endl;
    }

    void serialize(ostream& out) const override {
        out << "Type=Bus;";
        Vehicle::serialize(out);
        out << "Seats="     << seatingCapacity << ";"
            << "Stops="     << numberOfStops   << ";"
            << "FarePerStop=" << farePerStop   << ";" << endl;
    }
};

// ─────────────────────────────────────────────
//  SUBCLASS 3: Truck  — Goods Transportation
//  Charge = cargoWeightTonnes * distanceKm * ratePerTonneKm
// ─────────────────────────────────────────────
class Truck : public Vehicle {
private:
    float cargoWeightTonnes;
    float distanceKm;
    float ratePerTonneKm;

public:
    Truck(const string& reg, const string& driver,
          const string& rt, const string& fuel,
          float weight, float dist, float rate)
        : Vehicle(reg, driver, rt, fuel),
          cargoWeightTonnes(weight), distanceKm(dist), ratePerTonneKm(rate) {}

    ~Truck() override {}

    float calculateCharge() const override {
        return cargoWeightTonnes * distanceKm * ratePerTonneKm;
    }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Type        : Truck (Goods Transport)"  << endl;
        cout << "Cargo Weight: " << cargoWeightTonnes << " tonnes" << endl;
        cout << "Distance    : " << distanceKm << " km"   << endl;
        cout << "Rate/Tonne/km: Rs " << ratePerTonneKm   << endl;
        cout << "Total Charge: Rs " << calculateCharge()  << endl;
    }

    void serialize(ostream& out) const override {
        out << "Type=Truck;";
        Vehicle::serialize(out);
        out << "CargoTonnes="    << cargoWeightTonnes << ";"
            << "DistanceKm="     << distanceKm        << ";"
            << "RatePerTonneKm=" << ratePerTonneKm    << ";" << endl;
    }
};

// ─────────────────────────────────────────────
//  SUBCLASS 4: Bike  — Parcel Delivery
//  Charge = flatFee + (parcelWeightKg * weightSurchargePerKg)
// ─────────────────────────────────────────────
class Bike : public Vehicle {
private:
    float parcelWeightKg;
    float flatFee;
    float weightSurchargePerKg;

public:
    Bike(const string& reg, const string& driver,
         const string& rt, const string& fuel,
         float weight, float flat, float surcharge)
        : Vehicle(reg, driver, rt, fuel),
          parcelWeightKg(weight), flatFee(flat), weightSurchargePerKg(surcharge) {}

    ~Bike() override {}

    float calculateCharge() const override {
        return flatFee + (parcelWeightKg * weightSurchargePerKg);
    }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Type         : Bike (Parcel Delivery)"   << endl;
        cout << "Parcel Weight: " << parcelWeightKg << " kg" << endl;
        cout << "Flat Fee     : Rs " << flatFee             << endl;
        cout << "Surcharge/kg : Rs " << weightSurchargePerKg << endl;
        cout << "Total Charge : Rs " << calculateCharge()   << endl;
    }

    void serialize(ostream& out) const override {
        out << "Type=Bike;";
        Vehicle::serialize(out);
        out << "ParcelKg="       << parcelWeightKg       << ";"
            << "FlatFee="        << flatFee               << ";"
            << "SurchargePerKg=" << weightSurchargePerKg  << ";" << endl;
    }
};

// ─────────────────────────────────────────────
//  DEMO: Full inheritance hierarchy
// ─────────────────────────────────────────────
int main() {
    cout << "===== Q3_2: Inheritance Hierarchy Demo =====" << endl;

    // All four concrete types — created on heap
    Vehicle* v1 = new Car  ("CAR-001",   "Ahmed",   "LHR-ISL", "Petrol",  4,  320.0f, 5.5f);
    Vehicle* v2 = new Bus  ("BUS-002",   "Bilal",   "LHR-FSD", "Diesel", 40,  12,    8.0f);
    Vehicle* v3 = new Truck("TRUCK-003", "Sajid",   "KHI-LHR", "Diesel",  5.5f, 1200.0f, 2.0f);
    Vehicle* v4 = new Bike ("BIKE-004",  "Farhan",  "DHA-Gulb","Petrol",  3.2f, 50.0f, 15.0f);

    cout << "\n===== Fleet Information =====" << endl;
    v1->displayInfo();
    v2->displayInfo();
    v3->displayInfo();
    v4->displayInfo();

    // Serialize all to file
    cout << "\n--- Serializing all vehicles to fleet_data.txt ---" << endl;
    ofstream file("fleet_data.txt");
    v1->serialize(file);
    v2->serialize(file);
    v3->serialize(file);
    v4->serialize(file);
    file.close();
    cout << "Done. Records saved." << endl;

    // Read back
    cout << "\n--- Deserialized Records ---" << endl;
    ifstream in("fleet_data.txt");
    string line;
    while (getline(in, line)) cout << line << endl;

    delete v1; delete v2; delete v3; delete v4;

    cout << "\n===== End of Q3_2 =====" << endl;
    return 0;
}