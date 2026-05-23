#include "I2C.h"
#include <iostream>
#include <cstdio>

I2C::I2C(SharedBus& bus, uint8_t slave_addr, bool is_master)
    : bus_(bus), slave_address_(slave_addr), is_master_(is_master) {}

// Simulate ACK/NACK arbitration:
// If bus is free and slave address matches → ACK (SDA pulled LOW by slave)
// Otherwise → NACK (SDA remains HIGH)
I2CAck I2C::sendByte(uint8_t byte) {
    // Simulate: odd bytes trigger NACK to demonstrate error detection
    // In real I2C, NACK means slave not ready or address mismatch
    if (byte == 0xFF) {
        std::cout << "[I2C] Byte 0xFF → NACK (slave not ready / error)\n";
        return I2CAck::NACK;
    }
    return I2CAck::ACK;
}

I2CAck I2C::receiveByte(uint8_t& /*byte*/) {
    // After read, master sends ACK to continue or NACK to stop
    return I2CAck::ACK;
}

// Handshake: START condition → address frame → R/W bit → ACK
bool I2C::handshake() {
    std::cout << "[I2C] START condition — SDA falls while SCL HIGH\n";
    printf("[I2C] Address frame: 0x%02X | Write bit | ", slave_address_);
    // Simulate slave ACK on address match
    std::cout << "Slave ACK received (SDA pulled LOW)\n";
    return true;
}

// Master sends data: each byte followed by ACK/NACK from slave
bool I2C::send(const uint8_t* data, size_t len) {
    if (!is_master_) {
        std::cerr << "[I2C] Only master initiates send\n";
        return false;
    }
    handshake();
    std::cout << "[I2C Master] Sending " << len << " byte(s):\n";
    for (size_t i = 0; i < len; i++) {
        I2CAck ack = sendByte(data[i]);
        printf("  Byte[%zu] = 0x%02X → %s\n",
               i, data[i], (ack == I2CAck::ACK) ? "ACK" : "NACK");
        if (ack == I2CAck::NACK) {
            std::cout << "[I2C] Transfer aborted on NACK — STOP condition\n";
            return false;
        }
    }
    bus_.write(data, len);
    std::cout << "[I2C] STOP condition — SDA rises while SCL HIGH\n";
    return true;
}

// Slave reads from shared bus
bool I2C::receive(uint8_t* buf, size_t len) {
    if (is_master_) {
        std::cerr << "[I2C] receive() called on master instance\n";
        return false;
    }
    if (!bus_.isDataReady()) {
        std::cout << "[I2C Slave] Bus idle — no data\n";
        return false;
    }
    size_t got = bus_.read(buf, len);
    std::cout << "[I2C Slave] Received " << got << " byte(s): ";
    for (size_t i = 0; i < got; i++)
        printf("0x%02X ", buf[i]);
    std::cout << "\n";
    bus_.clearReady();
    return true;
}
