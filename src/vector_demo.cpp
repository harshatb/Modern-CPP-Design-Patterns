// Self implementation of Vector Class in C++
#include "../standard.hpp"
using namespace std;

template <typename T>
class vectorClass
{
private:
    T* arr;        // Pointer to dynamic array
    int capacity; // Total capacity
    int current;   // Current number of elements

public:
    // Constructor
    vectorClass()
    {
        arr = new T[1]; // initial capacity = 1
        capacity = 1;
        current = 0;
    }

    // Destructor
    ~vectorClass()
    {
        delete[] arr; // free memory
    }

    // Push element at end
    void push(T data)
    {
        // If array is full → double capacity
        if (current == capacity)
        {
            T* temp = new T[2 * capacity];

             // Copy old elements
             for (int i = 0; i < capacity; i++)
             {
                 temp[i] = arr[i];
             }



        delete[] arr;        // delete old memory
        capacity *= 2;       // double capacity
        arr = temp;          // point to new memory
    }

    arr[current] = data; // insert element
    current++;
}

// Push at index (simple replace)
void push(T data, int index)
{
    if (index == current)
        push(data);        // same as normal push
    else if (index < current)
        arr[index] = data; // overwrite
}

// Get element
T get(int index)
{
    if (index < current)
        return arr[index];

    return T(); // return default value
}

// Remove last element
void pop()
{
    if (current > 0)
        current--;
}

// Size
int size() const
{
    return current;
}

// Capacity
int getcapacity() const
{
    return capacity;


     }

     // Empty check
     bool empty() const
     {
         return current == 0;
     }

     // Operator[]
     T& operator[](int index)
     {
         return arr[index];
     }

     const T& operator[](int index) const
     {
         return arr[index];
     }

     // Print elements
     void print() const
     {
         for (int i = 0; i < current; i++)
         {
             cout << arr[i] << " ";
         }
         cout << endl;
     }
};

// ===== Simple Main =====
int main()
{
    vectorClass<int> v;

     v.push(10);
     v.push(20);
     v.push(30);

     cout << "Elements: ";
     v.print();

     cout << "Size: " << v.size() << endl;
     cout << "Capacity: " << v.getcapacity() << endl;


    // Update index
    v.push(100, 1);

    cout << "After update: ";
    v.print();

    // Access using []
    cout << "v[1] = " << v[1] << endl;

    // Remove last
    v.pop();

    cout << "After pop: ";
    v.print();

    return 0;
}
