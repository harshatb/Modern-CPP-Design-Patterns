#include "../standard.hpp"
using namespace std;

// Template class → supports any data type
template <class T>
class myshared_ptr
{
private:
    T* ptr = nullptr;          // Raw pointer to managed object
    int* ref_count = nullptr; // Reference count (shared ownership)

    // Helper → decrease count and delete if last owner
    void release()
    {
        if (ref_count)
        {
            if (--(*ref_count) == 0)   // Last owner
            {
                delete ptr;            // Delete object
                delete ref_count;      // Delete counter
            }
            ptr = nullptr;             // Avoid dangling pointer
            ref_count = nullptr;
        }
    }

public:

    // explicit → prevents implicit conversion from raw pointer
    // Use case: avoids accidental creation of shared_ptr from raw pointer
    explicit myshared_ptr(T* p = nullptr)
        : ptr(p), ref_count(p ? new int(1) : nullptr) {}

    // Copy constructor → share ownership
    myshared_ptr(const myshared_ptr& a)
        : ptr(a.ptr), ref_count(a.ref_count)
    {
        if (ref_count)
            (*ref_count)++; // Increase reference count
    }



// Copy assignment → share ownership safely
myshared_ptr& operator=(const myshared_ptr& a)
{
    if (this != &a) // Prevent self-assignment
    {
        // Release current resource
        // if we comment ref_count is never decremented,
        // Managed object is never deleted
        release();

       ptr = a.ptr;
       ref_count = a.ref_count;

       if (ref_count)
           (*ref_count)++;      // Increase count
    }
    return *this;
}

// Move constructor → transfer ownership
myshared_ptr(myshared_ptr&& a) noexcept
    : ptr(a.ptr), ref_count(a.ref_count)
{
    a.ptr = nullptr;
    a.ref_count = nullptr;
}

// Move assignment → transfer ownership
myshared_ptr& operator=(myshared_ptr&& a) noexcept
{
    if (this != &a)             // Prevent self-move
    {
        release();

       ptr = a.ptr;
       ref_count = a.ref_count;

       a.ptr = nullptr;
       a.ref_count = nullptr;
    }
    return *this;
}

// Destructor → cleanup when last owner


~myshared_ptr()
{
    release();
}

// Dereference
T& operator*() const
{
    return *ptr;
}

// Arrow operator
T* operator->() const
{
    return ptr;
}

// Get raw pointer
T* get() const noexcept
{
    return ptr;
}

// explicit bool → prevents unintended conversions
explicit operator bool() const noexcept
{
    return ptr != nullptr;
}

// Reset → release old and take new
void reset(T* p = nullptr) noexcept
{
    release();

    if (p)
    {
        ptr = p;
        ref_count = new int(1);
    }
}

// Number of owners
int use_count() const
{
    return ref_count ? *ref_count : 0;


     }
};

// Function to demonstrate explicit use case
void process(myshared_ptr<int> p)
{
    cout << "Processing: " << *p << endl;
}

int main()
{
    // Correct: explicit construction
    myshared_ptr<int> p1(new int(42));
    cout << "p1: " << *p1 << ", use_count: " << p1.use_count() << endl;

     // Not allowed due to explicit
     // myshared_ptr<int> p2 = new int(10);    // implicit conversion blocked

     // Copy → shared ownership
     myshared_ptr<int> p2 = p1;
     cout << "p2: " << *p2 << ", use_count: " << p2.use_count() << endl;

     // Move → transfer ownership
     myshared_ptr<int> p3 = move(p2);
     cout << "p3: " << *p3 << ", use_count: " << p3.use_count() << endl;

     cout << "p2 after move: " << (p2 ? "not null" : "null") << endl;

     // Without explicit → dangerous implicit conversion
     // process(new int(100));

     // With explicit → must be intentional
     process(myshared_ptr<int>(new int(100)));

     p1.reset();
     cout << "p1 after reset, use_count: " << p1.use_count() << endl;

     return 0;
}
