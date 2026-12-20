#include <iostream>
#include <memory>
using namespace std;

// Subject Interface
class IVehicleSpeed
{
public:
    virtual double getSpeed() = 0;


     virtual ~IVehicleSpeed() = default;
};

// Real Subject
// Represents remote Vehicle Speed Service
class VehicleSpeedService : public IVehicleSpeed
{
public:
    double getSpeed() override
    {
        cout << "Fetching speed from remote service..."
             << endl;

         return 100.0;
     }
};

// Proxy
class VehicleSpeedProxy : public IVehicleSpeed
{
private:
    unique_ptr<VehicleSpeedService> service;

public:
    VehicleSpeedProxy()
        : service(make_unique<VehicleSpeedService>())
    {
    }

     double getSpeed() override
     {
         cout << "Proxy: Checking service availability..."
              << endl;

         // Control access to real service
         if (!service)
         {
             cout << "Service unavailable!" << endl;
             return -1.0;
         }

         // Forward request to real service
         return service->getSpeed();
     }
};



// Client: ACC
class ACC
{
public:
    void controlVehicle(IVehicleSpeed& vehicle)
    {
        double speed = vehicle.getSpeed();

         if (speed < 0)
         {
             cout << "ACC: Speed unavailable" << endl;
             return;
         }

         cout << "ACC: Current speed = "
              << speed << " km/h" << endl;

         if (speed > 80)
         {
             cout << "ACC: Reduce speed" << endl;
         }
         else
         {
             cout << "ACC: Maintain speed" << endl;
         }
     }
};

// Main
int main()
{
    VehicleSpeedProxy proxy;

     ACC acc;

     acc.controlVehicle(proxy);

     return 0;
}
