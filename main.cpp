/* =~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~
 *  PROJECT NAME: // DIGITAL TWIN MODEL FOR AUTOMATIC WATER TANK SYSTEM
 *  ---------------------------------------------------------------------------
 *  Author : Misbah Kanwal / @Iceiee
 *  Build  : 3rd Sem Project
 *  Co : Shameer Hasan Riar and Anas Ahmed
 * =~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~=~ */



#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <random>
#include <thread>
#include <chrono>
#include <queue>
#include <vector>
#include <fstream>
#include <limits>
#include <conio.h>
using namespace std;

const int inflow = 6; //set water inflow to tank
const double highAlarmTrigger = 90;
const double lowAlarmTrigger = 10;
const int defaultTankLevel = 55;
const int defaultLowLimit = 15;
const int defaultHighLimit = 80;
const int defaultUsage = 2;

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
        void setLevel(double l){
            level = l;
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
        //random_device rd;       to get random value from hardware
        mt19937 gen;      //initialize the generator, mersenne twister pseudo-random generator
        uniform_real_distribution<double> distr;     //this initializes the random range for engine, later can use distr(gen) func to generate random numbers
    public:
        LevelSensor(Tank* t) : Sensor("Level Sensor"), tank(t), gen(random_device{}()), distr(-1.5, 1.5){
        }   //initialize everything. sensor="level sensor", tank=t, distr=range -1.5 to 1.5
        // gen=random_device{} name variable ni diya sidha value dedi (like in the rest of the initializer list)
        // {} k agy jo () hai wo aik random number pull kr leta hai, rd() se b rd object and () number pull krke return krdeta tha
        //random_device rd; makes a named device object, rd() calls it and gives back one random number (it doesn't store it in rd), random_device{}() is the same thing, but the object has no name and disappears right after giving the number. So gen(random_device{}()) means "seed gen with that number".
        double read() override {
            double noise = distr(gen);
            double result = tank->getLevel() + noise;
            if (result>100)
            {
                result=100;      //clamp to 100 incase of overflow to avoid errors in simulation
            }
            if (result<0)
            {
                result=0;        //clamp 0 to avoid negative(impossible) values during simulation
            }
            return result;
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
            on = true;
        }
        virtual void turnOff(){
            on = false;
        }
        bool isOn(){
            return on;
        }
        virtual string getName() = 0;
};
    
class Pump: public Actuator{
    public:
    string getName() override {             //why Pump shows only getName(), cuz it inherits everything else from Actuator and only overrides what it must.
                return "Pump";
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
            if(level<=lowLimit){
                a.turnOn();     return;
            }
            else if(level>=highLimit){
                a.turnOff();    return;
            }
            else{
                return;
            }
        }
        bool setLimits(double lo, double hi){
            if(lo>=0 && hi<=100 && lo<hi){
                lowLimit = lo;
                highLimit = hi;
                return true;
            }
            return false;
        }
};

class Filter{
    private:
        queue <double> readings;
        int size;
        double sum;
    public:
        Filter(int n): sum(0) {
            size = n;
        }
        void add (double value){
            readings.push(value);
            sum += readings.back();
            if(readings.size()>size){
                sum -= readings.front();
                readings.pop();
            }
        }
        double getAverage(){
            if(readings.size()==0)      return 0;
            return sum/(static_cast <double> (readings.size()));
        }
        bool isReady(){
            if(readings.size()<size)   return false;    
            return true;
        }
        void clear(){
            while (!readings.empty()){
                readings.pop();
            }
            sum = 0;
        }
    };

class Alarm{
    private:
        int tick;
        string type;
        double level;
    public:
        Alarm(int t, string ty, double l){
            tick = t;
            type = ty;
            level = l;
        }
        int getTick(){
            return tick;
        }
        string getType(){
            return type;
        }
        double getLevel(){
            return level;
        }
};

class AlarmLog{
    private:
        vector <Alarm> alarms;
    public:
        void add (Alarm a){
            alarms.push_back(a);
        }
        int getCount(){
            return alarms.size();
        }
        int countByType (string ty){
            int count = 0;
            for (int i=0; i< alarms.size(); i++){
                if (alarms[i].getType() == ty){
                    count++;
                }
            }
            return count;
        }
        void display(){
            for (int i=0; i<alarms.size(); i++){
                cout<<endl;
                cout<<"Tick: "<<alarms[i].getTick()<<endl;
                cout<<"Type: "<<alarms[i].getType()<<endl;
                cout<<"Level: "<<alarms[i].getLevel()<<endl;
            }
        }
};

