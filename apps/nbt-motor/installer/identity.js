// SPDX-License-Identifier: GPL-3.0-only
// distinguish the NBT Motor page from other Sport pages
const { sportIdentity } = require('#nbt/sport-identity');
const paths = require('./paths');

const page = ['<pluginApps>', 'text="NBT Motor"', '</pluginApps>'];
const styles = {
  basic: { marks: ['<imageIdModel id="31" imageId="55000"', '<image id="131" model="31">'],
    ranges: [[55000, 55001], [55010, 55060], [55070, 55073]] },
};
const validateIdentity = sportIdentity(paths, { label: 'an NBT Motor', etch: '229', page, menu: 'NBT Motor', styles });

module.exports = { validateIdentity };
