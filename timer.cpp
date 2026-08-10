#include "timer.h"

Timer::Timer(sc_core::sc_module_name name) 
: sc_module(name), timer_target_socket("timer_target_socket"), running_signal("running"), counter_signal("counter") {
    timer_target_socket.register_b_transport(this, &Timer::b_transport);
    SC_THREAD(timer_process);
}

const sc_core::sc_signal_in_if<bool>& Timer::running_trace() const
{
    return running_signal;
}

const sc_core::sc_signal_in_if<unsigned int>& Timer::counter_trace() const
{
    return counter_signal;
}

void Timer::timer_process() {
    while(true) {
        if(!running) {
            std::cout << "Timer is not running or its been stopped" << std::endl;
            wait(start_event);
        } 
        wait(1, sc_core::SC_US);
        if(running) {
            std::cout << "Timer is running" << std::endl;
            counter++;
            counter_signal.write(counter);
        }
    }
}

void Timer::b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay) {
    const auto addr = trans.get_address();
    const auto dataPtr = trans.get_data_ptr();
    const auto dataLen = trans.get_data_length();
    const auto cmd = trans.get_command();

    if(cmd == tlm::TLM_WRITE_COMMAND && addr == 0x00) {
        running = (*dataPtr != 0);
        running_signal.write(running);
        if(running) {
            start_event.notify();
        }
        trans.set_response_status(tlm::TLM_OK_RESPONSE);
    } else if(cmd == tlm::TLM_READ_COMMAND && addr == 0x04) {
        memcpy(dataPtr, &counter, dataLen);
        delay += sc_core::sc_time(5, sc_core::SC_NS);
        trans.set_response_status(tlm::TLM_OK_RESPONSE);
    } else {
        trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
    }
}
