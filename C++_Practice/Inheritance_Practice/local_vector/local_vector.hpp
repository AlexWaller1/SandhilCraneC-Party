#include <cstddef> // For size_t
#include <stdexcept> // For std::out_of_range

template <typename T>
class local_vector {
    private:
        T* data;
        size_t current_size;
        size_t current_capacity;

        void resize(size_t new_capacity) {
            // 1. Allocate a new, larger block of raw memory
            T* new_data = new T[new_capacity];

            // 2. Copy existing elements to the new block
            for (size_t i = 0; i < current_size; i++) {
                new_data[i] = data[i];
            }

            delete[] data;
            data = new_data;
            current_capacity = new_capacity;
        }

    public:
        // Constructor: Start with a small initial capacity
        local_vector() : data(new T[2]), current_size(0), current_capacity(2) {}

        // Destructor: Crucial in C++ to prevent memory leaks
        ~local_vector() {
            delete[] data;
        }

        void push_back(const T& value) {
            if (current_size == current_capacity) {
                resize(current_capacity * 2); // Double capacity when full
            }
            data[current_size++] = value;
        }

        void pop_back() {
            if (current_size > 0) {
                --current_size;
            }
        }

        // Overload [] for array-style indexing
        T& operator[](size_t index) {
            return data[index];
        }

        size_t size() const { return current_size; }
        size_t capacity() const { return current_capacity; }
};