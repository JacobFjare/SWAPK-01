#pragma once
#include <cstddef>
#include <cstdint>
#include <memory_resource>

// resource that inherits from pmr::memory_resource
class StatsResource : public std::pmr::memory_resource
{
public:
    StatsResource(std::pmr::memory_resource *parent = std::pmr::get_default_resource()) : parent_(parent) {}

    void printStats() {} // either use this or write to log file

private:
    std::pmr::memory_resource *parent_;
    int32_t bytesAlloc_{};
    int32_t highWatermarkBytesAlloc_{};

    // to do: add logic so that memory is (de)allocated and change is logged
    void *do_allocate(size_t bytes, size_t align) override;

    void do_deallocate(void *p, size_t bytes, size_t align) override;

    bool do_is_equal(memory_resource const &other) const noexcept override;
};
