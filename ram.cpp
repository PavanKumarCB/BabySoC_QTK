//
// Created by pavan on 7/28/26.
//

#include "ram.h"

RAM::RAM(sc_core::sc_module_name name, unsigned int memSize)
: sc_module(name), size(memSize), ram_target_socket("ram_target_socket")
{
    memory = new unsigned char[size];
    memset(memory, 0, size); // sets all elements in memory to 0
    ram_target_socket.register_b_transport(this, &RAM::b_transport);
}

RAM::~RAM()
{
    delete [] memory;
}

bool RAM::get_direct_mem_ptr(tlm::tlm_generic_payload& trans, tlm::tlm_dmi& dmi_data) {
    const auto addr = trans.get_address();
    const auto len = trans.get_data_length();

    if (addr >= DMI_BASE_ADDR && addr + len <= DMI_BASE_ADDR + DMI_LENGTH) {
        dmi_data.set_granted_access(tlm::tlm_dmi::DMI_ACCESS_READ_WRITE);
        dmi_data.set_start_address(addr);
        dmi_data.set_end_address(addr + len - 1);
        dmi_data.set_dmi_ptr(&memory[addr]);
        return true;
    }

    return false;
}

void RAM::invalidate_direcr_mem_ptr(tlm::tlm_generic_payload& trans, uint64_t start_range, uint64_t end_range) {
    (void)trans;
    (void)start_range;
    (void)end_range;
}

void RAM::b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay)
{
    const auto addr = trans.get_address();
    const auto dataPtr = trans.get_data_ptr();
    const auto dataLen = trans.get_data_length();
    auto cmd = trans.get_command();

    // address bo
    if (addr + dataLen > size)
    {
        trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
        return;
    }

    if (cmd == tlm::TLM_READ_COMMAND)
    {
        // memcpy(destination, source, size)
        memcpy(dataPtr, &memory[addr], dataLen);
        delay += sc_core::sc_time(5, sc_core::SC_NS);
    } else if (cmd == tlm::TLM_WRITE_COMMAND)
    {
        memcpy(&memory[addr], dataPtr, dataLen);
        delay += sc_core::sc_time(5, sc_core::SC_NS);
    }

    delay += sc_core::sc_time(10, sc_core::SC_NS);
    trans.set_response_status(tlm::TLM_OK_RESPONSE);
}