class Logger{
    private:
        ofstream file;
    public:
        Logger(string filename){
            ifstream fileCheck;
            bool needsHeader = false;
            fileCheck.open(filename);
            if(!fileCheck.is_open()){
                needsHeader = true;
            }
            else if(fileCheck.peek()==EOF){
                needsHeader = true;
            }
            fileCheck.close();
            file.open(filename , ios::app);
            if(file.is_open()){
                file<<fixed<<setprecision(1);
                if(needsHeader){
                    file<<"Tick,Type,Level"<<endl;
                }
            }
            else{
                cout<<"Error opening log file";
            }
        }
        ~Logger(){
            file.close();
        }
        void logAlarm (Alarm a){
            if(file.is_open()){
                file<<a.getTick()<<",";
                file<<a.getType()<<",";
                file<<a.getLevel()<<endl;
            }
        }
};


class Plant{
    private:
        Tank tank;
        LevelSensor sensor;
        Pump pump;
        Controller ctrl;
        Filter filter;
        double usage;
        int tick;
        double lastReading;
        AlarmLog alarmLog;
        Logger logger;
        bool lowAlarmActive;
        bool highAlarmActive;
    public:
        Plant() : tank(defaultTankLevel), sensor(&tank), ctrl(defaultLowLimit, defaultHighLimit), filter(4), usage(defaultUsage), tick(0), lastReading(0), logger("log.csv"), lowAlarmActive(false), highAlarmActive(false) {
            //everything is initialized in the initializer lisyt so no need for body me kuch krwana
        }
        void step(){
            tick += 1;
            tank.update(pump.isOn(), usage);
            if(tank.getLevel() > highAlarmTrigger){
                if(!highAlarmActive){
                    Alarm a(tick, "HIGH_LEVEL", tank.getLevel());
                    alarmLog.add(a);
                    logger.logAlarm(a);
                }
                highAlarmActive = true;
            }
            else
                highAlarmActive = false;
            if(tank.getLevel() < lowAlarmTrigger){
                if(!lowAlarmActive){
                    Alarm a(tick, "LOW_LEVEL", tank.getLevel());
                    alarmLog.add(a);
                    logger.logAlarm(a);
                }
                lowAlarmActive = true;
            }
            else
                lowAlarmActive = false;
            lastReading = sensor.read();        
            filter.add(lastReading);
            if(filter.isReady())
                ctrl.control(filter.getAverage(), pump);    //sensor se li wi reading controller ko pass karengy
        }
        void display(){
            int filled = static_cast<int> (tank.getLevel()/10);    //convert reading into an int in parts of 10
            cout<<fixed<<setprecision(1);
            cout<<"\n\n\t\tCurrent tick: "<<tick<<endl;
            cout<<"\tReading from sensor: "<<lastReading<<"%"; 
            cout<<"\tTrue reading from tank: "<<tank.getLevel()<<"%"<<endl;
            if(filter.isReady()){
                cout<<"\n\tFiltered reading: (As passed to the controller) "<<filter.getAverage()<<"%"<<endl;
                cout<<"Controller: ACTIVE\n";
            }
            else{
                cout<<"\t\t\tPlease standby while the plant is warming up...\n";
                cout<<"\t\t\tInitial reading data is being observed..."<<endl;
                cout<<"Controller: STANDBY\n";
            }
            cout<<"Pump name: "<<pump.getName()<<endl;
            cout<<"Pump status: "<< (pump.isOn()? "ON" : "OFF") <<endl; //0 1 k hisab se off on print
            cout<<"\t\t\t\t\t\t    WATER STORAGE TANK"<<endl;
            cout<<"\t\t\t\t\t\t\t_________"<<endl;
            cout<<"\t\t\t\t\t\t  ______|_______|______"<<endl;
            for(int i=0; i<10;i++){
                if(i==0){
                    if(filled>=9)
                        cout<<"\t\t\t\t\t       .-'~^~^~^~^~^~^~^~^~^~^~'-.----- MAX"<<endl;
                    else
                        cout<<"\t\t\t\t\t       .-'                     '-.----- MAX"<<endl;
                }
                if(i==1){
                    if(filled<8)
                        cout<<"\t\t\t\t\t    ..'                           '.."<<endl;
                    else if(filled==8)
                        cout<<"\t\t\t\t\t    ..'~^~^~^~^~^~^~^~^~^~^~^~^~^~'.."<<endl;
                    else
                        cout<<"\t\t\t\t\t    ..'~-~-~-~-~-~-~-~-~-~-~-~-~-~'.."<<endl;
                }
                if(i==2){
                    if(filled<7)
                        cout<<"\t\t\t\t\t   //                               \\\\"<<endl;
                    else if(filled==7)
                        cout<<"\t\t\t\t\t   //~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^~\\\\"<<endl;
                    else    
                        cout<<"\t\t\t\t\t   //~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-~\\\\"<<endl;
                }
                if(i==3){
                    if(filled<6)
                        cout<<"\t\t\t\t\t   ||                                ||"<<endl;
                        else if(filled==6)
                        cout<<"\t\t\t\t\t   ||~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^||"<<endl;
                        else    
                        cout<<"\t\t\t\t\t   ||~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-||"<<endl;
                }
                if(i==4){
                    if(filled<5)
                        cout<<"\t\t\t\t\t   ||                                ||"<<endl;
                        else if(filled==5)
                        cout<<"\t\t\t\t\t   ||~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^||"<<endl;
                        else    
                        cout<<"\t\t\t\t\t   ||~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-||"<<endl;
                }
                if(i==5){
                    if(filled<4)
                        cout<<"\t\t\t\t\t   ||                                ||"<<endl;
                        else if(filled==4)
                        cout<<"\t\t\t\t\t   ||~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^||"<<endl;
                        else    
                        cout<<"\t\t\t\t\t   ||~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-||"<<endl;
                }
                if(i==6){
                    if(filled<3)
                        cout<<"\t\t\t\t\t   ||                                ||"<<endl;
                        else if(filled==3)
                        cout<<"\t\t\t\t\t   ||~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^||"<<endl;
                        else    
                        cout<<"\t\t\t\t\t   ||~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-||"<<endl;
                }
                if(i==7){
                    if(filled<2)
                        cout<<"\t\t\t\t\t   ||                                ||"<<endl;
                        else if(filled==2)
                        cout<<"\t\t\t\t\t   ||~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^||"<<endl;
                        else    
                        cout<<"\t\t\t\t\t   ||~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-||"<<endl;
                }
                if(i==8){
                    if(filled<1)
                        cout<<"\t\t   ,gPPRg,          __     \\\\                               //"<<endl;
                    else if(filled==1)
                        cout<<"\t\t   ,gPPRg,          __     \\\\~^~^~^~^~^~^~^~^~^~^~^~^~^~^~^~//"<<endl;
                    else    
                        cout<<"\t\t   ,gPPRg,          __     \\\\~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-~//"<<endl;
                }
                if(i==9){
                    if(tank.getLevel()==0)      //truly empty tank
                        cout<<"\t\t  dP'   `Yb~~~~~~~~[//]~~~~~''.                           .''---- MIN";
                    else if(filled==0)          //filled==0 only when level of tank is between 0 and 10
                        cout<<"\t\t  dP'   `Yb~~~~~~~~[//]~~~~~''.~^~^~^~^~^~^~^~^~^~^~^~^~^~.''---- MIN";
                    else
                        cout<<"\t\t  dP'   `Yb~~~~~~~~[//]~~~~~''.~-~-~-~-~-~-~-~-~-~-~-~-~-~.''---- MIN";
                    if(pump.isOn()){                //condition to show pump animation
                        for(int j=0; j<49; j++)     //49 counts back to pump and opens it
                            cout<<"\b";         //backspace to pump jidr h
                        cout<<"  ";
                        for(int k=0; k<17; k++)     //17 counts back from 49+2 (spaces) to spaces inside pump and fills it
                            cout<<"\b";
                        cout<<"~@~";
            }
                    cout<<endl;
                }
            }
            cout<<"\t\t  Yb     dP~~~~~~~~[__]~~~~~~~'-._______________________.-'";
            if(pump.isOn()){                //condition to show pump animation
                for(int i=0; i<55; i++)     //55 counts back to empty insidde pump and fills it
                    cout<<"\b";         //backspace to pump jidr h
                cout<<"b~@~d";
            }
            cout<<endl;
            cout<<"\t\t  /\"8ggg8\"\\"<<endl<<"\t\t    PUMP\t  VALVE"<<endl;
        }
        bool setUsage(double u){
            if(u>=0 && u<=100){
                usage = u;
                return true;
            }
            return false;
        }
        bool setLimits(double lo, double hi){
            return ctrl.setLimits(lo, hi);
        }
        void showAlarms(){
            if(alarmLog.getCount() == 0){
                cout<<"Log is empty! :)"<<endl;
                return;
            }
            cout<<"\n\t\tAlarm Log:"<<endl;
            alarmLog.display();
            cout<<"Total Alarms: "<<alarmLog.getCount()<<endl;
            cout<<"Low Level Alarms: "<<alarmLog.countByType("LOW_LEVEL")<<endl;
            cout<<"High Level Alrams: "<<alarmLog.countByType("HIGH_LEVEL")<<endl;
            cout<<endl;
        }
        void reset(){
            tank.setLevel(defaultTankLevel);
            ctrl.setLimits(defaultLowLimit, defaultHighLimit);
            filter.clear();
            usage = defaultUsage;
            tick = 0;
            lastReading = 0;
            lowAlarmActive = false;
            highAlarmActive = false;
            pump.turnOff();
        }
};

