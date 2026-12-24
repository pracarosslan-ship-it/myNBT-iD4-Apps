// SPDX-License-Identifier: GPL-3.0-only
// distinguish the DPF Monitor page from other Sport pages
const { sportIdentity } = require('#nbt/sport-identity');
const paths = require('./paths');

const page = ['<pluginApps>', 'text="DPF Monitor"', '</pluginApps>'];
const styles = {
  basic: { marks: ['<imageIdModel id="31" imageId="55000"', '<image id="131" model="31">'],
    ranges: [[55000, 55003], [55010, 55031], [55040, 55043]] },
};
const validateIdentity = sportIdentity(paths, { label: 'a DPF Monitor', etch: '228', page, menu: 'DPF Monitor', styles });

module.exports = { validateIdentity };
