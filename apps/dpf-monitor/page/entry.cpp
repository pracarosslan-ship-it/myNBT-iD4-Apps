// SPDX-License-Identifier: GPL-3.0-only
// the DPF Monitor plugin: the Sport page with its screen and files
#include "apps/dpf-monitor/page/monitor.hpp"
#include "apps/dpf-monitor/home.h"
#include "apps/dpf-monitor/ram_files.h"
#include "platform/sport-page/sport-page.hpp"

const sport_page::Files sport_page::files = SPORT_PAGE_FILES(DPF_HOME, "libDpfMonitor.so", RAM3_DPF_WANT,
    RAM3_DPF_DID, RAM3_DPF_LOADED, RAM3_DPF_PAGE_LOG, RAM3_DPF_READER_LOG, "dpf-monitor");

extern "C" {
__attribute__((visibility("default"))) sport_page::Descriptor pluginAppInfo =
    {1, 1, "DpfMonitor", "NBT-Project", sport_page::create<sport_page::DpfMonitor>, sport_page::destroy};
}
