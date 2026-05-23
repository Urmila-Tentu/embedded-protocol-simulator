#include "SPI.h"
#include <iostream>
#include <sstream>

SPI::SPI(SharedBus& bus, SPIMode mode, bool is_master)
    : bus_(bus), mode_(mode), is_master_(is_master) {}

std::string SPI::modeString() const {
    switch (mode_) {
        case SPIMode::MODE0: return "MODE0 (CPOL=0, CPHA=0)";
        case SPIMode::MODE1: return "MODE1 (CPOL=0, CPHA=1)";
        case SPIMode::MODE2: return "MODE2 (CPOL=1, CPHA=0)";
        case SPIMode::MODE3: return "MODE3 (CPOL=1, CPHA=1)";
    }
    return "UNKNOWN";
}

// Master-slave handshake: Chip Select (CS) asserted low by master
bool SPI::handshake() {
    std::cout << "[SPI] Handshake — CS asserted (active LOW), clock mode: "
              << modeString() << "\n";
    return true;
}

// Master sends data into shared bus (full-duplex simulation)
bool SPI::send(const uint8_t* data, size_t len) {
    if (!is_master_) {
        std::cerr << "[SPI] Only master can initiate send\n";
        return false;
    }
    std::cout << "[SPI Master] Sending " << len << " byte(s) via "
              << modeString() << " — CS LOW, clock toggling\n";
    bus_.write(data, len);
    std::cout << "[SPI Master] Transfer complete — CS HIGH\n";
    return true;
}

// Slave receives from shared bus
bool SPI::receive(uint8_t* buf, size_t len) {
    if (is_master_) {
        std::cerr << "[SPI] Slave receive called on master instance\n";
        return false;
    }
    if (!bus_.isDataReady()) {
        std::cout << "[SPI Slave] No data on bus yet\n";
        return false;
    }
    size_t got = bus_.read(buf, len);
    std::cout << "[SPI Slave] Received " << got << " byte(s): ";
    for (size_t i = 0; i < got; i++)
        printf("0x%02X ", buf[i]);
    std::cout << "\n";
    bus_.clearReady();
    return true;
}
