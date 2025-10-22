#ifndef OSPROJEKAT_BUFFER_HPP
#define OSPROJEKAT_BUFFER_HPP

#include "../h/Semaphore.hpp"

class _buffer {
public:
    _buffer(int cap = 1024);
    ~_buffer();

    int getCapacity() { return capacity; };
    int getHead() { return head; };
    int getTail() { return tail; };

    int size();

    void put(char c);
    char get();

private:
    int capacity;
    char* buffer;
    int head, tail;

    _sem* spaceAvailable;
    _sem* itemAvailable;
    _sem* mutexHead;
    _sem* mutexTail;
};

#endif //OSPROJEKAT_BUFFER_HPP
