//
// Created by ryanseavey on 1/23/25.
//
#include "RyUtil.hpp"

    template<typename T>
    class convenient_ptr{
        T* ptr;

    public:
        // Constructor
        explicit convenient_ptr(T* raw_ptr = nullptr) : ptr(raw_ptr) {}

        // Move constructor
        convenient_ptr(convenient_ptr&& other) noexcept
            : ptr(other.ptr) {
            other.ptr = nullptr;
        }

        // Move assignment
        convenient_ptr& operator=(convenient_ptr&& other) noexcept {
            if (this != &other) {
                delete ptr;
                ptr = other.ptr;
                other.ptr = nullptr;
            }
            return *this;
        }

        // Destructor - this is where the magic happens
        ~convenient_ptr() {
            delete ptr;
        }

        convenient_ptr(const convenient_ptr& other) 
        : ptr(other.ptr ? other.ptr : nullptr) {}

        // Copy assignment operator
        convenient_ptr& operator=(const convenient_ptr& other) {
            if (this != &other) {
                delete ptr;
                ptr = other.ptr ? other.ptr : nullptr;
            }
            return *this;
        }

        // Pointer-like operations
        T* get() { return ptr; }
        T& operator*() { return *ptr; }
        T* operator->() { return ptr; }

        // Useful for checking if pointer is valid
        explicit operator bool() const { return ptr != nullptr;}

        template <class ... Args>
        static convenient_ptr make_convenient(Args&& ... args) {
            return convenient_ptr(new T(std::forward<Args>(args)...));
        }
    };