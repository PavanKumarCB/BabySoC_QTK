#ifndef BABYSOC_TIMER_H
#define BABYSOC_TIMER_H

#include <systemc>
#include <tlm>
#include <tlm_utils/simple_target_socket.h>

SC_MODULE(Timer) {
public:
    tlm_utils::simple_target_socket<Timer> timer_target_socket;
    SC_HAS_PROCESS(Timer);
    Timer(sc_core::sc_module_name name);

    const sc_core::sc_signal_in_if<bool>& running_trace() const;
    const sc_core::sc_signal_in_if<unsigned int>& counter_trace() const;

private:
    sc_core::sc_event start_event;
    bool running = false;
    unsigned int counter = 0;
    sc_core::sc_signal<bool> running_signal;
    sc_core::sc_signal<unsigned int> counter_signal;
    virtual void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay);
    void timer_process();
}; 


#endif // !BABYSOC_TIMER_H
