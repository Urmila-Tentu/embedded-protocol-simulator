#pragma once
#include <pthread.h>
#include <cstdint>
#include <cstring>
#include <stdexcept>

constexpr size_t BUS_BUFFER_SIZE = 256;

// Shared memory buffer protected by a POSIX reader-writer lock (pthread_rwlock_t)
// Multiple readers (slaves reading) can access concurrently;
// only one writer (master sending) holds exclusive access.
// This mimics interrupt-driven DMA-style transfers over polling.
class SharedBus {
private:
    uint8_t         buffer_[BUS_BUFFER_SIZE];
    size_t          data_len_;
    bool            data_ready_;
    pthread_rwlock_t rwlock_;

public:
    SharedBus();
    ~SharedBus();

    // Master writes — exclusive write lock
    void write(const uint8_t* data, size_t len);

    // Slave reads — shared read lock (non-blocking for other readers)
    size_t read(uint8_t* out, size_t max_len);

    bool isDataReady() const { return data_ready_; }
    void clearReady()        { data_ready_ = false; }
};
