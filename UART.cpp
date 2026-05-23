#include "UART.h"
#include <iostream>
#include <cstdio>

UART::UART(SharedBus& bus, uint32_t baud_rate, bool is_master)
    : bus_(bus), baud_rate_(baud_rate), is_master_(is_master) {}

// Simulate UART framing: [START bit][8 data bits][STOP bit]
bool UART::frameAndSend(uint8_t byte) {
    printf("[UART] Frame: START | 0x%02X | STOP  (baud=%u)\n", byte, baud_rate_);
    return true;
}

bool UART::receiveAndUnframe(uint8_t& /*byte*/) {
    // Unframing: strip start/stop bits, extract data bits
    return true;
}

// Handshake: TX line goes HIGH (mark state), RX ready signal
bool UART::handshake() {
    std::cout << "[UART] Handshake — TX HIGH (mark state), baud rate: "
              << baud_rate_ << " bps, 8N1 framing\n";
    return true;
}

bool UART::send(const uint8_t* data, size_t len) {
    handshake();
    std::cout << "[UART Master] Transmitting " << len << " byte(s):\n";
    for (size_t i = 0; i < len; i++)
        frameAndSend(data[i]);
    bus_.write(data, len);
    std::cout << "[UART] Transmission complete\n";
    return true;
}

bool UART::receive(uint8_t* buf, size_t len) {
    if (!bus_.isDataReady()) {
        std::cout << "[UART Slave] RX line idle — no data\n";
        return false;
    }
    size_t got = bus_.read(buf, len);
    std::cout << "[UART Slave] Received " << got << " byte(s): ";
    for (size_t i = 0; i < got; i++)
        printf("0x%02X ", buf[i]);
    std::cout << "\n";
    bus_.clearReady();
    return true;
}
