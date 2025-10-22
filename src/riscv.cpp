#include "../h/riscv.hpp"
#include "../h/syscall_c.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/Thread.hpp"
#include "../h/Semaphore.hpp"
#include "../h/Scheduler.hpp"
#include "../h/Console.hpp"

#include "../h/print.hpp"

void Riscv::popSppSpie()
{
    __asm__ volatile ("csrw sepc, ra");
    __asm__ volatile ("sret");
}

void Riscv::handleSupervisorTrap() {
    volatile uint64 scause = Riscv::r_scause();
    volatile uint64 sepc = Riscv::r_sepc();
    volatile uint64 sstatus = Riscv::r_sstatus();

    if (scause == USER_ECALL || scause == SYSTEM_ECALL) {
        uint64 code = Riscv::r_user_reg(A0);
        sepc += 4;

        switch (code) {
            case MEM_ALLOC: {
                size_t blockSize = Riscv::r_user_reg(A1);
                void* addr = MemoryAllocator::Instance().mem_alloc(blockSize);
                Riscv::w_user_reg(A0, (uint64) addr);
                break;
            }
            case MEM_FREE: {
                uint64 addr = Riscv::r_user_reg(A1);
                int ret = MemoryAllocator::Instance().mem_free((void*) addr);
                Riscv::w_user_reg(A0, ret);
                break;
            }
            case MEM_GET_FREE_SPACE: {
                size_t size = MemoryAllocator::Instance().mem_get_free_space();
                Riscv::w_user_reg(A0, size);
                break;
            }
            case MEM_GET_LARGEST_FREE_BLOCK: {
                size_t size = MemoryAllocator::Instance().mem_get_largest_free_block();
                Riscv::w_user_reg(A0, size);
                break;
            }
            case THREAD_CREATE: {
                uint64 handle = Riscv::r_user_reg(A1);
                uint64 start_routine = Riscv::r_user_reg(A2);
                uint64 arg = Riscv::r_user_reg(A3);
                uint64 stack_space = Riscv::r_user_reg(A4);

                if ((thread_t*) handle == nullptr || (thread_body_t) start_routine == nullptr || (void*) stack_space == nullptr) {
                    Riscv::w_user_reg(A0, -1);
                }
                else {
                    thread_t thread = new _thread((thread_body_t) start_routine, (void*) arg, (void*) stack_space);
                    thread_t* t_handle = (thread_t*) handle;
                    *t_handle = thread;
                    Riscv::w_user_reg(A0, 0);
                }
                break;
            }
            case THREAD_EXIT: {
                int ret = _thread::exit();
                Riscv::w_user_reg(A0, ret);
                break;
            }
            case THREAD_DISPATCH: {
                _thread::dispatch();
                break;
            }
            case SEM_OPEN: {
                uint64 handle = Riscv::r_user_reg(A1);
                uint64 init = Riscv::r_user_reg(A2);

                if ((sem_t*) handle == nullptr) {
                    Riscv::w_user_reg(A0, -1);
                }
                else {
                    sem_t sem = new _sem((int) init);
                    sem_t* s_handle = (sem_t*) handle;
                    *s_handle = sem;
                    Riscv::w_user_reg(A0, 0);
                }
                break;
            }
            case SEM_CLOSE: {
                uint64 handle = Riscv::r_user_reg(A1);

                if ((sem_t) handle == nullptr) {
                    Riscv::w_user_reg(A0, -1);
                }
                else {
                    sem_t s_handle = (sem_t) handle;
                    delete s_handle;
                    Riscv::w_user_reg(A0, 0);
                }
                break;
            }
            case SEM_WAIT: {
                uint64 handle = Riscv::r_user_reg(A1);

                if ((sem_t) handle == nullptr) {
                    Riscv::w_user_reg(A0, -1);
                }
                else {
                    sem_t s_handle = (sem_t) handle;
                    int ret = s_handle->wait();
                    Riscv::w_user_reg(A0, ret);
                }
                break;
            }
            case SEM_SIGNAL: {
                uint64 handle = Riscv::r_user_reg(A1);

                if ((sem_t) handle == nullptr) {
                    Riscv::w_user_reg(A0, -1);
                }
                else {
                    sem_t s_handle = (sem_t) handle;
                    int ret = s_handle->signal();
                    Riscv::w_user_reg(A0, ret);
                }
                break;
            }
            case TIME_SLEEP: {
                uint64 period = Riscv::r_user_reg(A1);
                Scheduler::Instance().putSleeping(_thread::running, period);
                _thread::dispatch();
                Riscv::w_user_reg(A0, 0);
                break;
            }
            case GETC: {
                char c = _console::Instance()._getc();
                //char c = __getc();
                Riscv::w_user_reg(A0, c);
                break;
            }
            case PUTC: {
                char c = Riscv::r_user_reg(A1);
                _console::Instance()._putc(c);
                //__putc(c);
                break;
            }
        }
    }
    else if (scause == TIMER_INTERRUPT) {
        mc_sip(SIP_SSIE);
        _thread::time++;
        Scheduler::Instance().updateSleeping();
        if (_thread::time >= DEFAULT_TIME_SLICE) {
            _thread::time = 0;
            _thread::dispatch();
        }
    }
    else if (scause == CONSOLE_INTERRUPT) {
        int irq = plic_claim();
        if (irq == 10) {
            _console::Instance().handler();
            //console_handler();
            plic_complete(irq);
        }
    }
    else {
        //force quit
        printInteger(scause);
        uint32 val = 0x5555;
        uint64 addr = 0x100000;
        __asm__ volatile("sw %[val], 0(%[addr])" : : [val] "r" (val), [addr] "r" (addr));
    }

    w_sepc(sepc);
    w_sstatus(sstatus);
}