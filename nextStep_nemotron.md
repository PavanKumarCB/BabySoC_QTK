# SystemC TLM 2.0 learning roadmap and architecture exploration

**Session ID:** ses_ffb94b822ffedlB4CF9hzrMhL2
**Created:** 8/15/2026, 1:25:34 PM
**Updated:** 8/15/2026, 1:26:30 PM

---

## User

read the entire codebase and undertand it and suggest next step in my journey in learning systemc and tlm 2.0 and architecture exploration

---

## Assistant (Build · Nemotron 3 Ultra Free · 9.5s)

_Thinking:_

The user wants me to read the entire codebase, understand it, and suggest next steps for learning SystemC and TLM 2.0 and architecture exploration. Let me start by exploring the codebase structure.

**Tool: glob**

**Input:**
```json
{
  "pattern": "**/*"
}
```

**Output:**
```
/home/sierraedge/Work/BabySoC_qtk/router.h
/home/sierraedge/Work/BabySoC_qtk/ram.h
/home/sierraedge/Work/BabySoC_qtk/qk_debug_utils.h
/home/sierraedge/Work/BabySoC_qtk/cpu_initiator.h
/home/sierraedge/Work/BabySoC_qtk/timer.cpp
/home/sierraedge/Work/BabySoC_qtk/babysoc_architecture.png
/home/sierraedge/Work/BabySoC_qtk/cpu_initiator.cpp
/home/sierraedge/Work/BabySoC_qtk/.gitignore
/home/sierraedge/Work/BabySoC_qtk/router.cpp
/home/sierraedge/Work/BabySoC_qtk/LICENSE
/home/sierraedge/Work/BabySoC_qtk/CMakeLists.txt
/home/sierraedge/Work/BabySoC_qtk/ram.cpp
/home/sierraedge/Work/BabySoC_qtk/main.cpp
/home/sierraedge/Work/BabySoC_qtk/README.md
/home/sierraedge/Work/BabySoC_qtk/babysoc_trace.vcd
/home/sierraedge/Work/BabySoC_qtk/timer.h
```

---

## Assistant (Build · Nemotron 3 Ultra Free · 5.4s)

_Thinking:_

