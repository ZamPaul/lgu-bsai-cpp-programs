// ============================================================
// Purpose:    Abstract base class Vehicle + encapsulation demo
// ============================================================

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// ─────────────────────────────────────────────
//  ABSTRACT BASE CLASS: Vehicle
//  Demonstrates:
//    - Encapsulation (private/protected members)
//    - Abstraction (pure virtual function)
//    - Constructors & Destructors
// ─────────────────────────────────────────────
class Vehicle {
private:
    // Private: only accessible within this class
    string regNumber;
    string driverName;

protected:
    // Protected: accessible in derived classes
    string route;
    string fuelType;

public:
    // ── Parameterized Constructor ──
    Vehicle(const string& reg, const string& driver,
            const string& route, const string& fuel)
        : regNumber(reg), driverName(driver),
          route(route), fuelType(fuel)
    {
        cout << "[Vehicle] Created: " << regNumber << endl;
    }

    // ── Virtual Destructor (essential for polymorphic deletion) ──
    virtual ~Vehicle() {
        cout << "[Vehicle] Destroyed: " << regNumber << endl;
    }

    // ── Getters (Encapsulation: controlled access to private data) ──
    string getRegNumber()  const { return regNumber;  }
    string getDriverName() const { return driverName; }
    string getRoute()      const { return route;      }
    string getFuelType()   const { return fuelType;   }

    // ── Setters ──
    void setDriverName(const string& name) { driverName = name; }
    void setRoute(const string& r)         { route = r;         }

    // ── Virtual: can be overridden by subclasses ──
    virtual void displayInfo() const {
        cout << "-----------------------------" << endl;
        cout << "Reg Number  : " << regNumber  << endl;
        cout << "Driver Name : " << driverName << endl;
        cout << "Route       : " << route      << endl;
        cout << "Fuel Type   : " << fuelType   << endl;
    }

    // ── PURE VIRTUAL: must be implemented by every concrete subclass ──
    // This makes Vehicle an abstract class (cannot be instantiated).
    virtual float calculateCharge() const = 0;

    // ── Virtual: serialize vehicle data to a stream ──
    virtual void serialize(ostream& out) const {
        out << "RegNumber=" << regNumber << ";"
            << "Driver="   << driverName << ";"
            << "Route="    << route      << ";"
            << "Fuel="     << fuelType   << ";";
    }
};

// ─────────────────────────────────────────────
//  CONCRETE CLASS: Car  (Private Passenger Transport)
//  charge = passengerCount * distanceKm * ratePerKm
// ─────────────────────────────────────────────
class Car : public Vehicle {
private:
    int   passengerCount;
    float distanceKm;
    float ratePerKm;

public:
    Car(const string& reg, const string& driver,
        const string& route, const string& fuel,
        int pax, float dist, float rate)
        : Vehicle(reg, driver, route, fuel),
          passengerCount(pax), distanceKm(dist), ratePerKm(rate)
    {
        cout << "[Car] Created for route: " << route << endl;
    }

    ~Car() override {
        cout << "[Car] Destroyed: " << getRegNumber() << endl;
    }

    // ── Runtime Polymorphism: overrides pure virtual ──
    float calculateCharge() const override {
        return passengerCount * distanceKm * ratePerKm;
    }

    void displayInfo() const override {
        Vehicle::displayInfo();   // reuse base implementation
        cout << "Vehicle Type: Car (Private Transport)" << endl;
        cout << "Passengers  : " << passengerCount << endl;
        cout << "Distance    : " << distanceKm    << " km" << endl;
        cout << "Rate/km     : Rs " << ratePerKm  << endl;
        cout << "Total Charge: Rs " << calculateCharge() << endl;
    }

    void serialize(ostream& out) const override {
        out << "Type=Car;";
        Vehicle::serialize(out);
        out << "Passengers=" << passengerCount << ";"
            << "Distance="   << distanceKm     << ";"
            << "RatePerKm="  << ratePerKm      << ";" << endl;
    }
};

// ─────────────────────────────────────────────
//  DEMO: Encapsulation + Abstract Class
// ─────────────────────────────────────────────
int main() {
    cout << "===== Q3_1: Encapsulation & Abstract Class Demo =====" << endl;

    // Vehicle v; // ERROR — cannot instantiate abstract class (uncomment to verify)

    // Use pointer to base class (polymorphism setup)
    Vehicle* v = new Car("CAR-001", "Ahmed Khan", "Lahore-Islamabad",
                          "Petrol", 3, 320.0f, 5.5f);

    cout << "\n--- Display via base pointer ---" << endl;
    v->displayInfo();

    cout << "\n--- Charge via base pointer: Rs "
         << v->calculateCharge() << " ---" << endl;

    // Demonstrate encapsulation: getter/setter
    cout << "\n--- Encapsulation: update driver name ---" << endl;
    v->setDriverName("Bilal Hussain");
    cout << "New Driver: " << v->getDriverName() << endl;

    // Serialize to file (object serialization)
    cout << "\n--- Serialization to car_record.txt ---" << endl;
    ofstream file("car_record.txt");
    v->serialize(file);
    file.close();
    cout << "Serialized successfully. Check car_record.txt" << endl;

    // Read back and display
    ifstream in("car_record.txt");
    string line;
    getline(in, line);
    cout << "Saved record: " << line << endl;

    delete v;   // virtual destructor ensures correct cleanup

    cout << "\n===== End of Q3_1 =====" << endl;
    return 0;
}