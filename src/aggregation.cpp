#include <iostream>
using namespace std;
class Sensor {
public:
    void read() {
        cout << "Sensor reading\n";
    }
};

class EVTSystem {
private:
    Sensor *sensor;

public:
    EVTSystem(Sensor *s) {
        sensor = s;
    }
};

// Added driver for this class fragment.
int main(){Sensor s; EVTSystem system(&s); s.read();}
