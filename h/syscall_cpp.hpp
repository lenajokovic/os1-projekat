#ifndef OSPROJEKAT_SYSCALL_CPP_HPP
#define OSPROJEKAT_SYSCALL_CPP_HPP

#include "../h/syscall_c.hpp"

void* operator new (size_t size);
void operator delete (void* ptr);

class Thread {
public:
    Thread (thread_body_t body, void* arg);
    virtual ~Thread ();

    int start ();
    static void dispatch ();
    static int sleep (time_t period);

protected:
    Thread ();
    virtual void run () {}

private:
    thread_t myHandle;
    thread_body_t body;
    void* arg;

    static void runWrapper(void* arg);
};

class Semaphore {
public:
    Semaphore (unsigned init = 1);
    virtual ~Semaphore ();

    int wait ();
    int signal ();
private:
    sem_t myHandle;
};

class PeriodicThread : public Thread {
public:
    virtual ~PeriodicThread() override;
    void terminate ();

protected:
    PeriodicThread (time_t period);
    virtual void periodicActivation () {}
    virtual void run() override;

private:
    time_t period;
    bool running = true;
};

class Console {
public:
    static char getc ();
    static void putc (char c);
};

#endif //OSPROJEKAT_SYSCALL_CPP_HPP
