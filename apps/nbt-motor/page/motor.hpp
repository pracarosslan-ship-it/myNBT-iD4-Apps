// SPDX-License-Identifier: GPL-3.0-only
// the NBT Motor screen: nine tiles with a bar each and the regeneration state
#ifndef APPS_NBT_MOTOR_PAGE_MOTOR_HPP
#define APPS_NBT_MOTOR_PAGE_MOTOR_HPP
#include "apps/nbt-motor/home.h"
#include "apps/nbt-motor/page/car.hpp"
#include "platform/diesel/diesel.hpp"

namespace sport_page {
class Motor : public Screen {
public:
    enum Channel { manifold, ambient, rail, filter_pressure, filter_temperature, request, channels };
    enum Tile { engine_speed, boost, coolant_c, oil_c, rail_bar, fuel_flow, filter_mbar, tank_l, charge, tiles };
    enum { background = 31, split_background, state, bar, first_word = bar + tiles };
    enum { background_image = 55000, split_image, bar_image = 55010, bar_steps = 50, state_image = 55070 };

    Motor() : data_(paces()) { data_.enter(0, table()); }

    // the N57 values, for a page without the channels file that an install writes
    static const char* table() {
        return "12 4841 2 0.091554 1 0 0\n12 4CF0 2 0.030518 1 0 0\n12 4746 2 0.045777 1 0 0\n"
               "12 44F8 2 0.045777 1 -1000 0\n12 44EF 2 0.031281 1 -50 0\n12 44BB 1 1 1 0 0\n";
    }

    unsigned first() const { return background; }
    unsigned count() const { return first_word - background; }
    unsigned readings() const { return SPORT_RPM | SPORT_COOLANT | SPORT_OIL; }
    unsigned firstText() const { return first_word; }
    unsigned texts() const { return tiles; }
    const char* text(unsigned i) const { return i < tiles ? words_[i].text : ""; }
    const Feed* feed(unsigned i) const {
        static const Feed feeds[] = {{"engine.consumption", 1000, 1100, true}, {"sensors.fuel", 1000, 2000, true},
                                     {"sensors.battery", 1000, 2000, true}};
        return i < sizeof feeds / sizeof feeds[0] ? feeds + i : 0;
    }
    void deliver(unsigned i, const char* text, uint64_t ms) {
        if (i == 0) flow_.push(text, ms);
        else if (i == 1) tank_.read(text, "fuel", "tanklevel", 99, ms);
        else if (i == 2) battery_.read(text, "battery", 0, 100, ms);
    }
    void enter() {
        data_.enter(MOTOR_CHANNELS, table());
        flow_ = motor::Flow();
        tank_ = battery_ = motor::Level();
        now_ = 0;
    }
    void expire(uint64_t ms) {
        now_ = ms;
        data_.clock(ms);
    }
    unsigned wantedDids(uint64_t ms) const { return data_.wanted(ms); }
    void didReply(unsigned i, unsigned raw, uint64_t ms) { data_.reply(i, raw, ms); }
    void didRefused(unsigned i) { data_.refuse(i); }
    void select(const SportData& car, unsigned* ids) { draw(car, ids); }
    void blank(unsigned* ids) {
        enter();
        draw(SportData(), ids);
    }

private:
    static const diesel::Pace* paces() {
        static const diesel::Pace list[channels] = {{0, 5000}, {30000, 90000}, {0, 5000}, {1000, 8000},
                                                    {3000, 15000}, {3000, 15000}};
        return list;
    }

    void show(unsigned* ids, Tile tile, bool valid, double value, int digits, const char* unit, double full) {
        words_[tile].show(valid, value, digits, unit);
        const double part = !valid || value <= 0 ? 0 : value >= full ? 1 : value / full;
        ids[bar - background + tile] = bar_image + unsigned(part * bar_steps + 0.5);
    }
    void show(unsigned* ids, Tile tile, Channel channel, const char* unit, double full) {
        show(ids, tile, data_.has(channel), data_.value(channel), 0, unit, full);
    }

    void draw(const SportData& car, unsigned* ids) {
        ids[0] = background_image;
        ids[1] = split_image;
        ids[2] = state_image + diesel::regeneration(data_, request, filter_temperature);
        show(ids, engine_speed, (car.valid & SPORT_RPM) != 0, car.rpm, 0, "rpm", 5000);
        show(ids, boost, data_.has(manifold) && data_.has(ambient),
             (data_.value(manifold) - data_.value(ambient)) / 1000, 2, "bar", 2.5);
        show(ids, coolant_c, (car.valid & SPORT_COOLANT) != 0, car.coolant, 0, "\xB0" "C", 120);
        show(ids, oil_c, (car.valid & SPORT_OIL) != 0, car.oil, 0, "\xB0" "C", 130);
        show(ids, rail_bar, rail, "bar", 2000);
        show(ids, fuel_flow, flow_.known(now_), flow_.litres_per_hour(), 1, "L/h", 30);
        show(ids, filter_mbar, filter_pressure, "mbar", 100);
        show(ids, tank_l, tank_.known(now_), tank_.value, 0, "L", 70);
        show(ids, charge, battery_.known(now_), battery_.value, 0, "%", 100);
    }

    diesel::Replies<channels> data_;
    motor::Flow flow_;
    motor::Level tank_, battery_;
    uint64_t now_;
    diesel::Word words_[tiles];
};
}
#endif
