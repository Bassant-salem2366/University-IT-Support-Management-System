#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H
#include <utility>
using namespace std;

template <typename T>
class PriorityQueue {
protected:
    T* heap;
    int capacity;
    int count;

    int parent(int i) const {
        return (i - 1) / 2;
    }

    int leftChild(int i) const {
        return 2 * i + 1;
    }

    int rightChild(int i) const {
        return 2 * i + 2;
    }

    void resize() {
        int newCap = capacity * 2;
        T* newHeap = new T[newCap];
        for (int i = 0; i < count; i++) {
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
        capacity = newCap;
    }

    void heapUp(int index) {
        while (index > 0 && heap[index] < heap[parent(index)]) {
           std::swap(heap[index], heap[parent(index)]);
            index = parent(index);
        }
    }

    void heapDown(int index) {
        while (true) {
            int smallest = index;
            int left = leftChild(index);
            int right = rightChild(index);
            if (left < count && heap[left] < heap[smallest]) {
                smallest = left;
            }
            if (right < count && heap[right] < heap[smallest]) {
                smallest = right;
            }
            if (smallest != index) {
                std::swap(heap[index], heap[smallest]);
                index = smallest;
            } else {
                break;
            }
        }
    }

public:
    PriorityQueue(int initialCap = 16) : capacity(initialCap), count(0) {
        if (capacity <= 0) capacity = 16;
        heap = new T[capacity];
    }

    PriorityQueue(const PriorityQueue& other)
        : capacity(other.capacity), count(other.count) {
        heap = new T[capacity];
        for (int i = 0; i < count; i++) {
            heap[i] = other.heap[i];
        }
    }

    PriorityQueue& operator=(const PriorityQueue& other) {
        if (this != &other) {
            delete[] heap;
            capacity = other.capacity;
            count = other.count;
            heap = new T[capacity];
            for (int i = 0; i < count; i++) {
                heap[i] = other.heap[i];
            }
        }
        return *this;
    }

    virtual ~PriorityQueue() {
        delete[] heap;
    }

    bool isEmpty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }

    void enqueue(const T& item) {
        if (count == capacity) {
            resize();
        }
        heap[count] = item;
        count++;
        heapUp(count - 1);
    }

    bool dequeue(T& minItem) {
        if (isEmpty()) {
            return false;
        }
        minItem = heap[0];
        heap[0] = heap[count - 1];
        count--;
        if (!isEmpty()) {
            heapDown(0);
        }
        return true;
    }

    bool peek(T& minItem) const {
        if (isEmpty()) {
            return false;
        }
        minItem = heap[0];
        return true;
    }

    void clear() {
        count = 0;
    }

    virtual void print() const = 0;
};

#endif