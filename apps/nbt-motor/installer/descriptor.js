// SPDX-License-Identifier: GPL-3.0-only
// Apps Manager entry point for the NBT Motor page
const { sportDescriptor } = require('#nbt/sport-status');
const { loadPayload, validatePayload } = require('./payload');
const channels = require('./channels');
const paths = require('./paths');

module.exports = sportDescriptor(paths, loadPayload, validatePayload, channels, { units: false });
