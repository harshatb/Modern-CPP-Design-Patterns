#include "../standard.hpp"
using namespace std;

// Event Data represents the information sent to subscribers
struct EventData
{
    int id;            // unique event id
    string message;    // event description
};

// Skeleton acts as Publisher holding all subscriber callbacks
class Skeleton
{
    vector<function<void(const EventData&)>> subscribers; // list of callbacks

public:
    // Register a subscriber callback
    void subscribe(function<void(const EventData&)> callback)
    {
        subscribers.push_back(callback); // store callback
    }

     // Notify all subscribers when event occurs
     void notify(const EventData& data)
     {
         for (auto& cb : subscribers) // iterate all callbacks
         {
             cb(data); // invoke each callback with event data
         }
     }
};

// Proxy acts as Subscriber
class Proxy


{
public:
    Proxy(string name) : name(name) {} // initialize proxy name

     // Subscribe to Skeleton using lambda callback
     void subscribeTo(Skeleton& skeleton)
     {
         skeleton.subscribe(
             [this](const EventData& data) { // capture current object
                 this->handleEvent(data);    // call member handler
         });
     }

private:
    string name; // subscriber identity

     // Handle received event
     void handleEvent(const EventData& data)
     {
         cout << "Proxy : " << name << " received -> "
              << data.id << " : " << data.message << endl;
     }
};

int main()
{
    Skeleton skeleton; // create publisher

     Proxy p1("Camera"); // create subscriber
     Proxy p2("Radar"); // create subscriber

     p1.subscribeTo(skeleton); // register p1 callback
     p2.subscribeTo(skeleton); // register p2 callback

     EventData e{1, "Obstacle detected"}; // create event

     skeleton.notify(e); // broadcast event to all subscribers

     return 0;
}
