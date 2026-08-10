//
// Created by pavan on 7/28/26.
//

#ifndef BABYSOC_RAM_H
#define BABYSOC_RAM_H

#include <systemc>
#include <tlm>
#include <tlm_utils/simple_target_socket.h>

SC_MODULE(RAM)
{
    public:
    tlm_utils::simple_target_socket<RAM> ram_target_socket;
    SC_HAS_PROCESS(RAM);
    RAM(sc_core::sc_module_name name, unsigned int memSize);
    ~RAM();
    
    private:
    virtual void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay);
    unsigned char* memory;
    unsigned int size;
};

#endif // BABYSOC_RAM_H