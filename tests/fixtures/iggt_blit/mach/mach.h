// SPDX-License-Identifier: MIT
// Test-only declarations for the iggt-blit executable's narrow transport fake.
#ifndef IGGT_BLIT_TEST_MACH_H
#define IGGT_BLIT_TEST_MACH_H
typedef unsigned int mach_port_t;
typedef mach_port_t task_port_t;
typedef int kern_return_t;
static const kern_return_t KERN_SUCCESS=0;
task_port_t mach_task_self();
#endif
