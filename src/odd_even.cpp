#include "../standard.hpp"
using namespace std;

class Numberprint
{
    std::mutex mtx;           // Mutex to protect shared data (counter, eventurn)
    int counter;                   // Shared resource → current number to print
    std::condition_variable cv;    // Used for thread synchronization
    bool eventurn;        // Flag to decide whose turn (false = odd, true = even)

public:
    // Constructor → initialize counter and turn
    Numberprint() : counter(1), eventurn(false) {} // Start with odd thread

    void printOdd()
    {
        while (true)
        {
            std::unique_lock<std::mutex> lock(mtx);
            // unique_lock is required for condition_variable

             // Wait until:
             // 1) It's odd thread's turn (!eventurn)
             // 2) OR work is finished (counter > 10)
             cv.wait(lock, [this] { return !eventurn || counter > 10; });

             // Exit condition after waking up
             if (counter > 10)


            break;

        // Critical section → safe access to shared resource
        cout << "Odd: " << counter << '\n';

        counter++;          // Move to next number
        eventurn = true;    // Give turn to even thread

        // Notify other thread (even thread)
        cv.notify_all();
    }
}

void printEven()
{
    while (true)
    {
        std::unique_lock<std::mutex> lock(mtx);

        // Wait until:
        // 1) It's even thread's turn (eventurn == true)
        // 2) OR work is finished
        cv.wait(lock, [this] { return eventurn || counter > 10; });

        if (counter > 10)
            break;

        cout << "Even: " << counter << '\n';

        counter++;          // Increment shared counter
        eventurn = false;   // Give turn back to odd thread

        cv.notify_all();    // Wake up waiting thread
    }
}

void runthreads()
{
    // Create two threads:
    // t1 → prints even numbers
    // t2 → prints odd numbers
    std::thread t1(&Numberprint::printEven, this);
    std::thread t2(&Numberprint::printOdd, this);

    // Wait for both threads to finish


          t1.join();
          t2.join();
     }
};

int main()
{
    Numberprint np;        // Create object
    np.runthreads();       // Start threads
    return 0;
}
