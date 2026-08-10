#ifndef BABYSOC_QK_DEBUG_UTILS_H
#define BABYSOC_QK_DEBUG_UTILS_H

#include <systemc>
#include <tlm_utils/tlm_quantumkeeper.h>

#include <sstream>
#include <string>

namespace babysoc {
namespace debug {

double qk_local_time_ns(const tlm_utils::tlm_quantumkeeper& quantum_keeper)
{
    return quantum_keeper.get_local_time().to_seconds() * 1e9;
}

double qk_kernel_time_ns()
{
    return sc_core::sc_time_stamp().to_seconds() * 1e9;
}

double qk_current_time_ns(const tlm_utils::tlm_quantumkeeper& quantum_keeper)
{
    return quantum_keeper.get_current_time().to_seconds() * 1e9;
}

double qk_global_quantum_ns()
{
    return tlm_utils::tlm_quantumkeeper::get_global_quantum().to_seconds() * 1e9;
}

bool qk_need_sync(const tlm_utils::tlm_quantumkeeper& quantum_keeper)
{
    return quantum_keeper.need_sync();
}

const char* qk_time_summary(const tlm_utils::tlm_quantumkeeper& quantum_keeper)
{
    static std::string summary;
    std::ostringstream stream;

    stream << "kernel_ns=" << qk_kernel_time_ns()
           << " local_ns=" << qk_local_time_ns(quantum_keeper)
           << " current_ns=" << qk_current_time_ns(quantum_keeper)
           << " global_quantum_ns=" << qk_global_quantum_ns()
           << " need_sync=" << std::boolalpha << qk_need_sync(quantum_keeper);

    summary = stream.str();
    return summary.c_str();
}

} // namespace debug
} // namespace babysoc

#endif // BABYSOC_QK_DEBUG_UTILS_H
