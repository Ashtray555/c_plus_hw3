#pragma once

#include <cstddef>
#include <utility>

// Simplified shared_ptr implementation

template <typename T>
class MySharedPtr {
private:
    T* ptr;
    long* ref_count;

    void release() {
        if (ref_count) {
            (*ref_count)--;
            if (*ref_count == 0) {
                delete ptr;
                delete ref_count;
            }
        }
    }

public:
    // Constructor from raw pointer
    explicit MySharedPtr(T* p = nullptr)
        : ptr(p), ref_count(p ? new long(1) : nullptr) {}

    // Destructor
    ~MySharedPtr() {
        release();
    }

    // Copy constructor
    MySharedPtr(const MySharedPtr& other)
        : ptr(other.ptr), ref_count(other.ref_count) {
        if (ref_count) {
            (*ref_count)++;
        }
    }

    // Copy assignment operator
    MySharedPtr& operator=(const MySharedPtr& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            ref_count = other.ref_count;
            if (ref_count) {
                (*ref_count)++;
            }
        }
        return *this;
    }

    // Assignment to underlying object
    T& operator=(const T& r) {
        *ptr = r;
        return *ptr;
    }

    // Dereference
    T& operator*() const {
        return *ptr;
    }

    // Member access
    T* operator->() const {
        return ptr;
    }

    // Reference count
    long use_count() const {
        return ref_count ? *ref_count : 0;
    }

    // Get raw pointer
    T* get() const noexcept {
        return ptr;
    }

    // Bool conversion
    explicit operator bool() const noexcept {
        return ptr != nullptr;
    }
};
