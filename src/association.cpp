#include <iostream>
using namespace std;
class Logger {
public:
    void log() {
        cout << "Logging data\n";
    }
};

class EVTModule {
public:
    void performTest(Logger &log) {
        log.log();


         }
};

// Added driver for this class fragment.
int main(){Logger l; EVTModule m; m.performTest(l);}
