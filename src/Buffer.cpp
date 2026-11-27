//
// Created by os on 7/25/26.
//

#include "../h/Buffer.hpp"

#include "../h/MemoryAllocator.hpp"

void* Buffer::operator new(size_t size) {
    size_t sizeInBlocks = (size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    return MemoryAllocator::getInstance().alloc(sizeInBlocks);
}

void Buffer::operator delete(void* ptr) {
    MemoryAllocator::getInstance().free(ptr);
}

Buffer::~Buffer() {
    MemoryAllocator::getInstance().free(buffer);
    Sem::closeSemaphore(mutex);
    Sem::closeSemaphore(spaceAvailable);
    Sem::closeSemaphore(itemAvailable);
}

Buffer::Buffer() : head(0), tail(0) {
    size_t sizeInBlocks = (BUFFER_SIZE + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    buffer = (char*)MemoryAllocator::getInstance().alloc(sizeInBlocks);
    Sem::openSemaphore(&itemAvailable, 0);
    Sem::openSemaphore(&spaceAvailable, BUFFER_SIZE);
    Sem::openSemaphore(&mutex, 1);
}

char Buffer::get() {
    Sem::wait(itemAvailable);
    Sem::wait(mutex);
    char ret = buffer[head];
    head = (head + 1) % BUFFER_SIZE;
    Sem::signal(mutex);
    Sem::signal(spaceAvailable);
    return ret;
}

void Buffer::put(char c) {
    Sem::wait(spaceAvailable);
    Sem::wait(mutex);
    buffer[tail] = c;
    tail = (tail + 1) % BUFFER_SIZE;
    Sem::signal(mutex);
    Sem::signal(itemAvailable);
}

void Buffer::tryPut(char c) {
    int nextTail = (tail + 1) % BUFFER_SIZE;
    if (nextTail == head) return;
    buffer[tail] = c;
    tail = nextTail;
    Sem::signal(itemAvailable);
}