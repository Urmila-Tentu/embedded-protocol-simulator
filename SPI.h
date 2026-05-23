#pragma once
#include "Protocol.h"
#include "SharedBus.h"

// CPOL: Clock Polarity — idle state of clock line
// CPHA: Clock Phase    — when data is sampled
enum class SPIMode {
    MODE0,  // CPOL=0, CPHA=0 — idle low, sample on rising edge
    MODE1,  // CPOL=0, CPHA=1 — idle low, sample on falling edge
    MODE2,  // CPOL=1, CPHA=0 — idle high, sample on falling edge
    MODE3   // CPOL=1, CPHA=1 — idle high, sample on rising edge
};

class SPI : public Protocol {
private:
    SharedBus& bus_;
    SPIMode    mode_;
    bool       is_master_;

public:
    SPI(SharedBus& bus, SPIMode mode = SPIMode::MODE0, bool is_master = true);

    bool send(const uint8_t* data, size_t len) override;
    bool receive(uint8_t* buf, size_t len) override;
    bool handshake() override;
    std::string name() const override { return "SPI"; }

    SPIMode getMode() const { return mode_; }
    std::string modeString() const;
};
