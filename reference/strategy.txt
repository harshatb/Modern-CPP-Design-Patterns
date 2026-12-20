#include <iostream>
#include <memory>
using namespace std;

// Strategy Interface
class DriveMode
{
public:
    virtual void execute() = 0;
    virtual ~DriveMode() = default;
};

// Concrete Strategy 1
class ManualMode : public DriveMode
{
public:
    void execute() override
    {
        cout << "Vehicle running in MANUAL mode" << endl;
    }
};

// Concrete Strategy 1
class ICAMode : public DriveMode
{
public:
    void execute() override
    {
        cout << "Vehicle running in Intelligent Cruise Assist mode" << endl;
    }
};

// Context Class
class Vehicle
{
private:
    unique_ptr<DriveMode> mode;

public:
    void setDriveMode(unique_ptr<DriveMode> newMode)
    {


         mode = move(newMode);
     }

     void drive()
     {
         if (mode)
             mode->execute();
         else
             cout << "No driving mode selected." << endl;
     }
};

int main()
{
    Vehicle vehicle;

     vehicle.setDriveMode(make_unique<ManualMode>());
     vehicle.drive();

     vehicle.setDriveMode(make_unique<ICAMode>());
     vehicle.drive();

     return 0;
}
