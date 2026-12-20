#include <iostream>
using namespace std;
class DiagnosticManager {
public:
    void checkFault() {
        cout << "Checking faults\n";
    }
};

class EVTECU {
private:
    DiagnosticManager diag;         // strong ownership

public:
    void runDiag() {
        diag.checkFault();
    }
};

// Added driver for this class fragment.
int main(){EVTECU ecu; ecu.runDiag();}
