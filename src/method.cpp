#include "../standard.hpp"
using namespace std;

// Request sent from Proxy to Skeleton
struct RequestData
{
    int id;           // request id
    string message;   // request payload
};

// Response returned from Skeleton to Proxy
struct ResponseData
{
    string result;    // processed result
};

// Skeleton acts as server (service provider)
class Skeleton
{
public:
    ResponseData process(const RequestData& req)
    {
        cout << "Skeleton processing request "
             << req.id << ": " << req.message << endl; // process request

          return {"Processed: " + req.message}; // return response
     }
};

// Proxy acts as client
class Proxy
{
    string name; // client name

public:
    Proxy(const string& n) : name(n) {}



     void callMethod(Skeleton& skeleton)
     {
         RequestData req{1, "Obstacle detected"}; // create request

          cout << "Proxy " << name << " sending request\n"; // send request

          ResponseData res = skeleton.process(req); // call server method

          cout << "Proxy " << name << " received response -> "
               << res.result << endl; // handle response
     }
};

int main()
{
    Skeleton skeleton; // create server

     Proxy p1("Camera");
     Proxy p2("Radar");

     p1.callMethod(skeleton); // client 1 call
     p2.callMethod(skeleton); // client 2 call

     return 0;
}
