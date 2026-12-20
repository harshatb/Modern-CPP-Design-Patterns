#include <cstdlib>
#include <deque>
#include "../standard.hpp"
using namespace std;

// Data structure representing vehicle inputs
struct VehicleData
{


     int speed;
     int gear;
};

class VehicleSystem
{
private:
    // Shared resources
    mutex mtx;                      // Mutex to protect shared buffer
    deque<VehicleData> buffer;      // Shared queue between producer & consumers
    condition_variable cv;          // Condition variable for synchronization

     const int maxBuffersize = 5;   // Maximum buffer capacity
     bool done = false;             // Flag to indicate producer finished work

public:
    void producer(int count)
    {
        // Produce data 'count' times
        while (count--)
        {
            // Simulate periodic input (100 ms)
            this_thread::sleep_for(chrono::milliseconds(100));

            // Simulated vehicle data (speed + gear)
            VehicleData data{rand() % 120, rand() % 6};

            unique_lock<mutex> lock(mtx); // Lock mutex

            // Wait until buffer has space (avoid overflow)
            // Predicate prevents spurious wakeups
            cv.wait(lock, [this]() {
                return buffer.size() < maxBuffersize;
            });

            buffer.push_back(data); // Add data to buffer

            cout << "Produced -> Speed: " << data.speed
                 << " Gear: " << data.gear << '\n';

            lock.unlock(); // Release lock early (optimization)

            cv.notify_all(); // Notify all consumers (multiple threads)
        }


         // Mark production complete (critical section)
         {
             lock_guard<mutex> lock(mtx);
             done = true; // Signal no more data will be produced
         }

         // Wake up all consumers to allow graceful exit
         cv.notify_all();
     }

     void consumer(int id)
     {
         // Keep consuming until termination condition
         while (true)
         {
             unique_lock<mutex> lock(mtx); // Lock mutex

             // Wait until:
             // 1) buffer has data OR
             // 2) producer is done (avoid deadlock)
             cv.wait(lock, [this]() {
                 return !buffer.empty() || done;
             });

             // Exit condition:
             // If buffer empty AND producer finished → no more work
             if (buffer.empty() && done)
             {
                 break;
             }

             // Get front element (FIFO - suitable for streaming data)
             auto data = buffer.front();
             buffer.pop_front(); // Remove consumed data

             cout << "Consumer " << id
                  << " processed -> Speed: " << data.speed
                  << " Gear: " << data.gear << '\n';

             lock.unlock(); // Release lock before notifying

             cv.notify_one(); // Notify producer (space available)
         }
     }
};



int main()
{
    VehicleSystem system;

    // Start producer thread (simulates client input)
    jthread prod(&VehicleSystem::producer, &system, 10);

    // Start multiple consumer threads
    jthread c1(&VehicleSystem::consumer, &system, 1);
    jthread c2(&VehicleSystem::consumer, &system, 2);

    return 0;
}