Let me read all the files to understand the codebase.

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/README.md"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/README.md</path>
<type>file</type>
<content>
1: # BabySoC with Quantum Timekeeper
2: 
3: BabySoC-QTK is a compact SystemC/TLM-2.0 virtual platform that demonstrates a
4: memory-mapped system-on-chip. A scripted CPU initiator accesses RAM and a
5: timer peripheral through a blocking-transport address router while tracking
6: a local TLM quantum and synchronizing with the SystemC kernel when its local
7: quantum expires.
8: 
9: It is intended as a focused learning project for SystemC processes,
10: `tlm::tlm_generic_payload`, `b_transport`, simple TLM sockets, TLM quantum
11: control, and memory-mapped peripheral modeling.
12: 
13: ## Inspiration
14: 
15: This project was inspired by the
16: [LearnSystemC virtual platform discussion](https://github.com/socasthetic-code/LearnSystemC-Discussion/tree/main/02_virtual_platform)
17: from [socasthetic-code](https://github.com/socasthetic-code).
18: 
19: The referenced example provides the starting CPU, router, RAM, and timer
20: topology. BabySoC keeps that intentionally small architecture while extending
21: it into a multi-file model with explicit LT timing, diagnostics, and waveform
22: visibility.
23: 
24: ### Improvements Over the Reference
25: 
26: | Area | BabySoC-QTK addition |
27: | --- | --- |
28: | Organization | Separates the CPU, router, RAM, timer, platform construction, and quantum-debug helpers into focused source and header files. |
29: | Loosely timed behavior | Resets the delay per transaction, checks the TLM response, annotates the payload delay, and advances the initiator's local quantum keeper. |
30: | Quantum timing | Uses `tlm_utils::tlm_quantumkeeper` in the CPU to maintain local timing state and synchronize with the global quantum boundary. |
31: | Timing detail | Models router latency, RAM read/write latency, timer-read latency, and a 1 µs per-iteration timing loop independently. |
32: | Response handling | Returns `TLM_OK_RESPONSE` for valid timer accesses and `TLM_ADDRESS_ERROR_RESPONSE` for unsupported timer offsets or commands. |
33: | Test traffic | Exercises timer start, timer stop, timer read, RAM write, and RAM read transactions. |
34: | Diagnostics | Adds a small quantum debug helper header that exposes kernel/local/current/global quantum timing summaries for tracing. |
35: | Waveforms | Writes a VCD waveform for the timer running state and counter value. |
36: 
37: ## Architecture
38: ![Architecture of BabySoC](babysoc_architecture.png)
39: 
40: `main.cpp` constructs the platform, binds the sockets, and starts the SystemC
41: kernel. All interconnect and peripheral accesses use the TLM-2.0
42: `b_transport` interface.
43: 
44: ## Components
45: 
46: | Component | Source | Responsibility |
47: | --- | --- | --- |
48: | `CPU` | `cpu_initiator.*` | A scripted initiator thread that exercises the timer and RAM, and updates a `tlm_quantumkeeper` as it walks the test sequence. |
49: | `Router` | `router.*` | Decodes system addresses and forwards transactions to the mapped target. |
50: | `RAM` | `ram.*` | Zero-initialized byte-addressable memory with bounds checking. |
51: | `Timer` | `timer.*` | A simple microsecond counter controlled through memory-mapped registers. |
52: | Quantum debug helpers | `qk_debug_utils.h` | Exposes helper functions to inspect kernel time, local quantum time, current time, and the global quantum value. |
53: | Platform | `main.cpp` | Instantiates and connects all modules, then sets the global quantum and starts the SystemC kernel. |
54: 
55: ## Memory Map
56: 
57: | Address range | Target | Notes |
58: | --- | --- | --- |
59: | `0x00000000` - `0x0003FFFF` | RAM | 256 KiB (`0x40000` bytes) |
60: | `0x40000000` - `0x40000FFF` | Timer | Router translates this range to timer-local offsets. |
61: 
62: Unmapped accesses receive `TLM_ADDRESS_ERROR_RESPONSE` from the router.
63: 
64: ### Timer Registers
65: 
66: | System address | Local offset | Access | Description |
67: | --- | --- | --- | --- |
68: | `0x40000000` | `0x00` | Write | Timer control. A non-zero first data byte starts the timer; zero stops it. |
69: | `0x40000004` | `0x04` | Read | Returns the current unsigned counter value. |
70: 
71: The timer process increments its counter once per simulated microsecond while
72: running. Starting it notifies the process through a SystemC event.
73: 
74: ## Simulation Flow
75: 
76: The CPU thread performs the following sequence:
77: 
78: 1. Resets the local `tlm_quantumkeeper` and begins the test.
79: 2. Writes `1` to the timer control register.
80: 3. Advances the local quantum keeper with the resulting transport delay, then
81:    synchronizes if the quantum boundary is reached.
82: 4. Waits for 10 microseconds of simulated time by incrementing the keeper in
83:    1 µs steps and calling `sync_if_needed()` after each increment.
84: 5. Stops the timer and reads its counter.
85: 6. Waits for another 10 microseconds with the same quantum-aware pacing.
86: 7. Writes `0xDEADBEEF` to RAM at address `0x123`.
87: 8. Waits for 5 microseconds and reads the same location.
88: 
89: This sequence makes the quantum-aware timing behavior visible in the top-level
90: trace and diagnostics rather than only in the implicit TLM delay annotations.
91: 
92: ## Timing Model
93: 
94: This is a loosely timed blocking-transport model with explicit TLM quantum
95: control. Components annotate the payload delay as follows:
96: 
97: | Operation | Annotated delay |
98: | --- | --- |
99: | Router forwarding | 5 ns |
100: | RAM read or write | 15 ns total (5 ns operation plus 10 ns common delay) |
101: | Timer counter read | 5 ns |
102: 
103: The `CPU` module owns a `tlm_utils::tlm_quantumkeeper` and uses it to track
104: its local timing budget. Before every transport, the CPU resets `delay` to
105: `SC_ZERO_TIME`. After `b_transport` returns, it checks the payload response and
106: adds the delay to the local quantum keeper with `quantum_keeper.inc(delay)`.
107: The initiator also performs a `quantum_keeper.sync()` whenever the local
108: quantum reaches or exceeds the system-wide quantum boundary. In `main.cpp`, the
109: project sets the global quantum to 5 µs with
110: `tlm_quantumkeeper::set_global_quantum(sc_time(5, SC_US))`, so the CPU
111: thread can pause and resynchronize with the kernel without losing the time
112: accounting model.
113: 
114: A RAM access therefore still contributes 20 ns of modeled latency: 5 ns in
115: the router plus 15 ns in RAM. The appended 1 µs increments in the CPU thread
116: are used to exercise the quantum keeper's synchronization behavior while the
117: timer is running.
118: 
119: ## Debug Branch
120: 
121: The separate `debug` branch prints debug logs for tracking the quantum timekeeper and records each instance in which the CPU initiator synchronizes with the SystemC kernel.
122: 
123: ## Waveforms
124: 
125: ### VCD Waveform Trace
126: 
127: The platform creates `babysoc_trace.vcd` when the simulation runs. It traces:
128: 
129: - `timer.running`: whether the timer is enabled.
130: - `timer.counter`: the microsecond counter value.
131: 
132: Open the generated waveform in a VCD viewer such as GTKWave:
133: 
134: ```bash
135: gtkwave babysoc_trace.vcd
136: ```
137: 
138: VCD captures value changes, rather than TLM transactions directly. The
139: transaction diagnostics above show TLM payload details; SCV or MINRES SystemC
140: Components can be introduced later for dedicated transaction recording.
141: 
142: ## Build and Run
143: 
144: ### Prerequisites
145: 
146: - CMake 3.20 or newer
147: - A C++17 compiler
148: - SystemC 2.3.3 or compatible, including the `systemc` library
149: - POSIX threads (`pthread`)
150: 
151: The top-level `CMakeLists.txt` currently sets `SYSTEMC_HOME` to
152: `/home/pavan/systemc-2.3.3`. Change that value to the root of your SystemC
153: installation before configuring, or adapt the CMake file to take it from an
154: environment variable or cache setting.
155: 
156: From the repository root:
157: 
158: ```bash
159: cmake -S . -B build
160: cmake --build build
161: ./build/systemc_demo
162: ```
163: 
164: The project links against `systemc` and `pthread`. If the SystemC library is
165: installed in a directory other than `lib-linux64`, update the corresponding
166: `link_directories` entry in `CMakeLists.txt`.
167: 
168: ## Current Scope
169: 
170: BabySoC deliberately keeps the platform small:
171: 
172: - The CPU is a fixed test sequence, not an instruction-set simulator.
173: - The router only recognizes the RAM and timer ranges above.
174: - RAM supports read and write commands and validates transfer bounds.
175: - The CPU demonstrates explicit quantum synchronization, but the model does not
176:   yet expose a more general multi-initiator quantum scheduling framework.
177: - Timer state is mirrored to internal `sc_signal` objects solely for VCD
178:   tracing; functional timer state remains immediate C++ state.
179: - The model does not currently implement byte enables, streaming transfers,
180:   debug transport, interrupts, reset, or DMI.
181: - The timer exposes only start/stop control and a free-running counter; it has
182:   no compare, overflow, or interrupt behavior.
183: 
184: These limits make the example approachable while leaving clear directions for
185: extension, such as adding UART/GPIO targets, interrupt wiring, more realistic
186: CPU timing, and formal TLM protocol checks.
187: 
188: ## License
189: 
190: This project is licensed under the [MIT License](LICENSE).

(End of file - total 190 lines)
</content>
```

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/CMakeLists.txt"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/CMakeLists.txt</path>
<type>file</type>
<content>
1: cmake_minimum_required(VERSION 3.20)
2: project(babysoc_qtk)
3: 
4: set(CMAKE_VERBOSE_MAKEFILE ON)
5: # Set flags strictly for the "Debug" profile
6: set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g")
7: 
8: # 1. Set the Standard (SystemC 2.3.3+ usually works best with C++14 or 17)
9: set(CMAKE_CXX_STANDARD 17)
10: 
11: # 2. DEFINE SYSTEMC PATH (CRITICAL STEP)
12: # Update this to where SystemC is installed in your environment.
13: set(SYSTEMC_HOME "/home/pavan/systemc-2.3.3")
14: if(NOT EXISTS "${SYSTEMC_HOME}/include/systemc.h")
15:     message(FATAL_ERROR "SystemC header not found at ${SYSTEMC_HOME}/include/systemc.h")
16: endif()
17: 
18: # 3. Compiler Flags for GCC (Optional but recommended for SystemC)
19: # -Wno-long-long: Suppresses warnings about 64-bit integers common in SystemC
20: set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-long-long -Wall")
21: 
22: # 4. Include Headers
23: include_directories(
24:         ${SYSTEMC_HOME}/include
25:         # ${SYSTEMC_HOME}/include/scv        
26: )
27: 
28: # 5. Link Directories
29: # NOTE: Check your folder. It might be 'lib-linux64', 'lib-linux', or just 'lib'
30: link_directories(${SYSTEMC_HOME}/lib-linux64)
31: 
32: # 6. Create Executables
33: add_executable(babysoc_qtk
34:         ram.h
35:         ram.cpp
36:         timer.cpp
37:         timer.h
38:         router.cpp
39:         router.h
40:         qk_debug_utils.h
41:         cpu_initiator.cpp
42:         cpu_initiator.h
43:         main.cpp
44: 
45: )
46: 
47: 
48: # 7. Link Libraries
49: # You MUST link 'pthread' because the SystemC kernel uses it for threading
50: target_link_libraries(babysoc_qtk systemc pthread)

(End of file - total 50 lines)
</content>
```

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/main.cpp"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/main.cpp</path>
<type>file</type>
<content>
1: //
2: // Created by pavan on 7/29/26.
3: //
4: 
5: #include "cpu_initiator.h"
6: #include "ram.h"
7: #include "timer.h"
8: #include "router.h"
9: 
10: int sc_main(int argc, char* argv[])
11: {
12:     CPU cpu("cpu_inst");
13:     Router router("router_inst");
14:     RAM ram("ram_inst", 0x40000);
15:     Timer timer("timer_inst");
16: 
17:     cpu.cpu_init_socket.bind(router.router_target_socket);
18:     router.router2ram_init_socket.bind(ram.ram_target_socket);
19:     router.router2timer_init_socket.bind(timer.timer_target_socket);
20: 
21:     sc_core::sc_trace_file* trace_file = sc_core::sc_create_vcd_trace_file("babysoc_trace");
22:     sc_core::sc_trace(trace_file, timer.running_trace(), "timer.running");
23:     sc_core::sc_trace(trace_file, timer.counter_trace(), "timer.counter");
24: 
25:     tlm_utils::tlm_quantumkeeper::set_global_quantum(sc_core::sc_time(5, sc_core::SC_US));
26: 
27:     sc_core::sc_start();
28:     sc_core::sc_close_vcd_trace_file(trace_file);
29: 
30: 
31:     return 0;
32: }

(End of file - total 32 lines)
</content>
```

---

## Assistant (Build · Nemotron 3 Ultra Free · 7.8s)

_Thinking:_

Let me read the remaining source files to understand the full implementation.

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/cpu_initiator.h"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/cpu_initiator.h</path>
<type>file</type>
<content>
1: #ifndef BABYSOC_CPU_H
2: #define BABYSOC_CPU_H
3: 
4: #include <systemc>
5: #include <tlm>
6: #include <tlm_utils/simple_initiator_socket.h>
7: #include <tlm_utils/tlm_quantumkeeper.h>
8: 
9: SC_MODULE(CPU) {
10: public:
11:     tlm_utils::simple_initiator_socket<CPU> cpu_init_socket;
12:     SC_HAS_PROCESS(CPU);
13:     CPU(sc_core::sc_module_name name);
14: 
15: private:
16:     tlm_utils::tlm_quantumkeeper quantum_keeper;
17:     void sync_if_needed();
18:     void cpu_process();
19: };
20: 
21: #endif // !BABYSOC_CPU_H

(End of file - total 21 lines)
</content>
```

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/cpu_initiator.cpp"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/cpu_initiator.cpp</path>
<type>file</type>
<content>
1: #include "cpu_initiator.h"
2: 
3: CPU::CPU(sc_core::sc_module_name name)
4:     : sc_module(name), cpu_init_socket("cpu_init_socket")
5: {
6:     SC_THREAD(cpu_process);
7: }
8: 
9: void CPU::sync_if_needed()
10: {
11:     if (quantum_keeper.need_sync()) {
12:         quantum_keeper.sync();
13:     }
14: }
15: 
16: void CPU::cpu_process()
17: {
18:     tlm::tlm_generic_payload trans;
19:     quantum_keeper.reset();
20:     std::cout << "CPU Booting up..." << std::endl;
21: 
22:     // writing 1 to timer
23:     uint32_t data = 1;
24:     trans.set_command(tlm::TLM_WRITE_COMMAND);
25:     trans.set_address(0x40000000);
26:     trans.set_data_ptr(reinterpret_cast<unsigned char*>(&data));
27:     trans.set_data_length(sizeof(data));
28: 
29:     sc_core::sc_time delay = sc_core::SC_ZERO_TIME;
30:     cpu_init_socket->b_transport(trans, delay);
31: 
32:     if(trans.is_response_error()) {
33:         SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
34:     }
35:     quantum_keeper.inc(delay);
36:     sync_if_needed();
37:     std::cout << "Started Timer" << std::endl;
38: 
39:     for (unsigned int elapsed_us = 0; elapsed_us < 10; ++elapsed_us) {
40:         quantum_keeper.inc(sc_core::sc_time(1, sc_core::SC_US));
41:         sync_if_needed();
42:     }
43: 
44:     // stopping the timer
45:     data = 0;
46: 
47:     delay = sc_core::SC_ZERO_TIME;
48:     cpu_init_socket->b_transport(trans, delay);
49: 
50:     if(trans.is_response_error()) {
51:         SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
52:     }
53:     quantum_keeper.inc(delay);
54:     sync_if_needed();
55: 
56:     // reading timer value
57:     uint32_t timerValue;
58:     trans.set_command(tlm::TLM_READ_COMMAND);
59:     trans.set_address(0x40000004);
60:     trans.set_data_ptr(reinterpret_cast<unsigned char*>(&timerValue));
61:     
62:     delay = sc_core::SC_ZERO_TIME;
63:     cpu_init_socket->b_transport(trans, delay);
64: 
65:     if(trans.is_response_error()) {
66:         SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
67:     }
68:     quantum_keeper.inc(delay);
69:     sync_if_needed();
70:     std::cout << "Timer value: " << timerValue << std::endl;
71: 
72:     for (unsigned int elapsed_us = 0; elapsed_us < 10; ++elapsed_us) {
73:         quantum_keeper.inc(sc_core::sc_time(1, sc_core::SC_US));
74:         sync_if_needed();
75:     }
76: 
77:     // writing to RAM
78:     uint32_t ramData = 0xDEADBEEF;
79:     trans.set_command(tlm::TLM_WRITE_COMMAND);
80:     trans.set_address(0x00000123);
81:     trans.set_data_ptr(reinterpret_cast<unsigned char*>(&ramData));
82:     trans.set_data_length(sizeof(ramData));
83:     
84:     delay = sc_core::SC_ZERO_TIME;
85:     cpu_init_socket->b_transport(trans, delay);
86: 
87:     if(trans.is_response_error()) {
88:         SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
89:     }
90:     quantum_keeper.inc(delay);
91:     sync_if_needed();
92: 
93:     for (unsigned int elapsed_us = 0; elapsed_us < 10; ++elapsed_us) {
94:         quantum_keeper.inc(sc_core::sc_time(1, sc_core::SC_US));
95:         sync_if_needed();
96:     }
97: 
98:     // reading from RAM
99:     uint32_t ramReadData;
100:     trans.set_command(tlm::TLM_READ_COMMAND);
101:     trans.set_address(0x00000123);
102:     trans.set_data_ptr(reinterpret_cast<unsigned char*>(&ramReadData));
103:     trans.set_data_length(sizeof(ramReadData));
104:     
105:     delay = sc_core::SC_ZERO_TIME;
106:     cpu_init_socket->b_transport(trans, delay);
107:     if(trans.is_response_error()) {
108:         SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
109:     }
110:     quantum_keeper.inc(delay);
111:     sync_if_needed();
112:     std::cout << std::hex << "RAM read data: " << ramReadData << std::dec << std::endl;
113: 
114:     quantum_keeper.sync();
115: }

(End of file - total 115 lines)
</content>
```

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/router.h"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/router.h</path>
<type>file</type>
<content>
1: #ifndef BABYSIC_ROUTER_H
2: #define BABYSIC_ROUTER_H
3: 
4: #include <systemc>
5: #include <tlm>
6: #include <tlm_utils/simple_initiator_socket.h>
7: #include <tlm_utils/simple_target_socket.h>
8: 
9: struct Router : public sc_core::sc_module {
10: public:
11:     tlm_utils::simple_target_socket<Router> router_target_socket;
12:     tlm_utils::simple_initiator_socket<Router> router2ram_init_socket;
13:     tlm_utils::simple_initiator_socket<Router> router2timer_init_socket;
14:     SC_HAS_PROCESS(Router);
15:     Router(sc_core::sc_module_name name);
16: 
17: private:
18: virtual void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay);
19: };
20: 
21: #endif // !BABYSIC_ROUTER_H

(End of file - total 21 lines)
</content>
```

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/router.cpp"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/router.cpp</path>
<type>file</type>
<content>
1: #include "router.h"
2: 
3: Router::Router(sc_core::sc_module_name name) 
4: : sc_module(name), router_target_socket("router_target_socket"), router2ram_init_socket("router2ram_init_socket"), router2timer_init_socket("router2timer_init_socket") {
5:     router_target_socket.register_b_transport(this, &Router::b_transport);
6: }
7: 
8: void Router::b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay) {
9:     const auto addr = trans.get_address();
10:     delay += sc_core::sc_time(5, sc_core::SC_NS); // router delay
11: 
12:     if(addr >= 0x00000000 && addr <= 0x0003FFFF) {
13:         router2ram_init_socket->b_transport(trans, delay);
14:     } else if(addr >= 0x40000000 && addr <= 0x40000FFF) {
15:         trans.set_address(addr-0x40000000);
16:         router2timer_init_socket->b_transport(trans, delay);
17:         trans.set_address(addr);
18:     } else {
19:         trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
20:     }
21: }

(End of file - total 21 lines)
</content>
```

---

## Assistant (Build · Nemotron 3 Ultra Free · 4.2s)

_Thinking:_

Let me continue reading the remaining files.

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/ram.h"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/ram.h</path>
<type>file</type>
<content>
1: //
2: // Created by pavan on 7/28/26.
3: //
4: 
5: #ifndef BABYSOC_RAM_H
6: #define BABYSOC_RAM_H
7: 
8: #include <systemc>
9: #include <tlm>
10: #include <tlm_utils/simple_target_socket.h>
11: 
12: SC_MODULE(RAM)
13: {
14:     public:
15:     tlm_utils::simple_target_socket<RAM> ram_target_socket;
16:     SC_HAS_PROCESS(RAM);
17:     RAM(sc_core::sc_module_name name, unsigned int memSize);
18:     ~RAM();
19:     
20:     private:
21:     virtual void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay);
22:     unsigned char* memory;
23:     unsigned int size;
24: };
25: 
26: #endif // BABYSOC_RAM_H

(End of file - total 26 lines)
</content>
```

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/ram.cpp"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/ram.cpp</path>
<type>file</type>
<content>
1: //
2: // Created by pavan on 7/28/26.
3: //
4: 
5: #include "ram.h"
6: 
7: RAM::RAM(sc_core::sc_module_name name, unsigned int memSize)
8: : sc_module(name), size(memSize), ram_target_socket("ram_target_socket")
9: {
10:     memory = new unsigned char[size];
11:     memset(memory, 0, size); // sets all elements in memory to 0
12:     ram_target_socket.register_b_transport(this, &RAM::b_transport);
13: }
14: 
15: RAM::~RAM()
16: {
17:     delete [] memory;
18: }
19: 
20: void RAM::b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay)
21: {
22:     const auto addr = trans.get_address();
23:     const auto dataPtr = trans.get_data_ptr();
24:     const auto dataLen = trans.get_data_length();
25:     auto cmd = trans.get_command();
26: 
27:     // address bo
28:     if (addr + dataLen > size)
29:     {
30:         trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
31:         return;
32:     }
33: 
34:     if (cmd == tlm::TLM_READ_COMMAND)
35:     {
36:         // memcpy(destination, source, size)
37:         memcpy(dataPtr, &memory[addr], dataLen);
38:         delay += sc_core::sc_time(5, sc_core::SC_NS);
39:     } else if (cmd == tlm::TLM_WRITE_COMMAND)
40:     {
41:         memcpy(&memory[addr], dataPtr, dataLen);
42:         delay += sc_core::sc_time(5, sc_core::SC_NS);
43:     }
44: 
45:     delay += sc_core::sc_time(10, sc_core::SC_NS);
46:     trans.set_response_status(tlm::TLM_OK_RESPONSE);
47: }

