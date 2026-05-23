#include "SharedBus.h"
#include <stdexcept>
#include <cstring>

SharedBus::SharedBus() : data_len_(0), data_ready_(false) {
    memset(buffer_, 0, BUS_BUFFER_SIZE);
    if (pthread_rwlock_init(&rwlock_, nullptr) != 0)
        throw std::runtime_error("Failed to initialise reader-writer lock");
}

SharedBus::~SharedBus() {
    pthread_rwlock_destroy(&rwlock_);
}

// Master write — exclusive write lock
// Simulates DMA-style interrupt-driven transfer: master pushes data into
// shared buffer without slave needing to poll continuously.
void SharedBus::write(const uint8_t* data, size_t len) {
    pthread_rwlock_wrlock(&rwlock_);       // acquire exclusive write lock
    size_t to_copy = (len < BUS_BUFFER_SIZE) ? len : BUS_BUFFER_SIZE;
    memcpy(buffer_, data, to_copy);
    data_len_   = to_copy;
    data_ready_ = true;
    pthread_rwlock_unlock(&rwlock_);       // release write lock
}

// Slave read — shared read lock
// Multiple slaves can read concurrently without blocking each other,
// only blocked when master is actively writing.
size_t SharedBus::read(uint8_t* out, size_t max_len) {
    pthread_rwlock_rdlock(&rwlock_);       // acquire shared read lock
    size_t to_copy = (data_len_ < max_len) ? data_len_ : max_len;
    memcpy(out, buffer_, to_copy);
    pthread_rwlock_unlock(&rwlock_);       // release read lock
    return to_copy;
}
