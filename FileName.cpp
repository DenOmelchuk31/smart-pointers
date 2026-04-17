#include <iostream>
#include <string>
using namespace std;

template<typename T>
class UniquePtr {
    T* ptr;
public:
    explicit UniquePtr(T* p = nullptr) : ptr(p) {}
    ~UniquePtr() { delete ptr; }

    UniquePtr(UniquePtr&& o) noexcept : ptr(o.ptr) { o.ptr = nullptr; }
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    T& operator*()  const { return *ptr; }
    T* operator->() const { return ptr; }
};

template<typename T>
class SharedPtr {
    T* ptr;
    int* count;

    void release() {
        if (count && --(*count) == 0) { delete ptr; delete count; }
    }
public:
    explicit SharedPtr(T* p = nullptr)
        : ptr(p), count(p ? new int(1) : nullptr) {
    }
    ~SharedPtr() { release(); }

    SharedPtr(const SharedPtr& o) : ptr(o.ptr), count(o.count) {
        if (count) ++(*count);
    }

    T& operator*()  const { return *ptr; }
    T* operator->() const { return ptr; }
    int use_count() const { return count ? *count : 0; }
};

template<typename T>
class AutoPtr {
    T* ptr;
public:
    explicit AutoPtr(T* p = nullptr) : ptr(p) {}
    ~AutoPtr() { delete ptr; }

    AutoPtr(AutoPtr& o) : ptr(o.ptr) { o.ptr = nullptr; }

    T& operator*()  const { return *ptr; }
    T* operator->() const { return ptr; }
};

template<typename T>
class Vector {
    T* data;
    int size;
    int capacity;
public:
    Vector() : data(new T[2]), size(0), capacity(2) {}
    ~Vector() { delete[] data; }

    void push_back(const T& val) {
        if (size == capacity) {
            capacity *= 2;
            T* newData = new T[capacity];
            for (int i = 0; i < size; i++) newData[i] = data[i];
            delete[] data;
            data = newData;
        }
        data[size++] = val;
    }

    T& operator[](int i) const { return data[i]; }
    int getSize()        const { return size; }
};

void TestSmartPointers() {
    cout << "=== UniquePtr ===" << endl;
    UniquePtr<int> uPtr(new int(42));
    cout << "*uPtr: " << *uPtr << endl;

    cout << "\n=== SharedPtr ===" << endl;
    SharedPtr<int> sPtr(new int(100));
    SharedPtr<int> sPtr1 = sPtr;
    SharedPtr<int> sPtr2 = sPtr1;
    cout << "*sPtr: " << *sPtr << endl;
    cout << "use_count: " << sPtr.use_count() << endl;

    cout << "\n=== AutoPtr ===" << endl;
    AutoPtr<string> aPtr(new string("hello"));
    cout << "*aPtr: " << *aPtr << endl;
    AutoPtr<string> aPtr1(aPtr);
    cout << "*aPtr1: " << *aPtr1 << endl;

    cout << "\n=== Vector ===" << endl;
    Vector<int> vec;
    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);
    for (int i = 0; i < vec.getSize(); i++)
        cout << "vec[" << i << "]: " << vec[i] << endl;
}

int main() {
    TestSmartPointers();
}