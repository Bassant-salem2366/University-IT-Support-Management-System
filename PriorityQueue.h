#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <utility>

template <typename T>
class PriorityQueue {
protected:
    static constexpr int kDefaultCap = 16;

    T* heap;
    int capacity;
    int count;

    int parent(int i) const { return (i - 1) / 2; }
    int leftChild(int i) const { return 2 * i + 1; }
    int rightChild(int i) const { return 2 * i + 2; }

    void resize() {
        int newCap = capacity * 2;
        T* next = new T[newCap];
        for (int i = 0; i < count; i++) {
            next[i] = heap[i];
        }
        delete[] heap;
        heap = next;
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
            if (smallest == index) {
                break;
            }
            std::swap(heap[index], heap[smallest]);
            index = smallest;
        }
    }

public:
    explicit PriorityQueue(int initialCap = kDefaultCap)
        : heap(nullptr),
          capacity(initialCap > 0 ? initialCap : kDefaultCap),
          count(0) {
        heap = new T[capacity];
    }

    PriorityQueue(const PriorityQueue& other)
        : heap(new T[other.capacity]),
          capacity(other.capacity),
          count(other.count) {
        for (int i = 0; i < count; i++) {
            heap[i] = other.heap[i];
        }
    }

    PriorityQueue& operator=(const PriorityQueue& other) {
        if (this == &other) {
            return *this;
        }
        T* next = new T[other.capacity];
        for (int i = 0; i < other.count; i++) {
            next[i] = other.heap[i];
        }
        delete[] heap;
        heap = next;
        capacity = other.capacity;
        count = other.count;
        return *this;
    }

    virtual ~PriorityQueue() {
        delete[] heap;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    void enqueue(const T& item) {
        if (count == capacity) {
            resize();
        }
        heap[count++] = item;
        heapUp(count - 1);
    }

    bool dequeue(T& minItem) {
        if (count == 0) {
            return false;
        }
        minItem = heap[0];
        heap[0] = heap[--count];
        if (count > 0) {
            heapDown(0);
        }
        return true;
    }

    bool peek(T& minItem) const {
        if (count == 0) {
            return false;
        }
        minItem = heap[0];
        return true;
    }

    void clear() { count = 0; }

    virtual void print() const = 0;
};

#endif
