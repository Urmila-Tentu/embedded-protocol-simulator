# Embedded Peripheral Communication Simulator | C++ | Linux

A software-only simulation of SPI, I2C, and UART embedded communication protocols in C++, running entirely on Linux without any hardware. Master and slave roles run as concurrent POSIX threads communicating through a shared-memory IPC layer protected by POSIX reader-writer locks (`pthread_rwlock_t`).

---

## What This Project Does

In embedded systems, peripherals communicate over serial buses like SPI, I2C, and UART. This project simulates that behaviour in pure software — modelling master-slave handshaking, clock phase modes, ACK/NACK arbitration, and framing logic — using an extensible OOP class hierarchy and thread-safe shared memory.

---

## Architecture

```
┌─────────────────────────────────────────────────┐
│              abstract Protocol base              │
│   send() | receive() | handshake() | name()      │
└───────────┬─────────────┬──────────────┬─────────┘
            │             │              │
          SPI           I2C           UART
   (CPOL/CPHA modes) (ACK/NACK)  (baud/framing)
            │             │              │
            └──────┬──────┘              │
                   │                    │
              SharedBus  ←──────────────┘
         (pthread_rwlock_t)
         master writes exclusively
         slaves read concurrently
```

Each protocol runs master and slave as separate `pthread` threads, communicating through `SharedBus` — a shared memory buffer guarded by a POSIX reader-writer lock.

---

## Features

### OOP Class Hierarchy
- **`Protocol`** — abstract base class with pure virtual `send()`, `receive()`, `handshake()`
- **`SPI`** — concrete derived class; models CPOL/CPHA clock phase modes (MODE0–MODE3), CS assertion
- **`I2C`** — concrete derived class; models START/STOP conditions, 7-bit address frame, ACK/NACK arbitration per byte
- **`UART`** — concrete derived class; models 8N1 framing (start bit + 8 data bits + stop bit), baud rate

### Shared-Memory IPC with Reader-Writer Locks
- `SharedBus` wraps a fixed shared buffer with `pthread_rwlock_t`
- Master acquires **exclusive write lock** to push data (mimics interrupt-driven DMA transfer)
- Slaves acquire **shared read lock** — multiple slaves can read concurrently without blocking each other
- Avoids busy-wait polling: slave thread sleeps and wakes on data-ready flag

### Protocol-Specific Simulation
| Protocol | Handshake | Data Transfer | Error Detection |
|----------|-----------|---------------|-----------------|
| SPI | CS LOW (active) | Full-duplex, clock toggling | Mode mismatch detection |
| I2C | START + address frame + ACK | Byte-by-byte with ACK/NACK | NACK aborts transfer |
| UART | TX HIGH (mark state) | 8N1 framed bytes at set baud | Framing logged per byte |

---

## File Structure

```
embedded-protocol-simulator/
├── Protocol.h       # Abstract base class — pure virtual interface
├── SharedBus.h/.cpp # Shared memory buffer with pthread_rwlock_t
├── SPI.h/.cpp       # SPI: CPOL/CPHA modes, CS handshake, master-slave transfer
├── I2C.h/.cpp       # I2C: START/STOP, address frame, ACK/NACK arbitration
├── UART.h/.cpp      # UART: 8N1 framing, baud rate, TX/RX simulation
├── main.cpp         # Concurrent master+slave pthread demo for all 3 protocols
└── Makefile
```

---

## Build & Run

### Requirements
- Linux
- `g++` with C++17 support
- `make`

### Compile & Run
```bash
make
./simulator
```

### Check for thread safety with Helgrind
```bash
make valgrind
```

### Expected Output
```
══════════════════════════════════════
  Protocol: SPI
══════════════════════════════════════
[SPI] Handshake — CS asserted (active LOW), clock mode: MODE0 (CPOL=0, CPHA=0)
[SPI Master] Sending 4 byte(s) via MODE0 (CPOL=0, CPHA=0) — CS LOW, clock toggling
[SPI Master] Transfer complete — CS HIGH
[SPI Slave] Received 4 byte(s): 0xA1 0xB2 0xC3 0xD4

══════════════════════════════════════
  Protocol: I2C
══════════════════════════════════════
[I2C] START condition — SDA falls while SCL HIGH
[I2C] Address frame: 0x48 | Write bit | Slave ACK received (SDA pulled LOW)
[I2C Master] Sending 4 byte(s):
  Byte[0] = 0x10 → ACK
  Byte[1] = 0x20 → ACK
  Byte[2] = 0xFF → NACK
[I2C] Transfer aborted on NACK — STOP condition

══════════════════════════════════════
  Protocol: UART
══════════════════════════════════════
[UART] Handshake — TX HIGH (mark state), baud rate: 115200 bps, 8N1 framing
[UART Master] Transmitting 10 byte(s)
[UART Slave] Decoded message: Hello UART
```

---

## Key Concepts Demonstrated

- Abstract base class + pure virtual functions (OOP / SOLID open-closed principle)
- `pthread_rwlock_t` — POSIX reader-writer lock for shared memory IPC
- Concurrent POSIX threads (`pthread_create`, `pthread_join`)
- SPI clock phase modes (CPOL/CPHA)
- I2C ACK/NACK arbitration and START/STOP conditions
- UART 8N1 framing simulation
- Interrupt-driven vs polling I/O model (slave wakes on flag, not busy-wait)

---

## Tech Stack

`C++17` · `pthreads` · `pthread_rwlock_t` · `Linux` · `Makefile` · `Valgrind/Helgrind`
