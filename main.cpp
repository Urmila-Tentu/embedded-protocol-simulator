#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <cstdint>
#include <cstring>
#include "SharedBus.h"
#include "SPI.h"
#include "I2C.h"
#include "UART.h"

// ─── Thread argument structs ──────────────────────────────────────────────────

struct SPIArgs  { SharedBus* bus; bool is_master; };
struct I2CArgs  { SharedBus* bus; bool is_master; uint8_t addr; };
struct UARTArgs { SharedBus* bus; bool is_master; };

// ─── SPI threads ─────────────────────────────────────────────────────────────

void* spi_master_thread(void* arg) {
    SPIArgs* a = (SPIArgs*)arg;
    SPI spi(*a->bus, SPIMode::MODE0, true);
    uint8_t data[] = {0xA1, 0xB2, 0xC3, 0xD4};
    spi.send(data, sizeof(data));
    return nullptr;
}

void* spi_slave_thread(void* arg) {
    SPIArgs* a = (SPIArgs*)arg;
    usleep(50000);   // wait briefly for master to write (interrupt-driven simulation)
    SPI spi(*a->bus, SPIMode::MODE0, false);
    uint8_t buf[64] = {};
    spi.receive(buf, sizeof(buf));
    return nullptr;
}

// ─── I2C threads ─────────────────────────────────────────────────────────────

void* i2c_master_thread(void* arg) {
    I2CArgs* a = (I2CArgs*)arg;
    I2C i2c(*a->bus, a->addr, true);
    // 0xFF will trigger NACK to demonstrate arbitration logic
    uint8_t data[] = {0x10, 0x20, 0xFF, 0x30};
    i2c.send(data, sizeof(data));
    return nullptr;
}

void* i2c_slave_thread(void* arg) {
    I2CArgs* a = (I2CArgs*)arg;
    usleep(50000);
    I2C i2c(*a->bus, a->addr, false);
    uint8_t buf[64] = {};
    i2c.receive(buf, sizeof(buf));
    return nullptr;
}

// ─── UART threads ─────────────────────────────────────────────────────────────

void* uart_master_thread(void* arg) {
    UARTArgs* a = (UARTArgs*)arg;
    UART uart(*a->bus, 115200, true);
    const char* msg = "Hello UART";
    uart.send(reinterpret_cast<const uint8_t*>(msg), strlen(msg));
    return nullptr;
}

void* uart_slave_thread(void* arg) {
    UARTArgs* a = (UARTArgs*)arg;
    usleep(50000);
    UART uart(*a->bus, 115200, false);
    uint8_t buf[64] = {};
    uart.receive(buf, sizeof(buf));
    std::cout << "[UART Slave] Decoded message: " << (char*)buf << "\n";
    return nullptr;
}

// ─── Run one protocol with concurrent master+slave threads ────────────────────

template<typename MasterFn, typename SlaveFn, typename Args>
void runProtocol(const std::string& label, MasterFn mfn, SlaveFn sfn, Args& args) {
    std::cout << "\n══════════════════════════════════════\n";
    std::cout << "  Protocol: " << label << "\n";
    std::cout << "══════════════════════════════════════\n";

    pthread_t master_tid, slave_tid;
    pthread_create(&slave_tid,  nullptr, sfn, &args);
    pthread_create(&master_tid, nullptr, mfn, &args);
    pthread_join(master_tid, nullptr);
    pthread_join(slave_tid,  nullptr);
}

// ─── Main ─────────────────────────────────────────────────────────────────────

int main() {
    std::cout << "Embedded Peripheral Communication Simulator\n";
    std::cout << "Protocols: SPI | I2C | UART  |  Shared-memory IPC + pthread_rwlock_t\n";

    // Each protocol gets its own shared bus (independent shared memory region)
    SharedBus spi_bus, i2c_bus, uart_bus;

    SPIArgs  spi_args  { &spi_bus,  false };
    I2CArgs  i2c_args  { &i2c_bus,  false, 0x48 };
    UARTArgs uart_args { &uart_bus, false };

    runProtocol("SPI",  spi_master_thread,  spi_slave_thread,  spi_args);
    runProtocol("I2C",  i2c_master_thread,  i2c_slave_thread,  i2c_args);
    runProtocol("UART", uart_master_thread, uart_slave_thread, uart_args);

    std::cout << "\nAll protocol simulations complete.\n";
    return 0;
}
