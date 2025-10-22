#ifndef SCHEDULER_HPP
#define SCHEDULER_HPP

#include "../h/syscall_c.hpp"
#include "../h/Thread.hpp"

class Scheduler {
public:
    static Scheduler& Instance();

    void putReady(thread_t thread);
    thread_t getReady();

    void putSleeping(thread_t thread, time_t time);
    void updateSleeping();

private:
    Scheduler();
    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;

    struct readyElem {
        thread_t data;
        readyElem* next;

        readyElem(thread_t data, readyElem* next) : data(data), next(next) {}
    };
    readyElem* readyHead= nullptr;
    readyElem* readyTail = nullptr;

    struct sleepingElem {
        thread_t data;
        time_t time;
        sleepingElem* next;

        sleepingElem(thread_t data, time_t time, sleepingElem* next) : data(data), time(time), next(next) {}
    };
    sleepingElem* sleepingHead = nullptr;
};

#endif //SCHEDULER_HPP