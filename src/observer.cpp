#include <iostream>
#include <vector>


#include <memory>
#include <algorithm>

using namespace std;

// Observer Interface
class IVehicleObserver
{
public:
    virtual void onSpeedChanged(int speed) = 0;

     virtual ~IVehicleObserver() = default;
};

// Publisher / Subject
class VehicleStateManager
{
private:
    vector<shared_ptr<IVehicleObserver>> observers;
    int vehicleSpeed{0};

public:

     // Subscribe observer
     void subscribe(shared_ptr<IVehicleObserver> observer)
     {
         if (!observer)
             return;

          observers.push_back(observer);
     }

     // Unsubscribe observer
     void unsubscribe(shared_ptr<IVehicleObserver> observer)
     {
         observers.erase(
             remove(observers.begin(), observers.end(), observer),
             observers.end()
         );
     }

     // Notify all observers
     void notify()
     {
         for (const auto& observer : observers)


         {
             observer->onSpeedChanged(vehicleSpeed);
         }
     }

     // Update vehicle speed
     void setVehicleSpeed(int speed)
     {
         if (speed < 0)
             return;

         if (vehicleSpeed != speed)
         {
             vehicleSpeed = speed;

             cout << "\nVehicle speed changed to: "
                  << vehicleSpeed << " km/h\n";

             notify();
         }
     }
};

// Concrete Observer - ACC
class ACCController : public IVehicleObserver
{
public:

     void onSpeedChanged(int speed) override
     {
         cout << "ACC received vehicle speed: "
              << speed << " km/h\n";

         if (speed > 100)
         {
             cout << "ACC: Reducing acceleration\n";
         }
         else if (speed < 60)
         {
             cout << "ACC: Increasing acceleration\n";
         }
         else
         {
             cout << "ACC: Maintaining vehicle speed\n";
         }


     }
};

int main()
{
    // Create Publisher
    VehicleStateManager vehicleManager;

     // Create ACC subscriber
     auto acc = make_shared<ACCController>();

     // Register ACC
     vehicleManager.subscribe(acc);

     // Vehicle speed updates
     vehicleManager.setVehicleSpeed(40);

     vehicleManager.setVehicleSpeed(80);

     vehicleManager.setVehicleSpeed(120);

     // Unregister ACC
     vehicleManager.unsubscribe(acc);

     vehicleManager.setVehicleSpeed(50);

     return 0;
}
