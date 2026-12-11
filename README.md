# BioSec-LAN: Bio-Inspired DHCP Immune System

A deterministic, offline educational simulation for the Programming for CS course. The engine models DHCP LAN message flow and defense decisions using only C++17 standard-library headers in `core/`. The Qt 6 Widgets application presents the simulator as a small network operations dashboard.

## Build

Requirements: CMake 3.16+, a C++17 compiler, and Qt 6 Widgets (6.2+).

```sh
cmake -S . -B build
cmake --build build --config Release
```

For a manual Windows build, set `Qt6_DIR` to the directory containing `Qt6Config.cmake` (for example `E:/Qt/6.12.1/mingw_64/lib/cmake/Qt6`) and use the matching compiler. CMake runs `windeployqt` after building and places the Qt libraries and platform plugin next to `BioSec-LAN.exe`. Run `build/BioSec-LAN` (or `build/Release/BioSec-LAN.exe` with a multi-configuration generator). No network adapter, internet connection, privileged access, or packet-capture library is used.


### Ready-to-run Windows download

Download the latest **BioSec-LAN for Windows** package from the repository's **Releases** page, or download the repository ZIP. Extract the archive and double-click `Run-BioSec-LAN.bat`. The repository ZIP includes a runnable Windows x64 build under `dist/windows`; the release ZIP contains the same app as a compact package. Both include the Qt runtime, so users do not need to install Qt, CMake, or a C++ compiler. Building from source still requires the tools listed above.

## Technical report

The full project report, algorithm, and drawn flowchart are available as [BioSec-LAN Technical Report (PDF)](output/pdf/BioSec-LAN_Technical_Report.pdf).

## Use

- **Inject Packet** generates one local DHCP message from the selected client MAC.
- **Run Scenario** resets the simulator and executes one of seven built-in cases.
- **Run All · 7** executes every case and displays pass/fail outcomes.
- **Reset** restores the 10-address pool and protected gateway/server registry.

The built-in scenarios cover normal DHCP allocation, starvation bursts, frame/payload MAC mismatch, gateway preservation, release/reuse, unknown-client admission, and transaction replay. The simulator uses a seeded private address range `192.168.10.100–109`; it emits synthetic events only.

## Architecture

`core/` is Qt-free and standard-library-only. `DhcpTypes.hpp` contains the packet and snapshot DTOs. `ImmuneMemory` stores trusted self-cells and replay antigens; `CytokineDefense` checks identity and per-client sliding-window rate; `AdaptiveLearner` estimates request rates; `PhagocytosisEngine` calculates anomaly scores; `BioSecDhcpEngine` coordinates simulation and pool leases. `gui/` renders snapshots and sends commands to the engine.

This is a teaching model, not an interoperable DHCP server or a production LAN enforcement agent. Its simulated lease policy omits DHCP options, timers, relay agents, authentication, and wire-format encoding. No real traffic is inspected or blocked.

See [DHCP BioSec Documentation](docs/DHCP_BioSec_Documentation.md) and [Algorithm and Flowchart](docs/Algorithm_and_Flowchart.md).
