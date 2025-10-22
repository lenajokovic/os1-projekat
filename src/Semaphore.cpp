#include "../h/Semaphore.hpp"
#include "../h/Thread.hpp"
#include "../h/Scheduler.hpp"

_sem::_sem(unsigned int init) : val(init) {}

_sem::~_sem() {
    thread_t thread = blocked.removeFirst();
    while (thread) {
        thread->interrupted = true;
        thread->waiting = false;
        Scheduler::Instance().putReady(thread);
        thread = blocked.removeFirst();
    }
}

int _sem::wait() {
    if (--val < 0) {
        _thread::running->waiting = true;
        blocked.addLast(_thread::running);
        _thread::dispatch();
    }
    if (_thread::running->interrupted) return -1;
    else return 0;
}

int _sem::signal() {
    if (val++ < 0) {
        thread_t thread = blocked.removeFirst();
        thread->waiting = false;
        Scheduler::Instance().putReady(thread);
    }
    return 0;
}
