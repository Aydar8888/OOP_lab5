#ifndef CUSTOM_MEMORY_RESOURCE_H
#define CUSTOM_MEMORY_RESOURCE_H

#include <cstddef>
#include <memory_resource>
#include <map>

class CustomMemoryResource : public std::pmr::memory_resource {

public:
    explicit CustomMemoryResource(size_t total_size);
    ~CustomMemoryResource();

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* p, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

private:
    struct Block {
        size_t size;
        bool free;
    };

    char* buffer;
    size_t buffer_size;
    std::map<char*, Block> blocks;
};

#endif 
