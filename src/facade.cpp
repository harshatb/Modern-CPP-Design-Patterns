#include <iostream>
using namespace std;

// Subsystem 1: Camera
class Camera
{
public:
    bool detectVehicle()
    {
        cout << "Camera detecting vehicle" << endl;
        return true;


     }
};

// Subsystem 2: Headlight
class Headlight
{
public:
    void lowBeam()
    {
        cout << "Low Beam ON" << endl;
    }

     void highBeam()
     {
         cout << "High Beam ON" << endl;
     }

     void off()
     {
         cout << "Headlight OFF" << endl;
     }
};

// Facade
class IntelligentHeadlight
{
private:
    Camera camera;
    Headlight headlight;

public:
    void activate()
    {
        bool vehicleDetected = camera.detectVehicle();

         if (vehicleDetected)
             headlight.lowBeam();
         else
             headlight.highBeam();
     }

     void deactivate()
     {
         headlight.off();
     }


};

// Client
int main()
{
    IntelligentHeadlight adas;

     adas.activate();

     adas.deactivate();

     return 0;
}
