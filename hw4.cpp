#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Vehicle;

class TrafficElement {
public:
    virtual bool allows(const Vehicle&) const = 0;
    virtual void Rule() const {
        cout << "Generic traffic rule\n";
    }
    virtual ~TrafficElement() {}
};

class Vehicle {
protected:
    int id;
    string plate;
    int speed;
    static int vehicleCount;

public:
    Vehicle(const string& p, int s) : plate(p), speed(s) {
        id = ++vehicleCount;
    }

    virtual bool canMove(const TrafficElement& rule) const = 0;

    virtual bool canPassRed() const {
        return false;
    }

    virtual void move() {
        cout << "Vehicle " << id << " dar hale harekat ba sorat " << speed << endl;
    }

    virtual void Status() const {
        cout << "ID: " << id << " | Pelak: " << plate
             << " | Sorat: " << speed << endl;
    }

    int getSpeed() const {
        return speed;
    }

    Vehicle& operator+(int changeValue) {
        speed += changeValue;
        if (speed < 0) speed = 0;
        return *this;
    }

    bool operator<(const Vehicle& other) const {
        return speed < other.speed;
    }

    virtual ~Vehicle() {}
};

int Vehicle::vehicleCount = 0;

class Car : public Vehicle {
public:
    Car(const string& p, int s) : Vehicle(p, s) {}
    bool canMove(const TrafficElement& rule) const override {
        return rule.allows(*this);
    }
};

class Bus : public Vehicle {
public:
    Bus(const string& p, int s) : Vehicle(p, s) {}
    bool canMove(const TrafficElement& rule) const override {
        return rule.allows(*this);
    }
};

class EmergencyVehicle : public Vehicle {
public:
    EmergencyVehicle(const string& p, int s) : Vehicle(p, s) {}
    bool canPassRed() const override {
        return true;
    }
    bool canMove(const TrafficElement& rule) const override {
        return rule.allows(*this);
    }
};

enum class LightState { Red, Yellow, Green };

class TrafficLight : public TrafficElement {
    LightState st;
public:
    TrafficLight(LightState s) : st(s) {}
    bool allows(const Vehicle& v) const override {
        if (st == LightState::Green) return true;
        return v.canPassRed();
    }
    bool operator==(LightState s) const {
        return st == s;
    }
    void Rule() const override {
        cout << "Traffic Light rule\n";
    }
};

class StopSign : public TrafficElement {
public:
    bool allows(const Vehicle&) const override {
        return true;
    }
};

class SpeedLimitZone : public TrafficElement {
    int limit;
public:
    SpeedLimitZone(int l) : limit(l) {}
    bool allows(const Vehicle& v) const override {
        return v.getSpeed() <= limit;
    }
};

class Intersection {
    vector<Vehicle*> vehicleList;
    vector<TrafficElement*> ruleList;
public:
    void addVehicle(Vehicle* v) { vehicleList.push_back(v); }
    void addRule(TrafficElement* r) { ruleList.push_back(r); }

    void evaluate() {
        for (auto v : vehicleList) {
            bool canGo = true;
            for (auto r : ruleList) {
                if (!v->canMove(*r)) {
                    canGo = false;
                    break;
                }
            }
            if (canGo) v->move();
            else cout << "Vehicle bayad tavaqof konad\n";
        }
    }

    void printStatus() const {
        cout << "--- Intersection Status ---\n";
        for (auto v : vehicleList)
            v->Status();
    }
};

int main() {
    Intersection I;

    Car car("AB-123", 50);
    Bus bus("CD-456", 40);
    EmergencyVehicle ambulance("EF-789", 80);

    TrafficLight light(LightState::Red);
    SpeedLimitZone speedZone(60);

    I.addVehicle(&car);
    I.addVehicle(&bus);
    I.addVehicle(&ambulance);

    I.addRule(&light);
    I.addRule(&speedZone);

    I.printStatus();
    I.evaluate();

    return 0;
}