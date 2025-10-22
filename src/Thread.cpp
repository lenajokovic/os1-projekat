#include "../h/Thread.hpp"
#include "../h/Scheduler.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/riscv.hpp"

thread_t _thread::running = nullptr;
time_t _thread::time = 0;

_thread::_thread(thread_body_t start_routine, void *arg, void *stack_space)
: start_routine(start_routine), arg(arg), stack(stack_space) {
    context.sp = (uint64) stack_space + DEFAULT_STACK_SIZE;
    context.ra = (uint64) wrapper;
    Scheduler::Instance().putReady(this);
}

_thread::_thread() {}

_thread::~_thread() {
    if (stack) {
        MemoryAllocator::Instance().mem_free(stack);
    }
}

thread_t _thread::createMain() {
    thread_t mainThread = (thread_t) MemoryAllocator::Instance().mem_alloc(sizeof(_thread));
    return mainThread;
}

void _thread::wrapper() {
    Riscv::popSppSpie();
    running->start_routine(running->arg);
    thread_exit();
}
int _thread::exit() {
    running->finished = true;
    dispatch();
    return 0;
}

void _thread::dispatch() {
    thread_t old = running;
    if (!old->finished && !old->waiting) {
        Scheduler::Instance().putReady(old);
    }
    running = Scheduler::Instance().getReady();
    contextSwitch(&old->context, &running->context);
}

