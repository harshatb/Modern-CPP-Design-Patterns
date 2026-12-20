#include <deque>
#include "../standard.hpp"
using namespace std;

class ProducerConsumer
{
private:
    // Shared resources
    std::mutex mtx;                       // Mutex to protect shared buffer
    std::deque<int> buffer;               // Shared queue between producer & consumer
    std::condition_variable cv;           // Condition variable for coordination

     const int maxBuffersize = 5;         // Maximum buffer capacity
     bool done = false;                   // Flag to indicate producer finished work

public:
    void producer(int val)
    {


    // Produce until val becomes 0
    while (val)
    {
        // Lock mutex (required for cv.wait)
        unique_lock<mutex> lock(mtx);

        // Wait until buffer has space (avoid overflow)
        // Predicate prevents spurious wakeups
        cv.wait(lock, [this]() {
            return buffer.size() < maxBuffersize;
        });

        buffer.push_back(val);             // Add item to buffer
        cout << "Produced: " << val << '\n'; // Log produced value

        val--;              // Decrement for next production
        lock.unlock();      // Manually release lock early (optimization)

        cv.notify_one();    // Notify one waiting consumer
    }

    // Mark production complete (critical section)
    {
        lock_guard<mutex> lock(mtx); // Lock mutex safely
        done = true;                 // Signal no more items will be produced
    }

    // Wake up all waiting consumers (important for exit)
    cv.notify_all();
}

void consumer()
{
    // Keep consuming until termination condition
    while (true)
    {
        unique_lock<mutex> lock(mtx); // Lock mutex

        // Wait until:
        // 1) buffer has data OR
        // 2) producer is done (to avoid deadlock)
        cv.wait(lock, [this]() {
            return !buffer.empty() || done;
        });


              // Exit condition:
              // If buffer empty AND producer finished → no more work
              if (buffer.empty() && done)
              {
                  break; // Exit loop safely
              }

              // Get last element (LIFO behavior)
              int val = buffer.back();
              buffer.pop_back(); // Remove consumed item

              cout << "Consumed: " << val << '\n'; // Log consumed value

              lock.unlock();   // Release lock before notifying
              cv.notify_one(); // Notify producer (space available)
         }
     }
};

int main()
{
    ProducerConsumer pc;

     // Start producer thread (produces values from 10 to 1)
     jthread t1(&ProducerConsumer::producer, &pc, 10);

     // Start consumer thread
     jthread t2(&ProducerConsumer::consumer, &pc);

     return 0;
}
