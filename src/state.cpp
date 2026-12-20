#include <iostream>
#include <memory>
using namespace std;

// State Interface
class ACCState
{
public:
    virtual void handle() = 0;
    virtual ~ACCState() = default;
};


// State 1: OFF
class ACCOff : public ACCState
{
public:
    void handle() override
    {
        cout << "ACC is OFF\n";
    }
};

// State 2: ACTIVE
class ACCActive : public ACCState
{
public:
    void handle() override
    {
        cout << "ACC maintaining vehicle speed\n";
    }
};

// State 3: BRAKING
class ACCBraking : public ACCState
{
public:
    void handle() override
    {
        cout << "Obstacle detected! Applying brakes\n";
    }
};

// Context
class ACC
{
private:
    unique_ptr<ACCState> state;

public:
    void setState(unique_ptr<ACCState> newState)
    {
        state = move(newState);
    }

   void execute()
   {
       state->handle();


     }
};

int main()
{
    ACC acc;

     acc.setState(make_unique<ACCOff>());
     acc.execute();

     acc.setState(make_unique<ACCActive>());
     acc.execute();

     acc.setState(make_unique<ACCBraking>());
     acc.execute();

     return 0;
}
