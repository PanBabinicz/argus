# Argus

[![GitHub tag (with filter)](https://img.shields.io/github/v/tag/PanBabinicz/argus?style=plastic&label=latest)](https://github.com/PanBabinicz/argus/releases/latest)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue?style=plastic)](LICENSE)

<p align="center">
  <img src="assets/argus_logo.svg" alt="Argus logo" width="160">
</p>

> **Argus** is a tiny keylogger built around the [CH32V003](https://www.wch-ic.com/products/CH32V003.html),
> a low-cost 32-bit RISC-V microcontroller. It captures keystrokes and discreetly
> logs them to flash, all from a minimal footprint built on bare-metal firmware
> and a custom PCB.

The name comes from **Argus Panoptes**, the hundred-eyed giant of Greek mythology
whose epithet *Panoptes* means "all-seeing." Set by Hera as an ever-watchful guardian,
he could keep some of his eyes open even while asleep.

![Argus PCB](hardware/screenshots/argus_pcb_front.png)

> [!NOTE]
> **Please bear in mind that the workspace was primarily created for enjoyment
> and educational endeavors.**

## Table of Contents

- [Features](#-features)
- [Status](#-status)
- [Repository Layout](#-repository-layout)
- [Legal & Ethical Notice](#-legal--ethical-notice)
- [References & Acknowledgements](#-references--acknowledgements)
- [License](#license)

## ✨ Features

- Inline USB tap — wires into the cable's physical D+/D− lines, sitting between keyboard and host.
- Captures keystrokes by sniffing the USB data lines and logs them to on-chip flash.
- Runs on a bare-metal [CH32V003](https://www.wch-ic.com/products/CH32V003.html) 32-bit RISC-V MCU clocked by a 24 MHz crystal.
- Powered straight from the USB +5 V rail — no battery needed.
- Replays the captured keystrokes back to the user on a trigger combination (`Ctrl+P` ×3).
- On-board button for reset.
- Tiny two-layer PCB that hides inside a cable or connector shell.

## 🚧 Status

Early work in progress — hardware first revision is done, firmware is in development.

- [x] Hardware v1 — [schematic](hardware/README.md#-schematic), PCB layout, fab-ready Gerbers
- [x] Assembly — solder components onto the [board](hardware/README.md#-assembled-board)
- [x] Setup — toolchain installation, minichlink connect and use
- [x] Bring-up — blinky on PD4, verified on an [oscilloscope](hardware/README.md#-oscilloscope-verification)
- [ ] Fix the minichlink
- [ ] Firmware — USB keystroke capture
- [ ] Logging captured keys to flash
- [ ] Replay on key combination
- [ ] Documentation — build & flash instructions

## 📂 Repository Layout

```
argus/
├── hardware/          # KiCad project, Gerbers, and board renders
│   ├── argus/         # Schematic, PCB layout, and fab-ready gerber/
│   └── screenshots/   # 3D views of the board
├── software/          # CH32V003 firmware
├── CHANGELOG.md
├── LICENSE
└── README.md
```

## ⚠️ Legal & Ethical Notice

Argus is a keylogger built for learning about USB, embedded firmware, and PCB
design. Using it to capture someone's keystrokes without their knowledge and
explicit consent is illegal in most jurisdictions.

- Only use it on hardware you own, or where you have clear written permission.
- Never deploy it against other people's devices or in any unauthorized setting.
- The author takes no responsibility for misuse or any resulting damage.

## 📚 References & Acknowledgements

- [CH32V003 datasheet](https://www.wch-ic.com/downloads/CH32V003DS0_PDF.html) and [reference manual](https://www.wch-ic.com/downloads/CH32V003RM_PDF.html) — WCH.
- [CH32V003 product page](https://www.wch-ic.com/products/CH32V003.html) — WCH.
- [Device Class Definition for HID 1.11](https://www.usb.org/hid) — USB Implementers Forum.
- [ch32fun](https://github.com/cnlohr/ch32fun) — open-source CH32V003 toolchain, headers, and `minichlink` flasher.

## License

Released under the [MIT License](LICENSE). Copyright (c) 2026 km1t4h.
