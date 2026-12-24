// SPDX-License-Identifier: GPL-3.0-only
// the NBT Motor plugin: the Sport page with its screen and files
#include "apps/nbt-motor/page/motor.hpp"
#include "apps/nbt-motor/home.h"
#include "apps/nbt-motor/ram_files.h"
#include "platform/sport-page/sport-page.hpp"

const sport_page::Files sport_page::files = SPORT_PAGE_FILES(MOTOR_HOME, "libNbtMotor.so", RAM3_MOTOR_WANT,
    RAM3_MOTOR_DID, RAM3_MOTOR_LOADED, RAM3_MOTOR_PAGE_LOG, RAM3_MOTOR_READER_LOG, "nbt-motor");

extern "C" {
__attribute__((visibility("default"))) sport_page::Descriptor pluginAppInfo =
    {1, 1, "NbtMotor", "NBT-Project", sport_page::create<sport_page::Motor>, sport_page::destroy};
}
