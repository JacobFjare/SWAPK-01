#pragma once
#include <cstddef>
#include <cstdint>
#include <memory_resource>
#include <fstream>
#include <iostream>

// resource that inherits from pmr::memory_resource
class StatsResource : public std::pmr::memory_resource
{
public:
    StatsResource(std::ostream &log_stream) : parent_(std::pmr::get_default_resource()), log_stream_(log_stream) {}

private:
    std::pmr::memory_resource *parent_;
    int32_t bytesAlloc_{};
    int32_t highWatermarkBytesAlloc_{};
    std::ostream &log_stream_; // to write to log file

    // allocate memory
    void *do_allocate(size_t bytes, size_t align) override
    {
        bytesAlloc_ += bytes;

        if (bytesAlloc_ > highWatermarkBytesAlloc_)
        {
            highWatermarkBytesAlloc_ = bytesAlloc_;
        }

        // write to log file
        log_stream_ << bytes << " bytes allocated.\n";
        log_stream_ << "High watermark is: " << highWatermarkBytesAlloc_ << " bytes.\n";

        return parent_->allocate(bytes, align);
    }

    void do_deallocate(void *p, size_t bytes, size_t align) override
    {
        bytesAlloc_ -= bytes;

        // write to log file
        log_stream_ << bytes << " bytes de-allocated.\n";

        return parent_->deallocate(p, bytes, align);
    }

    // compare equality with another memory resource
    bool do_is_equal(memory_resource const &other) const noexcept override
    {
        return this == &other; // used by move assignment of snake list
    }
};