(End of file - total 47 lines)
</content>
```

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/timer.h"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/timer.h</path>
<type>file</type>
<content>
1: #ifndef BABYSOC_TIMER_H
2: #define BABYSOC_TIMER_H
3: 
4: #include <systemc>
5: #include <tlm>
6: #include <tlm_utils/simple_target_socket.h>
7: 
8: SC_MODULE(Timer) {
9: public:
10:     tlm_utils::simple_target_socket<Timer> timer_target_socket;
11:     SC_HAS_PROCESS(Timer);
12:     Timer(sc_core::sc_module_name name);
13: 
14:     const sc_core::sc_signal_in_if<bool>& running_trace() const;
15:     const sc_core::sc_signal_in_if<unsigned int>& counter_trace() const;
16: 
17: private:
18:     sc_core::sc_event start_event;
19:     bool running = false;
20:     unsigned int counter = 0;
21:     sc_core::sc_signal<bool> running_signal;
22:     sc_core::sc_signal<unsigned int> counter_signal;
23:     virtual void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay);
24:     void timer_process();
25: }; 
26: 
27: 
28: #endif // !BABYSOC_TIMER_H

(End of file - total 28 lines)
</content>
```

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/timer.cpp"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/timer.cpp</path>
<type>file</type>
<content>
1: #include "timer.h"
2: 
3: Timer::Timer(sc_core::sc_module_name name) 
4: : sc_module(name), timer_target_socket("timer_target_socket"), running_signal("running"), counter_signal("counter") {
5:     timer_target_socket.register_b_transport(this, &Timer::b_transport);
6:     SC_THREAD(timer_process);
7: }
8: 
9: const sc_core::sc_signal_in_if<bool>& Timer::running_trace() const
10: {
11:     return running_signal;
12: }
13: 
14: const sc_core::sc_signal_in_if<unsigned int>& Timer::counter_trace() const
15: {
16:     return counter_signal;
17: }
18: 
19: void Timer::timer_process() {
20:     while(true) {
21:         if(!running) {
22:             std::cout << "Timer is not running or its been stopped" << std::endl;
23:             wait(start_event);
24:         } 
25:         wait(1, sc_core::SC_US);
26:         if(running) {
27:             std::cout << "Timer is running" << std::endl;
28:             counter++;
29:             counter_signal.write(counter);
30:         }
31:     }
32: }
33: 
34: void Timer::b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay) {
35:     const auto addr = trans.get_address();
36:     const auto dataPtr = trans.get_data_ptr();
37:     const auto dataLen = trans.get_data_length();
38:     const auto cmd = trans.get_command();
39: 
40:     if(cmd == tlm::TLM_WRITE_COMMAND && addr == 0x00) {
41:         running = (*dataPtr != 0);
42:         running_signal.write(running);
43:         if(running) {
44:             start_event.notify();
45:         }
46:         trans.set_response_status(tlm::TLM_OK_RESPONSE);
47:     } else if(cmd == tlm::TLM_READ_COMMAND && addr == 0x04) {
48:         memcpy(dataPtr, &counter, dataLen);
49:         delay += sc_core::sc_time(5, sc_core::SC_NS);
50:         trans.set_response_status(tlm::TLM_OK_RESPONSE);
51:     } else {
52:         trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
53:     }
54: }

