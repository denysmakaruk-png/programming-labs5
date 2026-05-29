#ifndef QUEUE_H
#define QUEUE_H

struct Queue {
    int* array;
    int head;
    int tail;
    int capacity;

    void init(int cap) {
        capacity = cap;
        array = new int[capacity];
        head = 0;
        tail = 0;
    }
    void push(int val) { array[tail++] = val; }
    int pop() { return array[head++]; }
    bool isEmpty() const { return head == tail; }
    void free() { delete[] array; array = nullptr; }
};

#endif