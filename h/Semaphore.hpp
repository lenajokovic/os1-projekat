#ifndef OSPROJEKAT_SEMAPHORE_HPP
#define OSPROJEKAT_SEMAPHORE_HPP

#include "../h/list.hpp"

class _thread;

class _sem {
public:
    _sem(unsigned init = 1);
    ~_sem();

    int wait();
    int signal();

private:
    int val;
    List<_thread> blocked;
};

#endif //OSPROJEKAT_SEMAPHORE_HPP
