#include <iostream>
#include <memory>
#include <unordered_map>
#include <functional>



using namespace std;

// ADAS Feature Type
enum class ADASFeature
{
    ACC,
    AEB
};

// Base Interface
class ADASService
{
public:
    virtual void execute() = 0;

     virtual ~ADASService() = default;
};

// Concrete Service 1 - Adaptive Cruise Control
class ACCService : public ADASService
{
public:
    void execute() override
    {
        cout << "[ADAS] Adaptive Cruise Control Activated\n";
    }
};

// Concrete Service 2 - Automatic Emergency Braking
class AEBService : public ADASService
{
public:
    void execute() override
    {
        cout << "[ADAS] Automatic Emergency Braking Activated\n";
    }
};

// Factory Class
class ADASFactory
{
public:
    static unique_ptr<ADASService> createService(ADASFeature feature)
    {


         static unordered_map<ADASFeature,
             function<unique_ptr<ADASService>()>> factoryMap =
         {
             {
                 ADASFeature::ACC,
                 []()
                 {
                     return make_unique<ACCService>();
                 }
             },
             {
                 ADASFeature::AEB,
                 []()
                 {
                     return make_unique<AEBService>();
                 }
             }
         };

         auto it = factoryMap.find(feature);

         if (it != factoryMap.end())
         {
             return it->second();
         }

         return nullptr;
     }
};

// Main Function
int main()
{
    // Request ACC
    auto acc = ADASFactory::createService(ADASFeature::ACC);

     if (acc)
         acc->execute();

     // Request AEB
     auto aeb = ADASFactory::createService(ADASFeature::AEB);

     if (aeb)
         aeb->execute();


     return 0;
}
