#pragma once
#include "Protocol.h"
#include "SharedBus.h"
#include <cstdint>

// I2C ACK/NACK result for each byte transfer
enum class I2CAck {
    ACK,   // Slave acknowledged — transfer successful
    NACK   // No acknowledgement — slave busy or address mismatch
};

class I2C : public Protocol {
private:
    SharedBus& bus_;
    uint8_t    slave_address_;   // 7-bit slave address
    bool       is_master_;

    // Simulate ACK/NACK arbitration logic
    I2CAck sendByte(uint8_t byte);
    I2CAck receiveByte(uint8_t& byte);

public:
    I2C(SharedBus& bus, uint8_t slave_addr, bool is_master = true);

    bool send(const uint8_t* data, size_t len) override;
    bool receive(uint8_t* buf, size_t len) override;
    bool handshake() override;   // START condition + address frame + ACK
    std::string name() const override { return "I2C"; }

    uint8_t slaveAddress() const { return slave_address_; }
};
