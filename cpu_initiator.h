#ifndef BABYSOC_CPU_H
#define BABYSOC_CPU_H

#include <systemc>
#include <tlm>
#include <tlm_utils/simple_initiator_socket.h>
#include <tlm_utils/tlm_quantumkeeper.h>

SC_MODULE(CPU) {
public:
    tlm_utils::simple_initiator_socket<CPU> cpu_init_socket;
    SC_HAS_PROCESS(CPU);
    CPU(sc_core::sc_module_name name);

private:
    tlm_utils::tlm_quantumkeeper quantum_keeper;
    void sync_if_needed();
    void cpu_process();
};

#endif // !BABYSOC_CPU_H
