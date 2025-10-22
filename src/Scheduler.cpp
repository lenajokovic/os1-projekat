#include "../h/Scheduler.hpp"

Scheduler& Scheduler::Instance() {
    static Scheduler instance;
    return instance;
}

Scheduler::Scheduler() {}

void Scheduler::putReady(thread_t thread) {
    readyElem* elem = new readyElem(thread, nullptr);
    if (readyTail) {
        readyTail->next = elem;
        readyTail = elem;
    }
    else {
        readyHead = readyTail = elem;
    }
}

thread_t Scheduler::getReady() {
    if (!readyHead) return nullptr;

    readyElem* elem = readyHead;
    readyHead = readyHead->next;
    if (!readyHead) readyTail = nullptr;

    thread_t thread = elem->data;
    delete elem;
    return thread;
}

void Scheduler::putSleeping(thread_t thread, time_t time) {
    thread->waiting = true;
    sleepingElem* elem = new sleepingElem(thread, time, nullptr);
    sleepingElem* prev = nullptr;
    sleepingElem* curr = sleepingHead;

    while (curr && curr->time <= elem->time) {
        elem->time -= curr->time;
        prev = curr;
        curr = curr->next;
    }

    if (prev) prev->next = elem;
    else sleepingHead = elem;
    elem->next = curr;

    if (curr) curr->time -= elem->time;
}

void Scheduler::updateSleeping() {
    if (!sleepingHead) return;

    if (sleepingHead->time > 0) {
        sleepingHead->time--;
    }

    while (sleepingHead && sleepingHead->time == 0) {
        sleepingElem* elem = sleepingHead;
        sleepingHead = sleepingHead->next;
        thread_t thread = elem->data;
        delete elem;

        thread->waiting = false;
        putReady(thread);
    }
}

