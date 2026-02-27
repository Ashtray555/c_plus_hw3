#include "MySharedPtr.h"
#include <iostream>

int main() {
    MySharedPtr<int> ptr1(new int(42));
    std::cout << "ptr1 use_count: " << ptr1.use_count() << " value: " << *ptr1 << std::endl;

    MySharedPtr<int> ptr2 = ptr1;
    std::cout << "ptr2 use_count: " << ptr2.use_count() << " value: " << *ptr2 << std::endl;

    *ptr2 = 100;
    std::cout << "ptr1 value after change: " << *ptr1 << std::endl;

    MySharedPtr<int> ptr3;
    ptr3 = ptr2;
    std::cout << "ptr3 use_count: " << ptr3.use_count() << " value: " << *ptr3 << std::endl;

    std::cout << "ptr1 use_count: " << ptr1.use_count() << std::endl;
    std::cout << "ptr2 use_count: " << ptr2.use_count() << std::endl;
    std::cout << "ptr3 use_count: " << ptr3.use_count() << std::endl;

    if (ptr1) {
        std::cout << "ptr1 is valid" << std::endl;
    }
    if (ptr3.get()) {
        std::cout << "ptr3 raw pointer: " << ptr3.get() << std::endl;
    }
    return 0;
}
