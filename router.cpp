#include "router.h"
#include "ram.h"
#include <tlm_core/tlm_2/tlm_generic_payload/tlm_gp.h>

Router::Router(sc_core::sc_module_name name) 
: sc_module(name), router_target_socket("router_target_socket"), router2ram_init_socket("router2ram_init_socket"), router2timer_init_socket("router2timer_init_socket") {
  router_target_socket.register_b_transport(this, &Router::b_transport);
  router_target_socket.register_get_direct_mem_ptr(this,
                                                   &Router::get_direct_mem_ptr);
  router2ram_init_socket.register_invalidate_direct_mem_ptr(this, &Router::invalidate_dmi_from_ram);
  router2timer_init_socket.register_invalidate_direct_mem_ptr(this, &Router::invalidate_dmi_from_timer);
}

// Forward path
bool Router::get_direct_mem_ptr(tlm::tlm_generic_payload &trans,
                                tlm::tlm_dmi &dmi_data) {
  auto addr = trans.get_address();

  sc_dt::uint64 offset, region_lo, region_hi;
  bool granted = false;

  if (addr >= RAM_BASE && addr <= RAM_END) {
    offset = RAM_BASE;
    region_lo = RAM_BASE;
    region_hi = RAM_END;

    trans.set_address(addr - offset);
    granted = router2ram_init_socket->get_direct_mem_ptr(trans, dmi_data);
    trans.set_address(addr);
  } else if (addr >= TIMER_BASE && addr <= TIMER_END) {
    offset = TIMER_BASE;
    region_lo = TIMER_BASE;
    region_hi = TIMER_END;

    trans.set_address(addr - offset);
    granted = router2timer_init_socket->get_direct_mem_ptr(trans, dmi_data);
    trans.set_address(addr);
  } else {
    dmi_data.allow_none();
    return false;
  }

  if (!granted) {
    dmi_data.allow_none();
    return false;
  }

  // Translate the address from target-local back to global
  dmi_data.set_start_address(dmi_data.get_start_address() + offset);
  dmi_data.set_end_address(dmi_data.get_end_address() + offset);

  // Clip the address by router
  if (dmi_data.get_start_address() < region_lo) {
    dmi_data.set_dmi_ptr(dmi_data.get_dmi_ptr() + region_lo -
                         dmi_data.get_start_address());
    dmi_data.set_start_address(region_lo);
  }
  if (dmi_data.get_end_address() > region_hi) {
    dmi_data.set_end_address(region_hi);
  }

  // Add router latencies
  const sc_core::sc_time router_delay(5, sc_core::SC_NS);
  dmi_data.set_read_latency(dmi_data.get_read_latency() + router_delay);
  dmi_data.set_write_latency(dmi_data.get_write_latency() + router_delay);

  return true;
}

// Backward path
void Router::invalidate_dmi_from_ram(sc_dt::uint64 start_range,
                                    sc_dt::uint64 end_range) {
  router_target_socket->invalidate_direct_mem_ptr(start_range + RAM_BASE, end_range + RAM_BASE);
}

void Router::invalidate_dmi_from_timer(sc_dt::uint64 start_range,
                                     sc_dt::uint64 end_range) {
  router_target_socket->invalidate_direct_mem_ptr(start_range + TIMER_BASE, end_range + TIMER_BASE);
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