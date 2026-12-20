#include "../standard.hpp"
using namespace std;

// Represents a resource that is costly to create
class Connection
{
public:
    Connection() // Constructor logs creation
    {
        cout << "Connection created\n";
    }


     void use() // Simulate usage
     {
         cout << "Using connection\n";
     }
};

// Manages a pool of reusable Connection objects
class ConnectionPool
{
private:
    queue<unique_ptr<Connection>> pool; // Stores available connections
    int maxSize;    // Maximum pool capacity

public:
    ConnectionPool(int size) : maxSize(size)
    {
        for (int i = 0; i < maxSize; ++i)
        {
            pool.push(make_unique<Connection>()); // Pre-create connections
        }
    }

     unique_ptr<Connection> acquire()
     {
         if (pool.empty()) // Check if pool is empty
         {
             cout << "No available connections\n";
             return nullptr;    // Return null if none available
         }

         auto obj = move(pool.front());   // Take ownership of front object
         pool.pop();                      // Remove it from pool
         return obj;                      // Return to caller
     }

     void release(unique_ptr<Connection> obj)
     {
         pool.push(move(obj)); // Return object back to pool
     }
};

int main()
{
    ConnectionPool pool(2);         // Create pool with 2 connections


     auto conn1 = pool.acquire();           // Acquire first connection
     auto conn2 = pool.acquire();

     if (conn1) conn1->use();              // Use first connection if valid
     if (conn2) conn2->use();

     pool.release(move(conn1));            // Return first connection to pool

     auto conn3 = pool.acquire();          // Acquire again from pool
     if (conn3) conn3->use();              // Use reused connection

    return 0;
}
