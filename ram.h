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
    
    // DMI region definition
    static constexpr sc_dt::uint64 DMI_BASE_ADDR = 0x00000000;
    static constexpr sc_dt::uint64 DMI_LENGTH  = 64; // 64 bytes

    SC_HAS_PROCESS(RAM);
    RAM(sc_core::sc_module_name name, unsigned int memSize);
    ~RAM();
    
    private:
    virtual void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay);
    virtual bool get_direct_mem_ptr(tlm::tlm_generic_payload& trans, tlm::tlm_dmi& dmi_data);
    virtual void invalidate_direcr_mem_ptr(tlm::tlm_generic_payload& trans, uint64_t startRange, uint64_t endRange);
    unsigned char* memory;
    unsigned int size;
};

#endif // BABYSOC_RAM_H