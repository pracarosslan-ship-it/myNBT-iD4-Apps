// SPDX-License-Identifier: GPL-3.0-only
// fuel flow, tank and battery from iDrive's car data
#ifndef APPS_NBT_MOTOR_PAGE_CAR_HPP
#define APPS_NBT_MOTOR_PAGE_CAR_HPP
#include "platform/sport-page/value.hpp"

namespace motor {
struct Level {
    int value;
    uint64_t stamp;
    Level() : value(0), stamp(0) {}
    void read(const char* text, const char* key, const char* member, int most, uint64_t ms) {
        int64_t raw;
        stamp = 0;
        if (!sport_page::cds::thousandths(text, key, member, raw) || raw < 0 || raw > most * 1000) return;
        value = int((raw + 500) / 1000);
        stamp = ms;
    }
    bool known(uint64_t now) const { return stamp && recent(now, stamp, 5000); }
};

// iDrive counts the fuel used in microlitres, in 16 bits, about once a second
class Flow {
public:
    Flow() : count_(0) {}
    void push(const char* text, uint64_t ms) {
        const unsigned gap_ms = 1600, most_step = 60000;
        Level next;
        next.read(text, "consumption", 0, 65535, ms);
        if (count_ && (ms <= last().stamp || !recent(ms, last().stamp, gap_ms))) count_ = 0;
        // a step this large is a counter that went back
        if (count_ && ((next.value - last().value) & 0xffff) > most_step) count_ = 0;
        if (!next.stamp) {
            count_ = 0;
            return;
        }
        if (count_ == size) {
            memmove(samples_, samples_ + 1, (size - 1) * sizeof samples_[0]);
            --count_;
        }
        samples_[count_++] = next;
    }
    bool known(uint64_t now) const {
        return count_ > 1 && recent(now, last().stamp, 2500) && last().stamp - samples_[0].stamp >= 1800;
    }
    double litres_per_hour() const {
        if (count_ < 2) return 0;
        unsigned used = 0;
        for (unsigned i = 1; i < count_; ++i) used += (samples_[i].value - samples_[i-1].value) & 0xffff;
        return used * 3.6 / double(last().stamp - samples_[0].stamp);
    }

private:
    enum { size = 5 };
    const Level& last() const { return samples_[count_ - 1]; }
    Level samples_[size];
    unsigned count_;
};
}
#endif
