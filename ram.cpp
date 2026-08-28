//
// Created by pavan on 7/28/26.
//

#include "ram.h"

RAM::RAM(sc_core::sc_module_name name, unsigned int memSize)
: sc_module(name), ram_target_socket("ram_target_socket"), size(memSize)
{
    memory = new unsigned char[size];
    memset(memory, 0, size); // sets all elements in memory to 0
    ram_target_socket.register_b_transport(this, &RAM::b_transport);
    ram_target_socket.register_get_direct_mem_ptr(this, &RAM::get_direct_mem_ptr);
}

RAM::~RAM()
{
    delete [] memory;
}

bool RAM::get_direct_mem_ptr(tlm::tlm_generic_payload& trans, tlm::tlm_dmi& dmi_data) {
    const sc_dt::uint64 addr = trans.get_address();

    std::cout << "[RAM] get_direct_mem_ptr requested for addr 0x"
              << std::hex << addr << std::dec << std::endl;

    // Check if requested address falls in DMI region
    if(addr < DMI_BASE_ADDR || addr >= DMI_BASE_ADDR + DMI_LENGTH) {
        // Refuse the access
        dmi_data.allow_none();
        std::cout << "[RAM] DMI denied (outside DMI region)" << std::endl;
        return false;
    }

    // If the requested address falls under the DMI region, grant the access
    dmi_data.allow_read_write();

    dmi_data.set_start_address(DMI_BASE_ADDR);
    dmi_data.set_end_address(DMI_BASE_ADDR + DMI_LENGTH - 1); // -1 is because the bounds are inclusive
    dmi_data.set_dmi_ptr(&memory[DMI_BASE_ADDR]);

    // Latency the initiator must charge itself per access, since it is now
    // skipping b_transport entirely. Mirror what b_transport costs: 5 + 10 ns.
    dmi_data.set_read_latency(sc_core::sc_time(15, sc_core::SC_NS));
    dmi_data.set_write_latency(sc_core::sc_time(15, sc_core::SC_NS));

    std::cout << "[RAM] DMI granted: [0x" << std::hex << dmi_data.get_start_address()
              << " .. 0x" << dmi_data.get_end_address() << "] ptr=" 
              << (void*)dmi_data.get_dmi_ptr() << std::dec << std::endl;

    return true;
}

void RAM::b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay)
{
    const auto addr = trans.get_address();
    const auto dataPtr = trans.get_data_ptr();
    const auto dataLen = trans.get_data_length();
    auto cmd = trans.get_command();

    if (addr + dataLen > size)
    {
        trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
        return;
    }

    trans.set_dmi_allowed(addr >= DMI_BASE_ADDR && addr < DMI_BASE_ADDR + DMI_LENGTH);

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
