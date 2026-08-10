#include "cpu_initiator.h"
#include "qk_debug_utils.h"

namespace {

void log_quantum_state(const char* label,
                       const tlm_utils::tlm_quantumkeeper& quantum_keeper)
{
    std::cout << "[QK] " << label << ": "
              << babysoc::debug::qk_time_summary(quantum_keeper)
              << std::endl;
}

} // namespace

CPU::CPU(sc_core::sc_module_name name)
    : sc_module(name), cpu_init_socket("cpu_init_socket")
{
    SC_THREAD(cpu_process);
}

void CPU::sync_if_needed()
{
    if (quantum_keeper.need_sync()) {
        log_quantum_state("before sync", quantum_keeper);
        quantum_keeper.sync();
        log_quantum_state("after sync", quantum_keeper);
    }
}

void CPU::cpu_process()
{
    tlm::tlm_generic_payload trans;
    quantum_keeper.reset();
    std::cout << "CPU Booting up..." << std::endl;
    log_quantum_state("reset", quantum_keeper);

    // writing 1 to timer
    uint32_t data = 1;
    trans.set_command(tlm::TLM_WRITE_COMMAND);
    trans.set_address(0x40000000);
    trans.set_data_ptr(reinterpret_cast<unsigned char*>(&data));
    trans.set_data_length(sizeof(data));

    sc_core::sc_time delay = sc_core::SC_ZERO_TIME;
    cpu_init_socket->b_transport(trans, delay);

    if(trans.is_response_error()) {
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

    if(trans.is_response_error()) {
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
    uint32_t ramData = 0xDEADBEEF;
    trans.set_command(tlm::TLM_WRITE_COMMAND);
    trans.set_address(0x00000123);
    trans.set_data_ptr(reinterpret_cast<unsigned char*>(&ramData));
    trans.set_data_length(sizeof(ramData));
    
    delay = sc_core::SC_ZERO_TIME;
    cpu_init_socket->b_transport(trans, delay);

    if(trans.is_response_error()) {
        SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
    }
    quantum_keeper.inc(delay);
    sync_if_needed();

    for (unsigned int elapsed_us = 0; elapsed_us < 10; ++elapsed_us) {
        quantum_keeper.inc(sc_core::sc_time(1, sc_core::SC_US));
        sync_if_needed();
    }

    // reading from RAM
    uint32_t ramReadData;
    trans.set_command(tlm::TLM_READ_COMMAND);
    trans.set_address(0x00000123);
    trans.set_data_ptr(reinterpret_cast<unsigned char*>(&ramReadData));
    trans.set_data_length(sizeof(ramReadData));
    
    delay = sc_core::SC_ZERO_TIME;
    cpu_init_socket->b_transport(trans, delay);
    if(trans.is_response_error()) {
        SC_REPORT_ERROR("CPU", trans.get_response_string().c_str());
    }
    quantum_keeper.inc(delay);
    sync_if_needed();
    std::cout << std::hex << "RAM read data: " << ramReadData << std::dec << std::endl;

    quantum_keeper.sync();
    log_quantum_state("complete", quantum_keeper);
}
