#ifndef OSPROJEKAT_THREAD_HPP
#define OSPROJEKAT_THREAD_HPP

#include "../lib/hw.h"
#include "../h/syscall_c.hpp"

class _thread {
public:
    static thread_t running;
    static time_t time;

    _thread (thread_body_t start_routine, void* arg, void* stack_space);
    _thread();
    ~_thread();

    bool finished = false;
    bool waiting = false;
    bool interrupted = false;

    static thread_t createMain();

    static int exit();
    static void dispatch();

private:
    thread_body_t start_routine = nullptr;
    void* arg = nullptr;
    void* stack = nullptr;

    struct Context {
        uint64 sp;
        uint64 ra;
    };
    Context context;

    static void wrapper();

    static void contextSwitch(Context* oldContext, Context* runningContext);
};

#endif //OSPROJEKAT_THREAD_HPP
