#include "../standard.hpp"

using namespace std;

class VehicleStateManager
{
private:
    mutable shared_mutex mtx;

    float vehicleSpeed = 0.0F;

public:

    // Single Writer
    void updateSpeed(float speed)
    {
        unique_lock<shared_mutex> lock(mtx);

          vehicleSpeed = speed;

          cout << "Writer: Updated speed = " << vehicleSpeed << endl;
    }

    // Multiple Readers
    float getSpeed() const


     {
           shared_lock<shared_mutex> lock(mtx);

           return vehicleSpeed;
     }
};

// ACC Reader
void ACC(VehicleStateManager& manager)
{
    cout << "ACC Speed: " << manager.getSpeed() << endl;
}

// AEB Reader
void AEB(VehicleStateManager& manager)
{
    cout << "AEB Speed: " << manager.getSpeed() << endl;
}

// Lane Keeping Assist Reader
void LKA(VehicleStateManager& manager)
{
    cout << "LKA Speed: " << manager.getSpeed() << endl;
}

int main()
{
    VehicleStateManager manager;

     // Single Writer Thread
     thread writer([&manager]()
     {
         for (int i = 1; i <= 5; i++)
         {
             manager.updateSpeed(i * 20.0F);

               this_thread::sleep_for(chrono::milliseconds(100));
           }
     });

     // Multiple Reader Threads
     thread acc(ACC, ref(manager));
     thread aeb(AEB, ref(manager));
     thread lka(LKA, ref(manager));


    writer.join();
    acc.join();
    aeb.join();
    lka.join();

    return 0;
}
