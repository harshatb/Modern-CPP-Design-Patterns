#include <iostream>
using namespace std;
class VehicleModule {
public:
    void start() {
        cout << "Vehicle module started\n";
    }
};

class EVTModule : public VehicleModule {
public:
    void runTest() {
        cout << "Running EVT test\n";
    }
};

// Added driver for this class fragment.
int main(){EVTModule m; m.start(); m.runTest();}
