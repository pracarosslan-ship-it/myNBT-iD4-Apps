// SPDX-License-Identifier: GPL-3.0-only
// the channels of the NBT Motor screen; an install's channels file replaces the N57 defaults
#include "apps/nbt-motor/home.h"
#include "apps/nbt-motor/ram_files.h"
#include "platform/sport-reader/sport-reader.h"

const sport::Files sport::files = {RAM3_MOTOR_LOCK, RAM3_MOTOR_WANT, RAM3_MOTOR_DID, RAM3_MOTOR_DID ".new",
                                   MOTOR_CHANNELS};

const sport::Channel sport::channels[] = {
    {0x12, 0x4841, 2}, {0x12, 0x4CF0, 2}, {0x12, 0x4746, 2}, {0x12, 0x44F8, 2}, {0x12, 0x44EF, 2}, {0x12, 0x44BB, 1}
};
const unsigned sport::channelCount = sizeof channels / sizeof channels[0];
