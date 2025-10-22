#include "../h/MemoryAllocator.hpp"

MemoryAllocator& MemoryAllocator::Instance() {
    static MemoryAllocator instance;
    return instance;
}

MemoryAllocator::MemoryAllocator() {
    size_t memStart = ((size_t) HEAP_START_ADDR + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE * MEM_BLOCK_SIZE;
    size_t memEnd = (size_t) HEAP_END_ADDR / MEM_BLOCK_SIZE * MEM_BLOCK_SIZE;

    head = (FreeMemory*) memStart;
    head->size = memEnd - memStart;
    head->next = nullptr;
}

void* MemoryAllocator::mem_alloc(size_t size) {
    FreeMemory* prev = nullptr;
    FreeMemory* curr = head;
    size = (size + 1) * MEM_BLOCK_SIZE;

    while (curr) {
        if (curr->size >= size) {

            if (curr->size - size >= MEM_BLOCK_SIZE) {
                FreeMemory* leftover = (FreeMemory*) ((size_t)curr + size);
                leftover->size = curr->size - size;
                leftover->next = curr->next;
                curr->size = size;

                if (prev) prev->next = leftover;
                else head = leftover;
            }
            else {
                if (prev) prev->next = curr->next;
                else head = curr->next;
            }

            return (void*) ((size_t) curr + MEM_BLOCK_SIZE);
        }

        prev = curr;
        curr = curr->next;
    }

    return nullptr;
}

int MemoryAllocator::mem_free(void* ptr) {
    ptr = (void*) ((size_t) ptr - MEM_BLOCK_SIZE);

    if (ptr < HEAP_START_ADDR || ptr >= HEAP_END_ADDR) return -1;

    FreeMemory* prev = nullptr;
    FreeMemory* curr = head;

    while (curr) {
        if (curr == ptr) return -1;
        if (curr > ptr) break;

        prev = curr;
        curr = curr->next;
    }

    FreeMemory* freed = (FreeMemory*) ptr;

    if (prev) prev->next = freed;
    else head = freed;
    freed->next = curr;

    if (curr) tryToJoin(freed, curr);
    if (prev) tryToJoin(prev, freed);

    return 0;
}

size_t MemoryAllocator::mem_get_free_space() {
    FreeMemory* curr = head;
    size_t size = 0;

    while (curr) {
        size += curr->size - MEM_BLOCK_SIZE;
        curr = curr->next;
    }

    return size;
}

size_t MemoryAllocator::mem_get_largest_free_block() {
    FreeMemory* curr = head;
    size_t size = 0;

    while (curr) {
        if (curr->size - MEM_BLOCK_SIZE > size) size = curr->size - MEM_BLOCK_SIZE;
        curr = curr->next;
    }

    return size;
}

void MemoryAllocator::tryToJoin(FreeMemory* prev, FreeMemory* curr) {
    if ((size_t) prev + prev->size == (size_t) curr) {
        prev->size += curr->size;
        prev->next = curr->next;
    }
}