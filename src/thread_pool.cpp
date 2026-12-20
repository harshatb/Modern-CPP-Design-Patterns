#include "../standard.hpp"

using namespace std;

class ThreadPool
{
private:
    vector<thread> workers;
    queue<function<void()>> tasks;

    mutex mtx;
    condition_variable cv;

    bool stop = false;

public:

    // Constructor


ThreadPool(int numThreads)
{
    for (int i = 0; i < numThreads; i++)
    {
        workers.emplace_back([this]()
        {
            while (true)
            {
                function<void()> task;
                {
                    unique_lock<mutex> lock(mtx);
                    cv.wait(lock, [this]()
                    {
                        return stop || !tasks.empty();
                    });

                      if (stop && tasks.empty())
                          return;

                      task = move(tasks.front());
                      tasks.pop();
                  }

                  // Execute task outside lock
                  task();
              }
        });
    }
}

// Add task to queue
void enqueue(function<void()> task)
{
    {
        lock_guard<mutex> lock(mtx);
        if (stop)
            return;
        tasks.push(move(task));
    }
    cv.notify_one();
}

// Destructor
~ThreadPool()
{


         {
             lock_guard<mutex> lock(mtx);
             stop = true;
         }

         cv.notify_all();

         for (auto& worker : workers)
         {
             if (worker.joinable())
                 worker.join();
         }
     }
};

// ADAS application
int main()
{
    ThreadPool pool(3);

     // Camera Object Detection
     pool.enqueue([]()
     {
         cout << "Camera: Object Detection" << endl;
         this_thread::sleep_for(chrono::milliseconds(500));
     });

     // Lane Detection
     pool.enqueue([]()
     {
         cout << "Camera: Lane Detection" << endl;
         this_thread::sleep_for(chrono::milliseconds(500));
     });

     // Radar Processing
     pool.enqueue([]()
     {
         cout << "Radar: Object Tracking" << endl;
         this_thread::sleep_for(chrono::milliseconds(500));
     });

     // ACC Processing
     pool.enqueue([]()
     {
         cout << "ACC: Distance Calculation" << endl;


    });

    // AEB Processing
    pool.enqueue([]()
    {
        cout << "AEB: Collision Risk Calculation" << endl;
    });

    return 0;
}
