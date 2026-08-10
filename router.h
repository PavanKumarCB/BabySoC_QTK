#ifndef BABYSIC_ROUTER_H
#define BABYSIC_ROUTER_H

#include <systemc>
#include <tlm>
#include <tlm_utils/simple_initiator_socket.h>
#include <tlm_utils/simple_target_socket.h>

struct Router : public sc_core::sc_module {
public:
    tlm_utils::simple_target_socket<Router> router_target_socket;
    tlm_utils::simple_initiator_socket<Router> router2ram_init_socket;
    tlm_utils::simple_initiator_socket<Router> router2timer_init_socket;
    SC_HAS_PROCESS(Router);
    Router(sc_core::sc_module_name name);

private:
virtual void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay);
};

#endif // !BABYSIC_ROUTER_H