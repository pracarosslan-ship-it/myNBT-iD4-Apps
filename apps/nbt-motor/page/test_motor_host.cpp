// SPDX-License-Identifier: GPL-3.0-only
// verify NBT Motor's decoding, fuel flow, expiry and engine scales; an argument prints the panel
#include "apps/nbt-motor/page/motor.hpp"
#include <assert.h>

using sport_page::Motor;
static unsigned ids[Motor::first_word - Motor::background];

static bool shows(const Motor& screen, unsigned tile, const char* text) { return !strcmp(screen.text(tile), text); }

static SportData car() {
    SportData data = SportData();
    data.rpm = 780;
    data.coolant = 57;
    data.oil = 55;
    data.valid = SPORT_RPM | SPORT_COOLANT | SPORT_OIL;
    return data;
}

static void flow() {
    motor::Flow f;
    f.push("{\"consumption\":65400}", 1000);
    assert(!f.known(1000));
    f.push("{\"consumption\":86}", 2000);  // over the 16 bit end
    f.push("{\"consumption\":308}", 3000);
    assert(f.known(3000) && f.litres_per_hour() > 0.79 && f.litres_per_hour() < 0.81);
    assert(!f.known(6000));
    f.push("{\"consumption\":100}", 4000);  // the counter went back
    assert(!f.known(4000));
    f.push("{\"consumption\":null}", 5000);
    assert(!f.known(5000) && f.litres_per_hour() == 0);
}

static void sameTable() {
    sport::ChannelScale scales[Motor::channels];
    assert(sport::channelCount == Motor::channels && sport::parseChannels(Motor::table(), scales, Motor::channels));
    for (unsigned i = 0; i < sport::channelCount; ++i) {
        const sport::Channel& c = sport::channels[i];
        assert(c.ecu == scales[i].ecu && c.did == scales[i].did && c.bytes == scales[i].bytes);
    }
}

// a DDE8 has other scales, and "-" marks a value the car lacks
static void otherEngine() {
    static const diesel::Pace paces[3] = {{0, 5000}, {0, 5000}, {0, 5000}};
    diesel::Replies<3> data(paces);
    data.enter(0, "12 4841 2 0.15259022 1 0 0\n-\n12 4746 2 0.07629511 1 0 0\n");
    assert(data.wanted(1) == 5u);
    data.reply(0, 6554, 100);
    data.clock(100);
    assert(data.has(0) && data.value(0) > 1000 && data.value(0) < 1000.2 && !data.has(1));
}

int main(int argc, char**) {
    Motor screen;
    screen.blank(ids);
    assert(ids[0] == 55000 && ids[1] == 55001 && ids[2] == 55070 && ids[3] == 55010 && shows(screen, 0, "-"));
    screen.enter();
    assert(screen.wantedDids(500) == 63u);
    const unsigned raws[] = {11359, 32767, 6357, 21889, 5530, 0};
    for (unsigned i = 0; i < 6; ++i) screen.didReply(i, raws[i], 3000);
    screen.deliver(0, "{\"consumption\":100}", 1000);
    screen.deliver(0, "{\"consumption\":322}", 2000);
    screen.deliver(0, "{\"consumption\":544}", 3000);
    screen.deliver(1, "{\"fuel\":{\"range\":120,\"tanklevel\":9,\"reserve\":1}}", 3000);
    screen.deliver(2, "{\"battery\":94}", 3000);
    screen.expire(3100);
    screen.select(car(), ids);
    if (argc > 1) {
        for (unsigned i = 0; i < screen.count(); ++i) printf("%u\n", ids[i]);
        for (unsigned i = 0; i < screen.texts(); ++i) printf("%s\n", screen.text(i));
        return 0;
    }
    flow();
    sameTable();
    otherEngine();
    assert(shows(screen, 0, "780 rpm") && shows(screen, 1, "0.04 bar") && shows(screen, 2, "57 \xB0" "C"));
    assert(shows(screen, 3, "55 \xB0" "C") && shows(screen, 4, "291 bar") && shows(screen, 5, "0.8 L/h"));
    assert(shows(screen, 6, "2 mbar") && shows(screen, 7, "9 L") && shows(screen, 8, "94 %"));
    assert(ids[2] == 55071 && ids[3] == 55018 && ids[11] == 55057);
    screen.expire(60000);
    screen.select(SportData(), ids);
    for (unsigned i = 0; i < screen.texts(); ++i) assert(shows(screen, i, "-"));
    assert(ids[2] == 55070);
    puts("NBT Motor checks passed");
    return 0;
}
