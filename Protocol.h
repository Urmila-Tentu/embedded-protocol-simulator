#pragma once
#include <cstdint>
#include <string>

// Abstract base class for all communication protocols
// Derived classes must implement send(), receive(), and handshake()
class Protocol {
public:
    virtual ~Protocol() = default;

    // Pure virtual: send data from master to slave
    virtual bool send(const uint8_t* data, size_t len) = 0;

    // Pure virtual: receive data into buffer
    virtual bool receive(uint8_t* buf, size_t len) = 0;

    // Pure virtual: perform master-slave handshake
    virtual bool handshake() = 0;

    // Common utility: protocol name for logging
    virtual std::string name() const = 0;
};
