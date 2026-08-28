#include "cpu_initiator.h"

CPU::CPU(sc_core::sc_module_name name)
    : sc_module(name), cpu_init_socket("cpu_init_socket"), dmi_valid(false)
{
    SC_THREAD(cpu_process);
    cpu_init_socket.register_invalidate_direct_mem_ptr(this, &CPU::invalidate_direct_mem_ptr);
}

void CPU::sync_if_needed()
{
    if (quantum_keeper.need_sync()) {
        quantum_keeper.sync();
    }
}

void CPU::invalidate_direct_mem_ptr(sc_dt::uint64 start_range, sc_dt::uint64 end_range) {
    std::cout << "[CPU] DMI invalidated for [0x" << std::hex << start_range
              << " .. 0x" << end_range << "]" << std::dec << std::endl;

    if (dmi_valid && 
        start_range <= dmi_data.get_end_address() &&
        end_range >= dmi_data.get_start_address()) {
            dmi_valid = false;
        }
}

void CPU::write32 (sc_dt::uint64 addr, uint32_t value)
{
    // Checking if the address is within the DMI region
    if (dmi_valid && // dmi_valid is set at end of this method
        dmi_data.is_write_allowed() &&
        addr >= dmi_data.get_start_address() &&
        addr + sizeof(value) - 1 <= dmi_data.get_end_address()) 
    {
        unsigned char* p = dmi_data.get_dmi_ptr() + (addr - dmi_data.get_start_address());
        memcpy(p, &value, sizeof(value));

        quantum_keeper.inc(dmi_data.get_write_latency());
        sync_if_needed();
        return;
    }

    // If DMI not granted, use regular b_transport
    tlm::tlm_generic_payload trans;
    trans.set_command(tlm::TLM_WRITE_COMMAND);
    trans.set_address(addr);
    trans.set_data_ptr(reinterpret_cast<unsigned char*>(&value));
    trans.set_data_length(sizeof(value));
    trans.set_dmi_allowed(false); 
    trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);

    sc_core::sc_time delay = sc_core::SC_ZERO_TIME;
    cpu_init_socket->b_transport(trans, delay);

    if (trans.is_response_error()) {
        SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
    }

    quantum_keeper.inc(delay);
    sync_if_needed();

    // Check if DMI can be acquired next time
    // The DMI acquisition is done after a b_transport since attempting DMI first would mean a wasted call everytime the answer is no
    if (!dmi_valid && trans.is_dmi_allowed()) {
        dmi_data.init();
        dmi_valid = cpu_init_socket->get_direct_mem_ptr(trans, dmi_data);
    }

}

uint32_t CPU::read32(sc_dt::uint64 addr) {
    uint32_t dmi_region_read_value;
    
    // reading from DMI region
    if (dmi_valid &&
        dmi_data.is_read_allowed() &&
        addr >= dmi_data.get_start_address() &&
        addr + sizeof(dmi_region_read_value) - 1 <= dmi_data.get_end_address())
    {
        unsigned char* p = dmi_data.get_dmi_ptr() + (addr - dmi_data.get_start_address());
        memcpy(&dmi_region_read_value, p, sizeof(dmi_region_read_value));

        quantum_keeper.inc(dmi_data.get_read_latency());
        sync_if_needed();
        return dmi_region_read_value;
    }

    // using b_transport
    tlm::tlm_generic_payload trans;
    trans.set_command(tlm::TLM_READ_COMMAND);
    trans.set_address(addr);
    trans.set_data_ptr(
        reinterpret_cast<unsigned char *>(&dmi_region_read_value));
    trans.set_data_length(sizeof(dmi_region_read_value));
    trans.set_dmi_allowed(false);
    trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);

    sc_core::sc_time delay = sc_core::SC_ZERO_TIME;

    cpu_init_socket->b_transport(trans, delay);

    if (trans.is_response_error()) 
    {
        SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
    }

    quantum_keeper.inc(delay);
    sync_if_needed();

    if (!dmi_valid && trans.is_dmi_allowed()) {
        dmi_data.init();
        dmi_valid = cpu_init_socket->get_direct_mem_ptr(trans, dmi_data);
    }
    return dmi_region_read_value;
}

