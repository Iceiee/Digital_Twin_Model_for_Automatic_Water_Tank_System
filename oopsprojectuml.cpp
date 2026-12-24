#include <iostream>
#include <string>
#include <cstdlib>
#include <random>
using namespace std;

const int inflow = 6; //set water inflow to tank

class Tank{
    private:
        double level;
    public:
        Tank(double l){         //setter also constructor h
            level=l;
        }
        double getLevel(){      //getter
            return level;
        }
        void update(bool pumpOn, double usage){
            if(pumpOn){
                level+=inflow;       //inflow
            }
            level-=usage;
            if (level>100)
            {
                level=100;      //clamp lvl to 100 incase of overflow so that errors can be avoided in simulation
            }
            if (level<0)
            {
                level=0;        //clamp lvll to 0 to avoid negative(impossible) values during simulation
            }
        }
};

class Sensor{
    protected:
        string name;
    public:
        Sensor(string n){
            name = n;
        }
        virtual double read() = 0;
        virtual ~Sensor() {}
};

class LevelSensor: public Sensor{
    private:
        Tank* tank;
    public:
        LevelSensor(Tank* t) : Sensor("Level Sensor"){
            tank=t;
        }
        double read() override {
            int noise
            return tank->getLevel() + 
        }
};

class Actuator{
    protected:
        bool on;
    public:
        Actuator(){
            on = false;
        }
        virtual void turnOn(){
            //here
        }
        virtual void turnOff(){
            //here
        }
        bool isOn(){
            //here
        }
        virtual string getName() = 0;
};
    
class Pump: public Actuator{
    public:
    string getName() override {             //why Pump shows only getName(), cuz it inherits everything else from Actuator and only overrides what it must.
                //here
            }
};

class Controller{
    private:
        double lowLimit;
        double highLimit;
    public:
        Controller(double lo, double hi){
            lowLimit=lo;
            highLimit=hi;
        }
        void control(double level, Actuator& a){
            //here
        }
};
    

class Plant{
    private:
        Tank tank;
        LevelSensor sensor;
        Pump pump;
        Controller ctrl;
        double usage;
        int tick;
        double lastReading;
    public:
        Plant() : tank(55), sensor(&tank), ctrl(10, 90), usage(2), tick(0), lastReading(0) {
            //here
        }
        void step(){
            //here
        }
        void display(){
            //here
        }
};

int main(){
    random_device rd;       //to get random value from hardware
    mt19937 gen(rd());      //initialize the generator
    uniform_real_distribution<double> distr(-1.5, 1.5);

    //ummm must fix this tommorrow, random device ko kisi class me hona chye definitely
    //so yea will see agar UML me bhi change krke dalna para kuch to

    system("pause");
    return 0;
}