// SPDX-License-Identifier: GPL-3.0-only
// decoded diesel control unit replies that expire, and the regeneration state made from them
#ifndef PLATFORM_DIESEL_DIESEL_HPP
#define PLATFORM_DIESEL_DIESEL_HPP
#include "platform/sport-channels/sport-channels.hpp"
#include "platform/sport-page/screen.hpp"
#include "platform/sport-page/value.hpp"

namespace diesel {
// how often a value is asked for and how long a reply is shown
struct Pace { unsigned every_ms, keep_ms; };

template<unsigned size> class Replies {
public:
    explicit Replies(const Pace* paces) : paces_(paces), refused_(0), now_(0) {}

    // path: the channels file of an install, or null; table: the same lines, used without a valid file
    void enter(const char* path, const char* table) {
        if (!sport::readChannels(path, scales_, size)) sport::parseChannels(table, scales_, size);
        refused_ = 0;
        now_ = 0;
        for (unsigned i = 0; i < size; ++i) {
            stamps_[i] = 0;
            values_[i] = 0;
            if (!scales_[i].present) refuse(i);
        }
    }
    void clock(uint64_t ms) { now_ = ms; }
    unsigned wanted(uint64_t ms) const {
        unsigned mask = 0;
        for (unsigned i = 0; i < size; ++i)
            if (!(refused_ & (1u << i)) && !recent(ms, stamps_[i], paces_[i].every_ms)) mask |= 1u << i;
        return mask;
    }
    void reply(unsigned i, unsigned raw, uint64_t ms) {
        if (i >= size || !scales_[i].present) return;
        values_[i] = sport::scaled(scales_[i], raw);
        stamps_[i] = ms;
    }
    void refuse(unsigned i) {
        if (i < size) refused_ |= 1u << i;
    }
    bool has(unsigned i) const { return stamps_[i] && recent(now_, stamps_[i], paces_[i].keep_ms); }
    double value(unsigned i) const { return values_[i]; }

private:
    const Pace* paces_;
    sport::ChannelScale scales_[size];
    double values_[size];
    uint64_t stamps_[size];
    unsigned refused_;
    uint64_t now_;
};

enum Regeneration { unknown, idle, requested, running };

// the request stays set until the filter is hot; no driving without a regeneration heats its inlet this far
template<unsigned size> Regeneration regeneration(const Replies<size>& data, unsigned request, unsigned temperature) {
    const double burning_c = 450;
    if (!data.has(request)) return unknown;
    if (data.value(request) == 0) return idle;
    return data.has(temperature) && data.value(temperature) >= burning_c ? running : requested;
}

// a number and its unit as iDrive draws them, or a dash
struct Word {
    char text[sport_page::word_size];
    Word() { clear(); }
    void clear() { text[0] = 0; }
    void show(bool valid, double value, int digits, const char* unit) {
        if (!valid) {
            snprintf(text, sizeof text, "-");
            return;
        }
        // no minus in front of a zero
        if (value < 0 && value > (digits == 2 ? -0.005 : digits == 1 ? -0.05 : -0.5)) value = 0;
        snprintf(text, sizeof text, "%.*f %s", digits, value, unit);
    }
};
}
#endif
