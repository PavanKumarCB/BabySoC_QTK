#include "router.h"

Router::Router(sc_core::sc_module_name name) 
: sc_module(name), router_target_socket("router_target_socket"), router2ram_init_socket("router2ram_init_socket"), router2timer_init_socket("router2timer_init_socket") {
    router_target_socket.register_b_transport(this, &Router::b_transport);
}

void Router::b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay) {
    const auto addr = trans.get_address();
    delay += sc_core::sc_time(5, sc_core::SC_NS); // router delay

    if(addr >= 0x00000000 && addr <= 0x0003FFFF) {
        router2ram_init_socket->b_transport(trans, delay);
    } else if(addr >= 0x40000000 && addr <= 0x40000FFF) {
        trans.set_address(addr-0x40000000);
        router2timer_init_socket->b_transport(trans, delay);
        trans.set_address(addr);
    } else {
        trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
    }
}