// SPDX-License-Identifier: GPL-3.0-only
// the DPF Monitor screen: the filter now, and its past regenerations behind a second button
#ifndef APPS_DPF_MONITOR_PAGE_MONITOR_HPP
#define APPS_DPF_MONITOR_PAGE_MONITOR_HPP
#include "platform/diesel/diesel.hpp"

namespace sport_page {
class DpfMonitor : public Screen {
public:
    enum Channel { soot, ash, distance, temperature, pressure, interval, request, count_done, burning_time, fuel,
                   time, mileage, channels = mileage + 4 };
    enum { background = 31, split_background, filter, state, first_word, tiles = 6, percent = tiles, history,
           words = history + 3 };
    enum { monitor_image = 55000, split_image = 55002, filter_image = 55010, filter_steps = 20,
           no_filter = filter_image + filter_steps + 1, state_image = 55040 };

    DpfMonitor() : data_(paces()), statistics_(false) { data_.enter(0, table()); }

    // DID, bytes and scale are the same in every DDE7 and DDE8 table
    static const char* table() {
        return "12 44BE 2 0.015259 1 0 0\n12 44BD 2 0.015259 1 0 0\n12 44BF 4 1 1000 0 0\n"
               "12 44EF 2 0.031281 1 -50 0\n12 44F8 2 0.045777 1 -1000 0\n12 44C7 2 1 1 0 0\n12 44BB 1 1 1 0 0\n"
               "12 44B8 2 1 1 0 0\n12 44A9 2 23.002976 3600 0 0\n12 44BC 2 0.01 1 0 0\n12 44B7 4 1 3600 0 0\n"
               "12 44D1 4 1 1000 0 0\n12 44D2 4 1 1000 0 0\n12 44D3 4 1 1000 0 0\n12 44D4 4 1 1000 0 0\n";
    }

    unsigned first() const { return background; }
    unsigned count() const { return first_word - background; }
    unsigned readings() const { return 0; }
    unsigned firstText() const { return first_word; }
    unsigned texts() const { return words; }
    const char* text(unsigned i) const { return i < words ? words_[i].text : ""; }
    unsigned firstPress() const { return 40; }
    unsigned presses() const { return 2; }
    void press(unsigned i, uint64_t) { statistics_ = i == 1; }
    void enter() {
        data_.enter(0, table());
        statistics_ = false;
    }
    void expire(uint64_t ms) { data_.clock(ms); }
    unsigned wantedDids(uint64_t ms) const { return data_.wanted(ms); }
    void didReply(unsigned i, unsigned raw, uint64_t ms) { data_.reply(i, raw, ms); }
    void didRefused(unsigned i) { data_.refuse(i); }

    void select(const SportData&, unsigned* ids) { draw(ids); }
    void blank(unsigned* ids) {
        data_.enter(0, table());
        statistics_ = false;
        draw(ids);
    }

private:
    typedef diesel::Replies<channels> Data;

    static const diesel::Pace* paces() {
        static const diesel::Pace list[channels] = {
            {3000, 20000}, {30000, 90000}, {10000, 40000}, {2000, 15000}, {2000, 15000}, {30000, 90000}, {2000, 15000},
            {30000, 90000}, {30000, 90000}, {30000, 90000}, {30000, 90000},
            {30000, 90000}, {30000, 90000}, {30000, 90000}, {30000, 90000}};
        return list;
    }

    void show(unsigned word, Channel channel, int digits, const char* unit) {
        words_[word].show(data_.has(channel), data_.value(channel), digits, unit);
    }

    void draw(unsigned* ids) {
        for (unsigned i = 0; i < words; ++i) words_[i].clear();
        ids[0] = monitor_image + statistics_;
        ids[1] = split_image + statistics_;
        ids[2] = no_filter;
        ids[3] = state_image + diesel::regeneration(data_, request, temperature);
        if (statistics_) past();
        else ids[2] = now();
    }

    // the soot mass at which the picture of the filter is full
    unsigned now() {
        const double full_g = 45;
        show(0, soot, 1, "g");
        show(1, ash, 1, "g");
        show(2, distance, 0, "km");
        show(3, temperature, 0, "\xB0" "C");
        show(4, pressure, 0, "mbar");
        show(5, interval, 0, "km");
        const double load = data_.value(soot) / full_g * 100;
        words_[percent].show(data_.has(soot), load, 0, "%");
        if (!data_.has(soot)) return filter_image;
        return filter_image + (load >= 100 ? unsigned(filter_steps) : unsigned(load * filter_steps / 100 + 0.5));
    }

    void past() {
        show(0, count_done, 0, "");
        show(1, burning_time, 1, "h");
        show(2, fuel, 1, "l");
        show(3, time, 1, "h");
        show(4, interval, 0, "km");
        show(5, mileage, 0, "km");
        // the control unit keeps the mileage of each regeneration, zero where there was none yet
        for (unsigned i = 0; i < 3; ++i) {
            const double later = data_.value(mileage + i), earlier = data_.value(mileage + i + 1);
            const bool known = data_.has(mileage + i) && data_.has(mileage + i + 1) && earlier > 0 && later > earlier;
            words_[history + i].show(known, later - earlier, 0, "km");
        }
    }

    Data data_;
    bool statistics_;
    diesel::Word words_[words];
};
}
#endif
