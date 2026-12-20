#include "../standard.hpp"
using namespace std;

// Template class to support any data type
template<typename T>
class myunique_ptr
{
private:
    T* ptr = nullptr;   // Raw pointer (owns the resource)

public:
    // explicit → prevents implicit conversion from raw pointer
    explicit myunique_ptr(T* p = nullptr) : ptr(p) {}

    // Destructor → releases owned resource
    ~myunique_ptr()
    {
        delete ptr;
    }

    // Disable copy (unique ownership)
    myunique_ptr(const myunique_ptr&) = delete;
    myunique_ptr& operator=(const myunique_ptr&) = delete;

    // Move constructor → transfer ownership
    myunique_ptr(myunique_ptr&& other) noexcept : ptr(other.ptr)
    {
        other.ptr = nullptr;
    }

    // Move assignment → transfer ownership safely
    myunique_ptr& operator=(myunique_ptr&& other) noexcept
    {


    // Prevent self-move assignment (avoid deleting your own resource)
    if (this != &other)
    {
        delete ptr;          // delete current resource
        ptr = other.ptr;     // take ownership
        other.ptr = nullptr; // nullify source
    }
    return *this;
}

// Get raw pointer (no ownership transfer)
T* get() const noexcept
{
    return ptr;
}

// Release ownership (caller must delete)
T* release() noexcept
{
    T* temp = ptr;
    ptr = nullptr;
    return temp;
}

// Reset with new pointer
void reset(T* p = nullptr)
{
    delete ptr;
    ptr = p;
}

// Dereference
T& operator*() const noexcept
{
    return *ptr;
}

// Member access
T* operator->() const noexcept
{
    return ptr;
}

// explicit bool → prevents unintended conversions
explicit operator bool() const noexcept


     {
         return ptr != nullptr;
     }
};

// Function to demonstrate explicit constructor use-case
void process(myunique_ptr<int> p)
{
    cout << "Processing value: " << *p << endl;
}

int main()
{
    // Correct: explicit construction
    myunique_ptr<int> p1(new int(42));
    cout << "p1 = " << *p1 << endl;

     // Not allowed due to explicit (uncomment → compilation error)
     // myunique_ptr<int> p2 = new int(10);

     // Move ownership
     myunique_ptr<int> p2 = move(p1);
     cout << "After move, p2 = " << *p2 << endl;

     // Reset p1
     p1.reset();
     cout << "p1 is " << (p1 ? "not null" : "null") << endl;

     // Move assignment
     p1 = move(p2);
     cout << "After move assignment, p1 = " << *p1 << endl;

     // Without explicit → this would work (bad)
     // process(new int(100));

     // With explicit → must be clear
     process(myunique_ptr<int>(new int(100)));

    return 0;
}