(End of file - total 54 lines)
</content>
```

---

## Assistant (Build · Nemotron 3 Ultra Free · 3.4s)

_Thinking:_

Let me also check the qk_debug_utils.h file.

**Tool: read**

**Input:**
```json
{
  "filePath": "/home/sierraedge/Work/BabySoC_qtk/qk_debug_utils.h"
}
```

**Output:**
```
<path>/home/sierraedge/Work/BabySoC_qtk/qk_debug_utils.h</path>
<type>file</type>
<content>
1: #ifndef BABYSOC_QK_DEBUG_UTILS_H
2: #define BABYSOC_QK_DEBUG_UTILS_H
3: 
4: #include <systemc>
5: #include <tlm_utils/tlm_quantumkeeper.h>
6: 
7: #include <sstream>
8: #include <string>
9: 
10: namespace babysoc {
11: namespace debug {
12: 
13: double qk_local_time_ns(const tlm_utils::tlm_quantumkeeper& quantum_keeper)
14: {
15:     return quantum_keeper.get_local_time().to_seconds() * 1e9;
16: }
17: 
18: double qk_kernel_time_ns()
19: {
20:     return sc_core::sc_time_stamp().to_seconds() * 1e9;
21: }
22: 
23: double qk_current_time_ns(const tlm_utils::tlm_quantumkeeper& quantum_keeper)
24: {
25:     return quantum_keeper.get_current_time().to_seconds() * 1e9;
26: }
27: 
28: double qk_global_quantum_ns()
29: {
30:     return tlm_utils::tlm_quantumkeeper::get_global_quantum().to_seconds() * 1e9;
31: }
32: 
33: bool qk_need_sync(const tlm_utils::tlm_quantumkeeper& quantum_keeper)
34: {
35:     return quantum_keeper.need_sync();
36: }
37: 
38: const char* qk_time_summary(const tlm_utils::tlm_quantumkeeper& quantum_keeper)
39: {
40:     static std::string summary;
41:     std::ostringstream stream;
42: 
43:     stream << "kernel_ns=" << qk_kernel_time_ns()
44:            << " local_ns=" << qk_local_time_ns(quantum_keeper)
45:            << " current_ns=" << qk_current_time_ns(quantum_keeper)
46:            << " global_quantum_ns=" << qk_global_quantum_ns()
47:            << " need_sync=" << std::boolalpha << qk_need_sync(quantum_keeper);
48: 
49:     summary = stream.str();
50:     return summary.c_str();
51: }
52: 
53: } // namespace debug
54: } // namespace babysoc
55: 
56: #endif // BABYSOC_QK_DEBUG_UTILS_H

