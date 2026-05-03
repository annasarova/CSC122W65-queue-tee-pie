#include <iostream>

template <typename T>
class QueueTees {
private:
    T* arr;
    int capacity;
    int front_index;
    int rear_index;
    int count;

public:
    QueueTees(int size = 10) {
        capacity = size;
        arr = new T[capacity];
        front_index = 0;
        rear_index = -1;
        count = 0;
    }

    ~QueueTees() {
        delete[] arr;
    }

    // ENQUEUE
    void enqueue(T item) {
        if (count == capacity) {
            std::cout << "Queue is full. Cannot enqueue.\n";
            return;
        }

        rear_index = (rear_index + 1) % capacity;
        arr[rear_index] = item;
        count++;
    }

    // DEQUEUE
    T dequeue() {
        if (count == 0) {
            std::cout << "Queue is empty. Cannot dequeue.\n";
            return T();
        }

        T item = arr[front_index];
        front_index = (front_index + 1) % capacity;
        count--;
        return item;
    }

    // SIZE
    int size() {
        return count;
    }

    // CLEAR
    void clear() {
        front_index = 0;
        rear_index = -1;
        count = 0;
    }
};

