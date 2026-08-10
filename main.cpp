//
// Created by pavan on 7/29/26.
//

#include "cpu_initiator.h"
#include "ram.h"
#include "timer.h"
#include "router.h"

int sc_main(int argc, char* argv[])
{
    CPU cpu("cpu_inst");
    Router router("router_inst");
    RAM ram("ram_inst", 0x40000);
    Timer timer("timer_inst");

    cpu.cpu_init_socket.bind(router.router_target_socket);
    router.router2ram_init_socket.bind(ram.ram_target_socket);
    router.router2timer_init_socket.bind(timer.timer_target_socket);

    sc_core::sc_trace_file* trace_file = sc_core::sc_create_vcd_trace_file("babysoc_trace");
    sc_core::sc_trace(trace_file, timer.running_trace(), "timer.running");
    sc_core::sc_trace(trace_file, timer.counter_trace(), "timer.counter");

    tlm_utils::tlm_quantumkeeper::set_global_quantum(sc_core::sc_time(5, sc_core::SC_US));

    sc_core::sc_start();
    sc_core::sc_close_vcd_trace_file(trace_file);


    return 0;
}
