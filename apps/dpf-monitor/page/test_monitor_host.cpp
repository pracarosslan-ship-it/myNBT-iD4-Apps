// SPDX-License-Identifier: GPL-3.0-only
// verify the DPF Monitor's decoding, expiry, buttons and regeneration state; "now" or "past" prints that panel
#include "apps/dpf-monitor/page/monitor.hpp"
#include <assert.h>

using sport_page::DpfMonitor;
static unsigned ids[4];

static bool shows(const DpfMonitor& screen, unsigned word, const char* text) {
    return !strcmp(screen.text(word), text);
}

static void draw(DpfMonitor& screen, uint64_t ms) {
    screen.expire(ms);
    screen.select(SportData(), ids);
}

static void readings(DpfMonitor& screen) {
    const unsigned raws[] = {800, 1311, 21400, 5530, 21976, 345, 0, 412, 1096, 153, 5400,
                             184321000, 183990000, 183612000, 0};
    for (unsigned i = 0; i < sport::channelCount; ++i) screen.didReply(i, raws[i], 1000);
    draw(screen, 1100);
}

static void sameTable() {
    sport::ChannelScale scales[DpfMonitor::channels];
    assert(sport::channelCount == DpfMonitor::channels);
    assert(sport::parseChannels(DpfMonitor::table(), scales, DpfMonitor::channels));
    for (unsigned i = 0; i < sport::channelCount; ++i) {
        const sport::Channel& c = sport::channels[i];
        assert(c.ecu == scales[i].ecu && c.did == scales[i].did && c.bytes == scales[i].bytes);
    }
}

static void print(const DpfMonitor& screen) {
    for (unsigned i = 0; i < 4; ++i) printf("%u\n", ids[i]);
    for (unsigned i = 0; i < screen.texts(); ++i) printf("%s\n", screen.text(i));
}

int main(int argc, char** argv) {
    DpfMonitor screen;
    unsigned empty[4];
    screen.blank(empty);
    assert(empty[0] == 55000 && empty[1] == 55002 && empty[2] == 55010 && empty[3] == 55040);
    assert(shows(screen, 0, "-") && shows(screen, DpfMonitor::history, ""));
    screen.enter();
    assert(screen.wantedDids(500) == (1u << sport::channelCount) - 1);
    readings(screen);
    if (argc > 1) {
        if (!strcmp(argv[1], "past")) screen.press(1, 1100);
        draw(screen, 1100);
        print(screen);
        return 0;
    }
    sameTable();
    assert(shows(screen, 0, "12.2 g") && shows(screen, 1, "20.0 g") && shows(screen, 2, "21 km"));
    assert(shows(screen, 3, "123 \xB0" "C") && shows(screen, 4, "6 mbar") && shows(screen, 5, "345 km"));
    assert(shows(screen, 6, "27 %") && ids[2] == 55015 && ids[3] == 55041);
    assert(screen.wantedDids(1100) == 0);
    screen.press(1, 1100);
    draw(screen, 1100);
    assert(ids[0] == 55001 && ids[1] == 55003 && ids[2] == 55031 && shows(screen, 6, ""));
    assert(shows(screen, 0, "412 ") && shows(screen, 1, "7.0 h") && shows(screen, 5, "184321 km"));
    // the oldest mileage is zero, so the third distance is unknown
    assert(shows(screen, 7, "331 km") && shows(screen, 8, "378 km") && shows(screen, 9, "-"));
    screen.press(0, 1100);
    // a request on a cold filter, then a hot one
    screen.didReply(DpfMonitor::request, 1, 1200);
    draw(screen, 1200);
    assert(ids[3] == 55042);
    screen.didReply(DpfMonitor::temperature, 20780, 1300);
    draw(screen, 1300);
    assert(ids[3] == 55043 && shows(screen, 3, "600 \xB0" "C"));
    screen.didReply(DpfMonitor::soot, 65535, 1400);
    screen.didReply(DpfMonitor::pressure, 21840, 1400);
    draw(screen, 1400);
    assert(ids[2] == 55030 && shows(screen, 4, "0 mbar"));
    // old replies go, a refused value is not asked again until the next visit
    screen.didRefused(DpfMonitor::ash);
    draw(screen, 200000);
    assert(shows(screen, 0, "-") && ids[2] == 55010 && ids[3] == 55040);
    assert(!(screen.wantedDids(200000) & (1u << DpfMonitor::ash)));
    screen.enter();
    assert(screen.wantedDids(200000) & (1u << DpfMonitor::ash));
    puts("DPF Monitor checks passed");
    return 0;
}