class Menu{
    private:
        Plant plant;
        void showMenu(){
            cout<<"\n\n\n\n\t.----------------------------------------------------------------------------------------------------------."<<endl;
            cout<<"\t|\t\t\tWelcome to Digital Twin Model for Automatic Water Tank System!                     |"<<endl;
            cout<<"\t+----------------------------------------------------------------------------------------------------------+"<<endl;
            cout<<"\t|                                                                                                          |"<<endl;
            cout<<"\t|\t\t\t\tMenu:                                                                      |"<<endl;
            cout<<"\t|                                                                                                          |"<<endl;
            cout<<"\t|\t\t\t\t1. Run simulation                                                          |"<<endl;
            cout<<"\t|\t\t\t\t2. Change limits                                                           |"<<endl;
            cout<<"\t|\t\t\t\t3. Change water usage                                                      |"<<endl;
            cout<<"\t|\t\t\t\t4. View alarm log and totals                                               |"<<endl;
            cout<<"\t|\t\t\t\t5. Reset plant                                                             |"<<endl;
            cout<<"\t|\t\t\t\t6. Exit                                                                    |"<<endl;
            cout<<"\t|                                                                                                          |"<<endl;
            cout<<"\t'----------------------------------------------------------------------------------------------------------'\n"<<endl;
        }
        void runSimulation(){
            int ticks = readInt("\n\tEnter the number of simulation ticks: ");
            if(ticks<=0){
                cout<<"Please enter valid amount of ticks!"<<endl;
                waitForKey();
                return;
            }
            for(int i=0; i<ticks; i++){
                plant.step();
                system("cls");      //clear screen for each frame
                plant.display();
                this_thread::sleep_for(chrono::milliseconds(700));
            }
            waitForKey();
        }
        void changeLimits(){
            double l, h;
            l=readDouble("\n\tEnter new low tank limit: ");
            h=readDouble("\n\tEnter new high tank limit: ");
            if(plant.setLimits(l, h)){
                cout<<"\nNew limits successfully set!"<<endl;
                cout<<"New low limit: "<<l<<"%"<<endl;
                cout<<"New high limit: "<<h<<"%"<<endl;
            }
            else{
                cout<<"Invalid! Enter a valid limit!"<<endl;
            }
            waitForKey();
        }
        void changeUsage(){
            double newUsage;
            newUsage=readDouble("\n\tEnter new water usage: ");
            if(plant.setUsage(newUsage)){
                cout<<"\nNew usage successfully set!"<<endl;
                cout<<"New Usage: "<<newUsage<<"%"<<endl;
            }
            else{
                cout<<"Invalid! Enter a valid usage!"<<endl;
            }
            waitForKey();
        }
        int readInt(string prompt){
            int value;
            while(true){
                cout<<prompt;
                cin>>value;
                if(cin.fail()){
                    cin.clear();
                    //Discard everything in the buffer up to the newline
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    cout<<"Invalid input. Please try again!"<<endl;
                }
                else{
                    // Clear any extra trailing characters (like "42abc")
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return value;
                }
            }
        }
        double readDouble(string prompt){
            double value;
            while(true){
                cout<<prompt;
                cin>>value;
                if(cin.fail()){
                    cin.clear();
                    //Discard everything in the buffer up to the newline
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    cout<<"Invalid input. Please try again!"<<endl;
                }
                else{
                    // Clear any extra trailing characters (like "42abc")
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return value;
                }
            }
        }
        void waitForKey(){
            cout<<"\n\tPress ANY KEY to continue...";
            _getch();
        }
    public:
        Menu(){
        }
        void run(){
            int choice;
            while(true){
                system("cls");
                showMenu();
                choice = readInt("\tChoose your option: ");
                switch(choice){
                case 1:
                    runSimulation();
                    break;
                case 2:
                    changeLimits();
                    break;
                case 3:
                    changeUsage();
                    break;
                case 4:
                    plant.showAlarms();
                    waitForKey();
                    break;
                case 5:
                    plant.reset();
                    cout<<"\n\tPlant reset successfully!"<<endl;
                    waitForKey();
                    break;
                case 6:
                    cout<<"\n\tExiting now! Thank you for using my digital twin :)\n\n"<<endl;
                    waitForKey();
                    return;
                default:
                    cout<<"\n\tInvalid option! Please select from given options."<<endl;
                    waitForKey();
                }
            }
        }
};

int main(){
    Menu menu;
    menu.run();
    return 0;
}