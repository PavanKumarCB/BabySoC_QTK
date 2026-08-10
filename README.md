# BabySoC with Quantum Timekeeper

BabySoC-QTK is a compact SystemC/TLM-2.0 virtual platform that demonstrates a
memory-mapped system-on-chip. A scripted CPU initiator accesses RAM and a
timer peripheral through a blocking-transport address router while tracking
a local TLM quantum and synchronizing with the SystemC kernel when its local
quantum expires.

It is intended as a focused learning project for SystemC processes,
`tlm::tlm_generic_payload`, `b_transport`, simple TLM sockets, TLM quantum
control, and memory-mapped peripheral modeling.

## Inspiration

This project was inspired by the
[LearnSystemC virtual platform discussion](https://github.com/socasthetic-code/LearnSystemC-Discussion/tree/main/02_virtual_platform)
from [socasthetic-code](https://github.com/socasthetic-code).

The referenced example provides the starting CPU, router, RAM, and timer
topology. BabySoC keeps that intentionally small architecture while extending
it into a multi-file model with explicit LT timing, diagnostics, and waveform
visibility.

### Improvements Over the Reference

| Area | BabySoC-QTK addition |
| --- | --- |
| Organization | Separates the CPU, router, RAM, timer, platform construction, and quantum-debug helpers into focused source and header files. |
| Loosely timed behavior | Resets the delay per transaction, checks the TLM response, annotates the payload delay, and advances the initiator's local quantum keeper. |
| Quantum timing | Uses `tlm_utils::tlm_quantumkeeper` in the CPU to maintain local timing state and synchronize with the global quantum boundary. |
| Timing detail | Models router latency, RAM read/write latency, timer-read latency, and a 1 µs per-iteration timing loop independently. |
| Response handling | Returns `TLM_OK_RESPONSE` for valid timer accesses and `TLM_ADDRESS_ERROR_RESPONSE` for unsupported timer offsets or commands. |
| Test traffic | Exercises timer start, timer stop, timer read, RAM write, and RAM read transactions. |
| Diagnostics | Adds a small quantum debug helper header that exposes kernel/local/current/global quantum timing summaries for tracing. |
| Waveforms | Writes a VCD waveform for the timer running state and counter value. |

## Architecture
![Architecture of BabySoC](babysoc_architecture.png)

`main.cpp` constructs the platform, binds the sockets, and starts the SystemC
kernel. All interconnect and peripheral accesses use the TLM-2.0
`b_transport` interface.

## Components

| Component | Source | Responsibility |
| --- | --- | --- |
| `CPU` | `cpu_initiator.*` | A scripted initiator thread that exercises the timer and RAM, and updates a `tlm_quantumkeeper` as it walks the test sequence. |
| `Router` | `router.*` | Decodes system addresses and forwards transactions to the mapped target. |
| `RAM` | `ram.*` | Zero-initialized byte-addressable memory with bounds checking. |
| `Timer` | `timer.*` | A simple microsecond counter controlled through memory-mapped registers. |
| Quantum debug helpers | `qk_debug_utils.h` | Exposes helper functions to inspect kernel time, local quantum time, current time, and the global quantum value. |
| Platform | `main.cpp` | Instantiates and connects all modules, then sets the global quantum and starts the SystemC kernel. |

## Memory Map

| Address range | Target | Notes |
| --- | --- | --- |
| `0x00000000` - `0x0003FFFF` | RAM | 256 KiB (`0x40000` bytes) |
| `0x40000000` - `0x40000FFF` | Timer | Router translates this range to timer-local offsets. |

Unmapped accesses receive `TLM_ADDRESS_ERROR_RESPONSE` from the router.

### Timer Registers

| System address | Local offset | Access | Description |
| --- | --- | --- | --- |
| `0x40000000` | `0x00` | Write | Timer control. A non-zero first data byte starts the timer; zero stops it. |
| `0x40000004` | `0x04` | Read | Returns the current unsigned counter value. |

The timer process increments its counter once per simulated microsecond while
running. Starting it notifies the process through a SystemC event.

## Simulation Flow

The CPU thread performs the following sequence:

1. Resets the local `tlm_quantumkeeper` and begins the test.
2. Writes `1` to the timer control register.
3. Advances the local quantum keeper with the resulting transport delay, then
   synchronizes if the quantum boundary is reached.
4. Waits for 10 microseconds of simulated time by incrementing the keeper in
   1 µs steps and calling `sync_if_needed()` after each increment.
5. Stops the timer and reads its counter.
6. Waits for another 10 microseconds with the same quantum-aware pacing.
7. Writes `0xDEADBEEF` to RAM at address `0x123`.
8. Waits for 5 microseconds and reads the same location.

This sequence makes the quantum-aware timing behavior visible in the top-level
trace and diagnostics rather than only in the implicit TLM delay annotations.

## Timing Model

This is a loosely timed blocking-transport model with explicit TLM quantum
control. Components annotate the payload delay as follows:

| Operation | Annotated delay |
| --- | --- |
| Router forwarding | 5 ns |
| RAM read or write | 15 ns total (5 ns operation plus 10 ns common delay) |
| Timer counter read | 5 ns |

The `CPU` module owns a `tlm_utils::tlm_quantumkeeper` and uses it to track
its local timing budget. Before every transport, the CPU resets `delay` to
`SC_ZERO_TIME`. After `b_transport` returns, it checks the payload response and
adds the delay to the local quantum keeper with `quantum_keeper.inc(delay)`.
The initiator also performs a `quantum_keeper.sync()` whenever the local
quantum reaches or exceeds the system-wide quantum boundary. In `main.cpp`, the
project sets the global quantum to 5 µs with
`tlm_quantumkeeper::set_global_quantum(sc_time(5, SC_US))`, so the CPU
thread can pause and resynchronize with the kernel without losing the time
accounting model.

A RAM access therefore still contributes 20 ns of modeled latency: 5 ns in
the router plus 15 ns in RAM. The appended 1 µs increments in the CPU thread
are used to exercise the quantum keeper's synchronization behavior while the
timer is running.

## Debug Branch

The separate `debug` branch prints debug logs for tracking the quantum timekeeper and records each instance in which the CPU initiator synchronizes with the SystemC kernel.

## Waveforms

### VCD Waveform Trace

The platform creates `babysoc_trace.vcd` when the simulation runs. It traces:

- `timer.running`: whether the timer is enabled.
- `timer.counter`: the microsecond counter value.

Open the generated waveform in a VCD viewer such as GTKWave:

```bash
gtkwave babysoc_trace.vcd
```

VCD captures value changes, rather than TLM transactions directly. The
transaction diagnostics above show TLM payload details; SCV or MINRES SystemC
Components can be introduced later for dedicated transaction recording.

## Build and Run

### Prerequisites

- CMake 3.20 or newer
- A C++17 compiler
- SystemC 2.3.3 or compatible, including the `systemc` library
- POSIX threads (`pthread`)

The top-level `CMakeLists.txt` currently sets `SYSTEMC_HOME` to
`/home/pavan/systemc-2.3.3`. Change that value to the root of your SystemC
installation before configuring, or adapt the CMake file to take it from an
environment variable or cache setting.

From the repository root:

```bash
cmake -S . -B build
cmake --build build
./build/systemc_demo
```

The project links against `systemc` and `pthread`. If the SystemC library is
installed in a directory other than `lib-linux64`, update the corresponding
`link_directories` entry in `CMakeLists.txt`.

## Current Scope

BabySoC deliberately keeps the platform small:

- The CPU is a fixed test sequence, not an instruction-set simulator.
- The router only recognizes the RAM and timer ranges above.
- RAM supports read and write commands and validates transfer bounds.
- The CPU demonstrates explicit quantum synchronization, but the model does not
  yet expose a more general multi-initiator quantum scheduling framework.
- Timer state is mirrored to internal `sc_signal` objects solely for VCD
  tracing; functional timer state remains immediate C++ state.
- The model does not currently implement byte enables, streaming transfers,
  debug transport, interrupts, reset, or DMI.
- The timer exposes only start/stop control and a free-running counter; it has
  no compare, overflow, or interrupt behavior.

These limits make the example approachable while leaving clear directions for
extension, such as adding UART/GPIO targets, interrupt wiring, more realistic
CPU timing, and formal TLM protocol checks.

## License

This project is licensed under the [MIT License](LICENSE).
