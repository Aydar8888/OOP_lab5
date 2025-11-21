#include "../include/custom_memory_resource.h"
#include <stdexcept>
#include <new>

CustomMemoryResource::CustomMemoryResource(size_t total_size)
    : buffer_size(total_size), buffer(new char[total_size])
{
    blocks[buffer] = { buffer_size, true };
}

CustomMemoryResource::~CustomMemoryResource() {
    delete[] buffer;
}

void* CustomMemoryResource::do_allocate(size_t bytes, size_t alignment) {
    for (auto it = blocks.begin(); it != blocks.end(); ++it) {
        Block& block = it->second;

        if (block.free && block.size >= bytes) {
            char* ptr = it->first;

            if (block.size > bytes) {
                blocks[ptr + bytes] = { block.size - bytes, true };
            }

            block.size = bytes;
            block.free = false;
            return ptr;
        }
    }

    throw std::bad_alloc();
}

void CustomMemoryResource::do_deallocate(void* p, size_t bytes, size_t alignment) {
    auto it = blocks.find(static_cast<char*>(p));

    if (it == blocks.end()) {
        throw std::runtime_error("Попытка освободить неизвестный блок");
    }

    it->second.free = true;
}

bool CustomMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}


