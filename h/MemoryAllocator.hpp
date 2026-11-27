#ifndef PROJECT_BASE_MEMORYALLOCATOR_HPP
#define PROJECT_BASE_MEMORYALLOCATOR_HPP

#include "../lib/hw.h"

class MemoryAllocator {
public:
    static MemoryAllocator& getInstance();
    MemoryAllocator(const MemoryAllocator&) = delete;
    MemoryAllocator& operator=(const MemoryAllocator&) = delete;

    void* alloc(size_t size);
    int free(void* start);

private:
    struct FreeMemoryBlock {
        size_t size;    //size is in blocks
        FreeMemoryBlock *next;
    };

    MemoryAllocator();

    static void tryToMerge(FreeMemoryBlock* curr, FreeMemoryBlock* next);

    FreeMemoryBlock *head;
};


#endif //PROJECT_BASE_MEMORYALLOCATOR_HPP
