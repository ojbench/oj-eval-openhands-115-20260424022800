
#include "src.hpp"
#include <iostream>
#include <string>

using namespace sjtu;

class TestClass {
public:
    int value;
    std::string name;
    
    TestClass(int v, const std::string& n) : value(v), name(n) {
        std::cout << "TestClass constructed: " << value << ", " << name << std::endl;
    }
    
    TestClass(const TestClass& other) : value(other.value), name(other.name) {
        std::cout << "TestClass copy constructed: " << value << ", " << name << std::endl;
    }
    
    ~TestClass() {
        std::cout << "TestClass destructed: " << value << ", " << name << std::endl;
    }
    
    void print() const {
        std::cout << "TestClass: value=" << value << ", name=" << name << std::endl;
    }
};

int main() {
    std::cout << "=== Testing unique_ptr basic functionality ===" << std::endl;
    
    // Test 1: Default constructor
    unique_ptr<int> empty_ptr;
    std::cout << "Empty pointer get(): " << empty_ptr.get() << std::endl;
    
    // Test 2: Constructor with raw pointer
    unique_ptr<int> ptr1(new int(42));
    std::cout << "ptr1 value: " << *ptr1 << std::endl;
    std::cout << "ptr1 get(): " << ptr1.get() << std::endl;
    
    // Test 3: Move constructor
    unique_ptr<int> ptr2 = std::move(ptr1);
    std::cout << "After move, ptr1 get(): " << ptr1.get() << std::endl;
    std::cout << "ptr2 value: " << *ptr2 << std::endl;
    
    // Test 4: Move assignment
    unique_ptr<int> ptr3;
    ptr3 = std::move(ptr2);
    std::cout << "After move assignment, ptr2 get(): " << ptr2.get() << std::endl;
    std::cout << "ptr3 value: " << *ptr3 << std::endl;
    
    // Test 5: reset
    ptr3.reset();
    std::cout << "After reset, ptr3 get(): " << ptr3.get() << std::endl;
    
    // Test 6: release
    unique_ptr<int> ptr4(new int(100));
    int* raw_ptr = ptr4.release();
    std::cout << "Released raw pointer value: " << *raw_ptr << std::endl;
    std::cout << "After release, ptr4 get(): " << ptr4.get() << std::endl;
    delete raw_ptr; // Need to manually delete since we released ownership
    
    std::cout << "\n=== Testing with custom class ===" << std::endl;
    
    // Test 7: With custom class
    unique_ptr<TestClass> obj_ptr(new TestClass(123, "test"));
    obj_ptr->print();
    (*obj_ptr).print();
    
    std::cout << "\n=== Testing make_unique ===" << std::endl;
    
    // Test 8: make_unique
    unique_ptr<TestClass> obj_ptr2 = make_unique(TestClass(456, "make_unique_test"));
    obj_ptr2->print();
    
    std::cout << "\n=== Testing size constraint ===" << std::endl;
    
    // Test 9: Size constraint
    std::cout << "sizeof(unique_ptr<int>): " << sizeof(unique_ptr<int>) << std::endl;
    std::cout << "sizeof(void*): " << sizeof(void*) << std::endl;
    
    std::cout << "\n=== End of tests ===" << std::endl;
    return 0;
}
