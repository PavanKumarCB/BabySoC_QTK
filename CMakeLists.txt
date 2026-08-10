cmake_minimum_required(VERSION 3.20)
project(babysoc_qtk)

set(CMAKE_VERBOSE_MAKEFILE ON)
# Set flags strictly for the "Debug" profile
set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g")

# 1. Set the Standard (SystemC 2.3.3+ usually works best with C++14 or 17)
set(CMAKE_CXX_STANDARD 17)

# 2. DEFINE SYSTEMC PATH (CRITICAL STEP)
# Update this to where SystemC is installed in your environment.
set(SYSTEMC_HOME "/home/pavan/systemc-2.3.3")
if(NOT EXISTS "${SYSTEMC_HOME}/include/systemc.h")
    message(FATAL_ERROR "SystemC header not found at ${SYSTEMC_HOME}/include/systemc.h")
endif()

# 3. Compiler Flags for GCC (Optional but recommended for SystemC)
# -Wno-long-long: Suppresses warnings about 64-bit integers common in SystemC
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-long-long -Wall")

# 4. Include Headers
include_directories(
        ${SYSTEMC_HOME}/include
        # ${SYSTEMC_HOME}/include/scv        
)

# 5. Link Directories
# NOTE: Check your folder. It might be 'lib-linux64', 'lib-linux', or just 'lib'
link_directories(${SYSTEMC_HOME}/lib-linux64)

# 6. Create Executables
add_executable(babysoc_qtk
        ram.h
        ram.cpp
        timer.cpp
        timer.h
        router.cpp
        router.h
        qk_debug_utils.h
        cpu_initiator.cpp
        cpu_initiator.h
        main.cpp

)


# 7. Link Libraries
# You MUST link 'pthread' because the SystemC kernel uses it for threading
target_link_libraries(babysoc_qtk systemc pthread)
