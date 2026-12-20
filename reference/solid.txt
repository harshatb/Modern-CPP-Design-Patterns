#include <iostream>
#include <vector>
#include <memory>

using namespace std;

 // SRP + ISP
// Interface for event handler
class IEventHandler {
public:
    virtual void handleEvent(const string& event) = 0;
    virtual ~IEventHandler() {}
};

// OCP + LSP
// Logger module
class LoggerHandler : public IEventHandler {
public:


     void handleEvent(const string& event) override {
         cout << "[Logger] Event Logged: " << event << endl;
     }
};

// Dashboard display module
class DashboardHandler : public IEventHandler {
public:
    void handleEvent(const string& event) override {
        cout << "[Dashboard] Display Event: " << event << endl;
    }
};

// DIP
// ECU Event Manager
class EventManager {
private:
    vector<shared_ptr<IEventHandler>> handlers;

public:
    void registerHandler(shared_ptr<IEventHandler> handler) {
        handlers.push_back(handler);
    }

     void notifyEvent(const string& event) {
         for (auto& h : handlers) {
             h->handleEvent(event);
         }
     }
};

//   Main Automotive EVT simulation
int main() {

     EventManager evtManager;

     shared_ptr<IEventHandler> logger = make_shared<LoggerHandler>();
     shared_ptr<IEventHandler> dashboard = make_shared<DashboardHandler>();

     evtManager.registerHandler(logger);
     evtManager.registerHandler(dashboard);

     cout << "Vehicle Event: OverSpeed\n";

     evtManager.notifyEvent("OverSpeed");



    return 0;
}
