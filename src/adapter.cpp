#include <iostream>
using namespace std;

// Target Interface
// ADAS application expects speed in km/h
class IADASVehicle
{
public:
    virtual double getSpeedKmph() = 0;
    virtual ~IADASVehicle() = default;
};

// Existing CAN interface
// Provides vehicle speed in m/s
class CANVehicle
{
public:
    double getSpeedMps()
    {
        return 27.78; // 100 km/h
    }
};

// Adapter
// Converts m/s into km/h
class VehicleSpeedAdapter : public IADASVehicle
{
private:
    CANVehicle& canVehicle;



public:
    VehicleSpeedAdapter(CANVehicle& vehicle)
        : canVehicle(vehicle)
    {
    }

     double getSpeedKmph() override
     {
         return canVehicle.getSpeedMps() * 3.6;
     }
};

// ADAS Application (Client)
class ACC
{
public:
    void controlVehicle(IADASVehicle& vehicle)
    {
        double speed = vehicle.getSpeedKmph();

         cout << "Vehicle Speed: "
              << speed << " km/h" << endl;

         if (speed > 100)
         {
             cout << "ACC: Reduce vehicle speed" << endl;
         }
         else
         {
             cout << "ACC: Maintain vehicle speed" << endl;
         }
     }
};

int main()
{
    CANVehicle canVehicle;

     VehicleSpeedAdapter adapter(canVehicle);

     ACC acc;

     acc.controlVehicle(adapter);


     return 0;
}
