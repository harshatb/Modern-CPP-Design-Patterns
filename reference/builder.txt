#include <iostream>
#include <string>
using namespace std;

// Product
class ADASConfig
{
public:
    bool acc = false;
    bool aeb = false;
    bool lka = false;
    int maxSpeed = 0;

     void display() const
     {
         cout << "ADAS Configuration\n";
         cout << "ACC: " << acc << endl;
         cout << "AEB: " << aeb << endl;
         cout << "LKA: " << lka << endl;
         cout << "Max Speed: " << maxSpeed << endl;
     }
};

// Builder Interface
class ADASBuilder
{
public:
    virtual void buildACC() = 0;
    virtual void buildAEB() = 0;
    virtual void buildLKA() = 0;
    virtual void setMaxSpeed(int speed) = 0;

     virtual ADASConfig getResult() = 0;


     virtual ~ADASBuilder() = default;
};

// Concrete Builder
class VehicleADASBuilder : public ADASBuilder
{
private:
    ADASConfig config;

public:
    void buildACC() override
    {
        config.acc = true;
    }

     void buildAEB() override
     {
         config.aeb = true;
     }

     void buildLKA() override
     {
         config.lka = true;
     }

     void setMaxSpeed(int speed) override
     {
         config.maxSpeed = speed;
     }

     ADASConfig getResult() override
     {
         return config;
     }
};

// Director
class ADASDirector
{
public:
    void buildHighwayADAS(ADASBuilder& builder)
    {
        builder.buildACC();
        builder.buildAEB();
        builder.buildLKA();


         builder.setMaxSpeed(120);
     }

     void buildBasicADAS(ADASBuilder& builder)
     {
         builder.buildAEB();
         builder.setMaxSpeed(80);
     }
};

// Main
int main()
{
    VehicleADASBuilder builder;
    ADASDirector director;

     // Build Highway ADAS
     director.buildHighwayADAS(builder);

     ADASConfig config = builder.getResult();
     config.display();

     return 0;
}