void CPU::cpu_process()
{
    tlm::tlm_generic_payload trans;
    quantum_keeper.reset();
    std::cout << "CPU Booting up..." << std::endl;

    // writing 1 to timer
    uint32_t data = 1;
    trans.set_command(tlm::TLM_WRITE_COMMAND);
    trans.set_address(0x40000000);
    trans.set_data_ptr(reinterpret_cast<unsigned char*>(&data));
    trans.set_data_length(sizeof(data));

    sc_core::sc_time delay = sc_core::SC_ZERO_TIME;
    cpu_init_socket->b_transport(trans, delay);

    if (trans.is_response_error()) {
        SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
    }
    quantum_keeper.inc(delay);
    sync_if_needed();
    std::cout << "Started Timer" << std::endl;

    for (unsigned int elapsed_us = 0; elapsed_us < 10; ++elapsed_us) {
        quantum_keeper.inc(sc_core::sc_time(1, sc_core::SC_US));
        sync_if_needed();
    }

    // stopping the timer
    data = 0;

    delay = sc_core::SC_ZERO_TIME;
    cpu_init_socket->b_transport(trans, delay);

    if (trans.is_response_error()) {
        SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
    }
    quantum_keeper.inc(delay);
    sync_if_needed();

    // reading timer value
    uint32_t timerValue;
    trans.set_command(tlm::TLM_READ_COMMAND);
    trans.set_address(0x40000004);
    trans.set_data_ptr(reinterpret_cast<unsigned char*>(&timerValue));
    
    delay = sc_core::SC_ZERO_TIME;
    cpu_init_socket->b_transport(trans, delay);

    if(trans.is_response_error()) {
        SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
    }
    quantum_keeper.inc(delay);
    sync_if_needed();
    std::cout << "Timer value: " << timerValue << std::endl;

    for (unsigned int elapsed_us = 0; elapsed_us < 10; ++elapsed_us) {
        quantum_keeper.inc(sc_core::sc_time(1, sc_core::SC_US));
        sync_if_needed();
    }

    // writing to RAM
    // write32(0x00000123, 0xDEADBEEF);
    write32(0x123, 0xDEADBEEF);

    for (unsigned int elapsed_us = 0; elapsed_us < 10; ++elapsed_us) {
        quantum_keeper.inc(sc_core::sc_time(1, sc_core::SC_US));
        sync_if_needed();
    }

    // reading from RAM
    uint32_t ramReadData;
    ramReadData = read32(0x123);
    std::cout << std::hex << "RAM read data (from DMI region, dmi_valid false): " << ramReadData << std::dec
              << std::endl;

    // ============dmi_valid is true and accessing the DMI region================    
    write32(0x123, 0xDEADBEEF);

    for (unsigned int elapsed_us = 0; elapsed_us < 10; ++elapsed_us) {
        quantum_keeper.inc(sc_core::sc_time(1, sc_core::SC_US));
        sync_if_needed();
    }

    ramReadData = read32(0x123);
    std::cout << std::hex << "RAM read data (from DMI region, dmi_valid true): " << ramReadData << std::dec << std::endl;

    quantum_keeper.sync();
    std::cout << "Simulation ended at " << sc_core::sc_time_stamp()
              << std::endl;

     // ============dmi_valid is true and accessing the non-DMI region================    
    write32(0x25000, 0xDEADBEEF);

    for (unsigned int elapsed_us = 0; elapsed_us < 10; ++elapsed_us) {
        quantum_keeper.inc(sc_core::sc_time(1, sc_core::SC_US));
        sync_if_needed();
    }

    ramReadData = read32(0x25000);
    std::cout << std::hex << "RAM read data (from non-DMI region, dmi_valid true): " << ramReadData << std::dec << std::endl;

    quantum_keeper.sync();
    std::cout << "Simulation ended at " << sc_core::sc_time_stamp() << std::endl;
}
