#include "../standard.hpp"
using namespace std;

// Singleton class
class Singleton
{
private:

    // Private constructor
    // Prevents creating objects outside the class
    Singleton()
    {
        cout << "Constructor Called" << endl;
    }

    // Prevent copy construction
    Singleton(const Singleton&) = delete;

    // Prevent assignment
    Singleton& operator=(const Singleton&) = delete;

public:

    // Static function to get Singleton instance
    static Singleton& getInstance()
    {
        // Local static object
        // Created only once
        // Thread-safe initialization (C++11 onwards)


          static Singleton instance;

          // Return the same object every time
          return instance;
     }

     // Normal member function
     void showMessage()
     {
         cout << "Singleton Instance: " << this << endl;
     }
};

int main()
{
    // Thread 1
    jthread t1([]() {
        Singleton::getInstance().showMessage();
    });

     // Thread 2
     jthread t2([]() {
         Singleton::getInstance().showMessage();
     });

     // No explicit join required.
     // jthread automatically joins when destroyed.

     return 0;
}
