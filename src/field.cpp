#include "../standard.hpp"
using namespace std;

// Skeleton acts as server holding field state
class Skeleton


{
     int value = 0; // field value

     vector<function<void(int)>> subscribers; // listeners for field updates

public:
    // Getter (read field)
    int get() const
    {
        return value; // return current value
    }

     // Setter (write field)
     void set(int v)
     {
         value = v; // update field

         // notify all subscribers on change
         for (auto& cb : subscribers)
             cb(value);
     }

     // Subscribe for field updates
     void subscribe(function<void(int)> cb)
     {
         subscribers.push_back(cb); // store callback
     }
};

// Proxy acts as client
class Proxy
{
    string name; // client name

public:
    Proxy(string n) : name(n) {}

     // Subscribe to field updates
     void subscribeToField(Skeleton& sk)
     {
         sk.subscribe([this](int v) {
             cout << "Proxy " << name
                  << " field updated -> " << v << endl; // handle update
         });
     }



     // Set field value
     void setValue(Skeleton& sk, int v)
     {
         cout << "Proxy " << name << " setting value\n"; // send update
         sk.set(v);
     }

     // Get field value
     void getValue(Skeleton& sk)
     {
         cout << "Proxy " << name << " read value = "
              << sk.get() << endl; // read current value
     }
};

int main()
{
    Skeleton sk; // create server

     Proxy p1("Camera"), p2("Radar");

     p1.subscribeToField(sk); // subscribe updates
     p2.subscribeToField(sk);

     p1.setValue(sk, 100); // update field

     p2.getValue(sk); // read field

     return 0;
}
