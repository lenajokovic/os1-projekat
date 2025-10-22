#include "../h/riscv.hpp"
#include "../h/syscall_cpp.hpp"
#include "../h/Thread.hpp"
#include "../h/Console.hpp"

extern void userMain();

void idle(void*) {
    while(1) {
        Thread::dispatch();
    }
}

void userMainWrapper(void* arg) {
    Semaphore* sem = (Semaphore*) arg;
    userMain();
    sem->signal();
}

int main() {
    Riscv::w_stvec((uint64) Riscv::supervisorTrap);

    thread_t mainThread = _thread::createMain();
    _thread::running = mainThread;

    Thread* idleThread = new Thread(idle, nullptr);
    idleThread->start();

    Semaphore* userSem = new Semaphore(0);
    Thread* userThread = new Thread(userMainWrapper, userSem);
    userThread->start();

    userSem->wait();
    delete userSem;

    return 0;
}

