#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

struct DynamicIntArray {
    int* data;
    int capacity;
    int size;

    void init(int cap = 4) {
        capacity = cap;
        size = 0;
        data = new int[capacity];
    }

    void push_back(int val) {
        if (size >= capacity) {
            capacity *= 2;
            int* newData = new int[capacity];
            for (int i = 0; i < size; ++i) newData[i] = data[i];
            delete[] data;
            data = newData;
        }
        data[size++] = val;
    }

    void clear() { size = 0; }
    void free() { delete[] data; data = nullptr; capacity = 0; size = 0; }
};

inline unsigned int pseudo_rand() {
    static unsigned int seed = 123456789;
    seed = seed * 1103515245 + 12345;
    return (seed / 65536) % 32768;
}

#endif