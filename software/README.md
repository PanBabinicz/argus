# Argus Software

Firmware for the Argus keylogger, running bare-metal on the CH32V003 RISC-V MCU.
It sniffs the tapped USB data lines, decodes keystrokes, logs them to flash, and
replays them to the user on a chosen key combination.

## 📖 Overview

_TODO: short description of the firmware and its responsibilities._

## ⚙️ How It Works

The firmware pipeline, end to end:

1. **Capture** — sample the USB D+/D− lines tapped inline on the cable.
2. **Decode** — reconstruct USB HID reports into keystrokes.
3. **Log** — append captured keys to on-chip flash.
4. **Replay** — on the trigger combination (`Ctrl+P` pressed three times), play the stored keys back to the user.

_TODO: fill in the details of each stage._

## 🧰 Toolchain

Initial board bring-up uses [ch32fun](https://github.com/cnlohr/ch32fun) — a minimal
open-source environment (GCC RISC-V toolchain, headers, and the `minichlink` flasher)
for the CH32V003.

## 🔨 Build

_TODO: how to compile the firmware._

## ⚡ Flash

_TODO: how to program the board over single-wire debug (DBG / SWIO pad)._

## 🔧 Configuration

The trigger combination is **`Ctrl+P` pressed three times**.

_TODO: where the trigger combination and flash-layout constants are defined in the source._

## 📦 Memory Constraints

The CH32V003 provides only **16 KB flash** and **2 KB SRAM**, which bounds how
much can be logged and how the capture buffer is sized.

_TODO: notes on flash budget and log capacity._

## 🧪 Testing

Most of the firmware logic is tested on the host, with hardware access hidden behind
thin interfaces (fakes in tests, real drivers on the target).

- **Host unit tests** — pure logic compiled and run on a PC: HID decode, scancode
  mapping, the flash-log ring buffer (backed by a RAM fake), and trigger-combo
  detection.
- **Test vectors** — real USB traffic captured once (logic analyzer / second MCU),
  saved as fixtures, and fed into the decoder so the decode path is tested with real
  data without the chip in the loop.
- **On-target checks** — the parts that can't be faked: USB sampling timing and real
  flash erase/write cycles, verified via SWIO `printf` dumps and keystroke-loopback
  read-back.
- **CI** — host unit tests run on every push.
- **Hardware-in-the-loop (planned)** — a Raspberry Pi set up as a self-hosted CI
  runner, wired to the board (flash via the DBG/SWIO pad, drive/observe USB), to
  run on-target tests automatically on each push.

### 🔄 Pipeline

The pipeline runs on **GitHub Actions**: host unit tests and the build run on
GitHub-hosted runners for every push and pull request, while hardware-in-the-loop
tests run on the self-hosted Raspberry Pi — and only for trusted events, so untrusted
fork PRs never reach the board.

```mermaid
flowchart TD
    A["Push / Pull Request"] --> B["GitHub Actions"]
    B  --> C["GitHub-hosted runner"]
    C  --> C1["Build firmware"]
    C  --> C2["Host unit tests"]
    B  --> D{"Trusted event?"}
    D  --  "no (fork PR)" --> E["Host tests only - skip HIL"]
    D  --  "yes (push / label)" --> F["Self-hosted runner: Raspberry Pi"]
    F  --> F1["Flash board via DBG/SWIO"]
    F1 --> F2["Inject keystrokes over USB"]
    F2 --> F3["Read back flash log and assert"]
    C1 --> G["Status checks"]
    C2 --> G
    F3 --> G
```

_TODO: pick a test framework and fill in the commands._

## 🦀 Rust Port

A secondary goal of this project is to learn embedded Rust by re-implementing the
firmware for the CH32V003 after the initial C bring-up. The plan:

- Bring the board up in C with ch32fun first, to validate the hardware and the
  capture/log/replay pipeline.
- Re-implement incrementally in Rust (`no_std`, bare-metal), porting one stage at a
  time and checking behaviour against the C version.

Useful crates from the [ch32-rs](https://github.com/ch32-rs) ecosystem:

- [`qingke`](https://github.com/ch32-rs/qingke) — low-level access to the QingKe RISC-V core.
- [`qingke-rt`](https://github.com/ch32-rs/qingke) — runtime/startup (vector table, `mtvec`, 1 KB entry alignment).
- [`ch32-hal`](https://github.com/ch32-rs/ch32-hal) — HAL and PAC for the CH32 family, with optional [Embassy](https://embassy.dev/) async support.

_TODO: track porting progress here as each stage moves from C to Rust._

## 📂 Project Layout

_TODO: source tree map once the firmware sources are in place._
