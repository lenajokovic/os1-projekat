#ifndef OSPROJEKAT_MEMORYALLOCATOR_HPP
#define OSPROJEKAT_MEMORYALLOCATOR_HPP

#include "../lib/hw.h"

class MemoryAllocator {
public:
    static MemoryAllocator& Instance();

    void* mem_alloc(size_t size);
    int mem_free(void* ptr);
    size_t mem_get_free_space();
    size_t mem_get_largest_free_block();

private:
    MemoryAllocator();
    MemoryAllocator(const MemoryAllocator&) = delete;
    MemoryAllocator& operator=(const MemoryAllocator&) = delete;

    struct FreeMemory {
        size_t size;
        FreeMemory* next;
    };

    FreeMemory* head;

    void tryToJoin(FreeMemory* prev, FreeMemory* curr);

};

#endif //OSPROJEKAT_MEMORYALLOCATOR_HPP
