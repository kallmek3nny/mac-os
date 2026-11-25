// SPDX-License-Identifier: MIT
// Test-only IOKit surface. Never used by the native client build.
#ifndef IGGT_BLIT_TEST_IOKITLIB_H
#define IGGT_BLIT_TEST_IOKITLIB_H
#include <cstddef>
#include <mach/mach.h>
typedef unsigned int io_object_t;
typedef io_object_t io_service_t;
typedef io_object_t io_connect_t;
static const io_object_t IO_OBJECT_NULL=0;
static const mach_port_t kIOMainPortDefault=0;
static const kern_return_t kIOReturnNotReady=static_cast<kern_return_t>(0xe00002d8u);
static const kern_return_t kIOReturnBadArgument=static_cast<kern_return_t>(0xe00002c2u);
const char *IOServiceMatching(const char *name);
io_service_t IOServiceGetMatchingService(mach_port_t port,const char *matching);
kern_return_t IOServiceOpen(io_service_t service,task_port_t task,unsigned int type,
                            io_connect_t *connection);
kern_return_t IOObjectRelease(io_object_t object);
kern_return_t IOServiceClose(io_connect_t connection);
kern_return_t IOConnectCallStructMethod(io_connect_t connection,unsigned int selector,
                                        const void *input,std::size_t inputSize,
                                        void *output,std::size_t *outputSize);
#endif
