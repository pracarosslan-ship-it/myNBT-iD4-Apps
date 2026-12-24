// SPDX-License-Identifier: GPL-3.0-only
// the values NBT Motor reads, in the order of its reader table in reader/files.cpp
const { sportChannels } = require('#nbt/sport-channels');

module.exports = sportChannels(['boost_abs', 'ambient', 'rail_bar', 'dpf_pressure', 'dpf_temperature', 'dpf_request'],
  { '12': 'D73N57A0' });
