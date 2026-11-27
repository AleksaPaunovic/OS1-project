#include "../h/MemoryAllocator.hpp"

MemoryAllocator& MemoryAllocator::getInstance() {
    static MemoryAllocator instance;
    return instance;
}

//size is in blocks
void* MemoryAllocator::alloc(size_t size) {
    if (size == 0) return nullptr;
    size++; //allocating first block for header
    FreeMemoryBlock *curr = head, *prev = nullptr;
    while (curr != nullptr) {
        if (curr->size >= size) {
            if (curr->size == size) {
                if (prev) {
                    prev->next = curr->next;
                }else {
                    head = curr->next;
                }
            }else {
                FreeMemoryBlock* newBlock = (FreeMemoryBlock*)((uint8*)curr + size * MEM_BLOCK_SIZE);
                if (prev) {
                    prev->next = newBlock;
                }else {
                    head = newBlock;
                }
                newBlock->next = curr->next;
                newBlock->size = curr->size - size;
            }
            //setting size (including one block for header) in header
            *(size_t*)curr = size;

            //moving the pointer from header to a first free block and returning it
            return (void*)((uint8*)curr + MEM_BLOCK_SIZE);
        }
        prev = curr;
        curr = curr->next;
    }

    return nullptr;
}

int MemoryAllocator::free(void *start) {
    if (!start) return -1;

    uint8* header = (uint8*)start - MEM_BLOCK_SIZE;
    if (header < (uint8*)HEAP_START_ADDR || header >= (uint8*)HEAP_END_ADDR) return -1;

    size_t size = *(size_t*)header;
    FreeMemoryBlock* newBlock = (FreeMemoryBlock*)header;
    newBlock->size = size;

    FreeMemoryBlock* curr = head, *prev = nullptr;
    while (curr && curr < newBlock) {
        prev = curr;
        curr = curr->next;
    }

    if (curr) {
        if (curr == newBlock) return -1;
        newBlock->next = curr;
        tryToMerge(newBlock, curr);
    }else {
        newBlock->next = nullptr;
    }

    if (prev) {
        prev->next = newBlock;
        tryToMerge(prev, newBlock);
    }else {
        head = newBlock;
    }

    return 0;
}

MemoryAllocator::MemoryAllocator() {
    //aligning start address to block size
    size_t start = (((size_t)HEAP_START_ADDR + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE) * MEM_BLOCK_SIZE;

    //calculating size in full blocks from start address to end address
    size_t size = ((size_t)HEAP_END_ADDR - start) / MEM_BLOCK_SIZE;

    head = (FreeMemoryBlock*)start;
    head->size = size;
    head->next = nullptr;
}

void MemoryAllocator::tryToMerge(FreeMemoryBlock *curr, FreeMemoryBlock *next) {
    if ((uint8*)curr + curr->size * MEM_BLOCK_SIZE == (uint8*)next) {
        curr->size += next->size;
        curr->next = next->next;
    }
}

