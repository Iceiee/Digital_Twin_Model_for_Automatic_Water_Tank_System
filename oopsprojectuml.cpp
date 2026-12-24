#include <iostream>
using namespace std;

class Tank{
    private:
        double level;
    public:
        Tank(double l){
            level=l;
        }
        double getLevel(){
            cout<<endl<<"Enter level: ";
            cin>>level;
        }
        void update(bool pumpOn, double usage){
            //here
        }
};

class Sensor{
    protected:
        string name;
    public:
        virtual double read() = 0;
        virtual ~Sensor() {}
};

class LevelSensor: public Sensor{
    private:
        Tank* tank;
    public:
        LevelSensor(Tank* t){
            tank=t;
        }
        double read() override {
            //here
        }
};

class Actuator{
    protected:
        bool on;
    public:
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
        Plant(){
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

    system("pause");
    return 0;
}