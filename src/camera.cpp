#include <cstdlib>
#include <deque>
#include "../standard.hpp"
using namespace std;

class CameraSystem
{
private:
    // Shared resources


   mutex mtx;
   deque<int> buffer;
   condition_variable cv;

   const int maxBuffersize = 5;
   bool done = false;

public:
    void producer(int frames)
    {
        while (frames--)
        {
            this_thread::sleep_for(chrono::milliseconds(100)); // simulate camera input

           unique_lock<mutex> lock(mtx);

           // wait until buffer has space
           cv.wait(lock, [this]() {
               return buffer.size() < maxBuffersize;
           });

           int data = rand() % 100;
           buffer.push_back(data);

           cout << "Produced (camera frame): " << data << '\n';

           lock.unlock();
           cv.notify_all(); // notify all consumers
       }

       // mark done
       {
           lock_guard<mutex> lock(mtx);
           done = true;
       }

       cv.notify_all();
   }

   void consumer(int id)
   {
       while (true)
       {
           unique_lock<mutex> lock(mtx);



              // wait until data available OR producer done
              cv.wait(lock, [this]() {
                  return !buffer.empty() || done;
              });

              if (buffer.empty() && done)
              {
                  break;
              }

              int val = buffer.front();
              buffer.pop_front();

              cout << "Consumer " << id << " processed: " << val << '\n';

              lock.unlock();
              cv.notify_one(); // notify producer
         }
     }
};

int main()
{
    CameraSystem system;

     // Threads call member functions (pass object reference)
     jthread prod(&CameraSystem::producer, &system, 10);

     jthread c1(&CameraSystem::consumer, &system, 1);
     jthread c2(&CameraSystem::consumer, &system, 2);
     jthread c3(&CameraSystem::consumer, &system, 3);

     return 0;
}