(End of file - total 56 lines)
</content>
```

---

## Assistant (Build · Nemotron 3 Ultra Free · 25.1s)

_Thinking:_

Now I have a good understanding of the entire codebase. Let me provide a comprehensive analysis and suggest next steps for learning SystemC and TLM 2.0 and architecture exploration.

The BabySoC-QTK is a well-structured learning project that demonstrates:
1. SystemC modules and processes (SC_THREAD, SC_HAS_PROCESS)
2. TLM-2.0 blocking transport (b_transport) with simple sockets
3. TLM generic payload usage
4. Quantum keeper for loosely-timed simulation
5. Memory-mapped architecture with address decoding
6. VCD waveform tracing
7. Proper response handling (TLM_OK_RESPONSE, TLM_ADDRESS_ERROR_RESPONSE)

Let me suggest the next steps in the learning journey.

The BabySoC-QTK codebase is a well-structured SystemC/TLM-2.0 virtual platform. Here's my analysis and suggested learning path:

## Codebase Summary

**Architecture**: CPU → Router → (RAM @ 0x00000000-0x0003FFFF, Timer @ 0x40000000-0x40000FFF)

**Key concepts demonstrated**:
- `tlm_utils::simple_initiator_socket` / `simple_target_socket` with `b_transport`
- `tlm::tlm_generic_payload` for transactions
- `tlm_utils::tlm_quantumkeeper` for loosely-timed (LT) quantum synchronization
- Address decoding in router (5ns latency)
- RAM with bounds checking (15ns latency)
- Timer with SC_THREAD process + event notification
- VCD tracing via `sc_signal`
- Response status handling (`TLM_OK_RESPONSE`, `TLM_ADDRESS_ERROR_RESPONSE`)

---

## Suggested Next Steps (Progressive Learning Path)

### 1. **Run & Observe** (Immediate)
```bash
# Update SYSTEMC_HOME in CMakeLists.txt to your SystemC install
cmake -S . -B build
cmake --build build
./build/babysoc_qtk
gtkwave babysoc_trace.vcd
```

### 2. **Core TLM-2.0 Extensions to Implement**
| Feature | Learning Value | Files to Modify |
|---------|---------------|-----------------|
| **DMI (Direct Memory Interface)** | Zero-copy memory access, `get_direct_mem_ptr` | ram.h/cpp, cpu_initiator.cpp |
| **Byte enables** | `set_byte_enable_ptr`, partial writes | All targets |
| **Transport debug** | `transport_dbg` for debuggers | All targets |
| **Phase-based AT (Approximately Timed)** | `tlm::tlm_phase`, `nb_transport_fw/bw` | New AT sockets, add `tlm_utils::peq_with_cb_and_phase` |

### 3. **Architecture Exploration Extensions**
| Extension | Purpose |
|-----------|---------|
| Add **UART/GPIO** peripherals | More realistic SoC, interrupt handling |
| **Interrupt controller** | `sc_signal<bool>` wiring, CPU interrupt sensitivity |
| **Multi-initiator** (DMA + CPU) | Arbiter in router, multiple quantum keepers |
| **Clock domain crossing** | Multiple `sc_clock`, synchronizers |
| **Power management** | Clock gating, retention registers |

### 4. **Advanced Topics**
- **TLM-2.0 compliance**: Add `tlm::tlm_base_protocol_checker` sockets
- **SystemC Verification (SCV)**: Constrained random transaction generation
- **Virtual Platform Debug**: Add `scv_tr_database` for transaction recording
- **Performance Analysis**: Add transaction counters, bandwidth/latency metrics

### 5. **Recommended Resources**
- **Doulos TLM-2.0 Tutorial** (free, comprehensive)
- **SystemC LRM** (IEEE 1666-2011) - for language semantics
- **OSCI TLM-2.0 LRM** - for protocol details
- **GreenSocs "SystemC TLM-2.0 Quick Reference"**

---

## Suggested First Exercise
Add **DMI support** to RAM:
1. Implement `get_direct_mem_ptr` in `ram.cpp`
2. Add `invalidate_direct_mem_ptr` callback
3. Modify CPU to use DMI pointer for subsequent accesses
4. Observe quantum keeper behavior change (no `b_transport` delay for DMI hits)

Would you like me to implement any of these extensions, or do you have a specific area you'd like to explore deeper?

---

