#ifndef BABYSIC_ROUTER_H
#define BABYSIC_ROUTER_H

#include <systemc>
#include <tlm>
#include <tlm_core/tlm_2/tlm_generic_payload/tlm_gp.h>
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
    static constexpr sc_dt::uint64 RAM_BASE     = 0x00000000;
    static constexpr sc_dt::uint64 RAM_END      = 0x0003FFFF;
    static constexpr sc_dt::uint64 TIMER_BASE   = 0x40000000;
    static constexpr sc_dt::uint64 TIMER_END    = 0x40000FFF;
    virtual void b_transport(tlm::tlm_generic_payload &trans,
                             sc_core::sc_time &delay);
    bool get_direct_mem_ptr(tlm::tlm_generic_payload &trans,
                            tlm::tlm_dmi &dmi_data);
    void invalidate_dmi_from_ram(sc_dt::uint64 start_range, sc_dt::uint64 end_range);
    void invalidate_dmi_from_timer(sc_dt::uint64 start_range, sc_dt::uint64 end_range);
};

#endif // !BABYSIC_ROUTER_H