#include <iostream>
#include <string>
#include <thread>
#include <chrono>
using namespace std;

class Tank {
private:
    double level;
public:
    Tank(double l = 50)
    {
        level= l;
    }
    double getLevel()
    {
        return level;
    }
    void update(bool pumpOn, double usage) {
        if (pumpOn) level += 5;      // inflow
        level -= usage;              // water used
        if (level > 100) level = 100;	//two lines to ensure 0 to 100% levels
        if (level < 0) level = 0;
    }
};

class Sensor {
protected:
    string name;
public:
    Sensor(string n) : name(n) {}
    virtual double read() = 0;
    virtual ~Sensor() {}
};

class LevelSensor : public Sensor {
    Tank* tank;
public:
    LevelSensor(Tank* t) : Sensor("Level Sensor"), tank(t) {}
    double read() override { return tank->getLevel(); }
};

class Actuator {
protected:
    bool on;
public:
    Actuator() : on(false) {}
    virtual void turnOn()  { on = true; }
    virtual void turnOff() { on = false; }
    bool isOn() const { return on; }
    virtual string getName() const = 0;
    virtual ~Actuator() {}
};

class Pump : public Actuator {
public:
    string getName() const override { return "Pump"; }
};

class Controller {
    double lowLimit, highLimit;
public:
    Controller(double lo = 30, double hi = 80) : lowLimit(lo), highLimit(hi) {}
    void control(double level, Actuator& a) {
        if (level < lowLimit) a.turnOn();
        else if (level > highLimit) a.turnOff();
    }
};

int main() {
    Tank tank(50);
    LevelSensor sensor(&tank);
    Pump pump;
    Controller ctrl(30, 80);

    for (int t = 1; t <= 40; t++) {
        double level = sensor.read();
        ctrl.control(level, pump);
        tank.update(pump.isOn(), 2);
        cout << "Tick " << t << " | Level: " << level << "% | "
             << pump.getName() << ": " << (pump.isOn() ? "ON" : "OFF") << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
    }
    system("pause");
    return 0;
}
