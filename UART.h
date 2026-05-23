#pragma once
#include "Protocol.h"
#include "SharedBus.h"

class UART : public Protocol {
private:
    SharedBus& bus_;
    uint32_t   baud_rate_;   // e.g. 9600, 115200
    bool       is_master_;

    // Simulate framing: start bit + 8 data bits + stop bit
    bool frameAndSend(uint8_t byte);
    bool receiveAndUnframe(uint8_t& byte);

public:
    UART(SharedBus& bus, uint32_t baud_rate = 115200, bool is_master = true);

    bool send(const uint8_t* data, size_t len) override;
    bool receive(uint8_t* buf, size_t len) override;
    bool handshake() override;   // TX/RX line ready signal exchange
    std::string name() const override { return "UART"; }

    uint32_t baudRate() const { return baud_rate_; }
};
