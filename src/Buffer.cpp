#include "../h/Buffer.hpp"

_buffer::_buffer(int cap) {
    capacity = cap > 0 ? cap : 1024;
    buffer = new char[capacity];
    head = tail = 0;
    spaceAvailable = new _sem(capacity);
    itemAvailable = new _sem(0);
    mutexHead = new _sem(1);
    mutexTail = new _sem(1);
}

_buffer::~_buffer() {
    delete mutexTail;
    mutexTail = nullptr;
    delete mutexHead;
    mutexHead = nullptr;
    delete itemAvailable;
    itemAvailable = nullptr;
    delete spaceAvailable;
    spaceAvailable = nullptr;
    delete[] buffer;
    buffer = nullptr;
}

int _buffer::size() {
    int n;
    mutexHead->wait();
    mutexTail->wait();

    if (tail >= head) n = tail - head;
    else n = capacity - (head - tail);

    mutexTail->signal();
    mutexHead->signal();
    return n;
}

void _buffer::put(char c) {
    spaceAvailable->wait();

    mutexTail->wait();
    buffer[tail] = c;
    tail = (tail + 1) % capacity;
    mutexTail->signal();

    itemAvailable->signal();
}

char _buffer::get() {
    itemAvailable->wait();

    mutexHead->wait();
    char c = buffer[head];
    head = (head + 1) % capacity;
    mutexHead->signal();

    spaceAvailable->signal();
    return c;
}