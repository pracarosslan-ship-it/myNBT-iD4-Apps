// SPDX-License-Identifier: GPL-3.0-only
// fixed read-only channels in the order of the DPF Monitor screen
#include "apps/dpf-monitor/ram_files.h"
#include "platform/sport-reader/sport-reader.h"

const sport::Files sport::files = {RAM3_DPF_LOCK, RAM3_DPF_WANT, RAM3_DPF_DID, RAM3_DPF_DID ".new", 0};

const sport::Channel sport::channels[] = {
    {0x12, 0x44BE, 2}, {0x12, 0x44BD, 2}, {0x12, 0x44BF, 4}, {0x12, 0x44EF, 2}, {0x12, 0x44F8, 2},
    {0x12, 0x44C7, 2}, {0x12, 0x44BB, 1}, {0x12, 0x44B8, 2}, {0x12, 0x44A9, 2}, {0x12, 0x44BC, 2},
    {0x12, 0x44B7, 4}, {0x12, 0x44D1, 4}, {0x12, 0x44D2, 4}, {0x12, 0x44D3, 4}, {0x12, 0x44D4, 4}
};
const unsigned sport::channelCount = sizeof channels / sizeof channels[0];
