// SPDX-License-Identifier: GPL-3.0-only
// offline checks for the DPF Monitor payload, its files on the head unit and its settings
const assert = require('node:assert/strict');
const fs = require('node:fs/promises');
const { tmpdir } = require('node:os');
const { join } = require('node:path');
const { test } = require('node:test');
const { discoverApps } = require('#main/apps');
const { FakeHeadUnit } = require('#tools/fake-head-unit');
const { elf } = require('#tools/fake-payload');
const { helper, logger, zip } = require('#tools/fake-sport');
const app = require('../descriptor');
const { DIRECTORY, LIBRARY, MANIFEST, PAYLOAD } = require('../paths');
const { stage } = require('../stage');
const quiet = () => {};
const xml = '<pluginApps><pluginApp text="DPF Monitor"><imageIdModel id="31" imageId="55000"/>' +
  '<image id="131" model="31"></image></pluginApp></pluginApps>';

async function setup(t) {
  const root = await fs.mkdtemp(join(tmpdir(), 'dpf-monitor-'));
  t.after(() => fs.rm(root, { force: true, recursive: true }));
  const unit = new FakeHeadUnit(join(root, 'unit'));
  await unit.seed();
  const images = {};
  for (const [first, last] of [[55000, 55003], [55010, 55031], [55040, 55043]]) {
    for (let id = first; id <= last; ++id) images[id + '.png'] = Buffer.from('89504e470d0a1a0a', 'hex');
  }
  await fs.copyFile(join(__dirname, '../../page', MANIFEST), join(root, MANIFEST));
  await fs.writeFile(join(root, 'DpfMonitor.xml'), xml);
  await fs.writeFile(join(root, 'DpfMonitor_ALL_Texts.zip'), zip({ 'de.txt': '100000=de\n1=DPF Monitor\n2=DPF Monitor\n' }));
  await fs.writeFile(join(root, 'DpfMonitor_ALL_Images.zip'), zip(images));
  await fs.writeFile(join(root, 'nbt_sport'), helper('dpf-monitor'));
  await fs.writeFile(join(root, 'nbt_log'), logger());
  await fs.writeFile(join(root, LIBRARY), Buffer.concat([elf(['pluginAppInfo'], ['app_export', 'core_export']),
    Buffer.from('DpfMonitor\0dpf-monitor-want\0_ZN3bmw9PluginApp11updateModelEjRKNS_7ImageIDE\0')]));
  await fs.writeFile(join(root, 'symbols.txt'), 'libAppFramework.A.so app_export\nlibCoreFramework.A.so core_export\n');
  const target = join(root, 'staged');
  await stage(root, target);
  const { providers, files } = await app.loadPayload(target, true);
  const remote = app.remote(unit);
  const install = settings => app.install(remote, providers, files, quiet, undefined, settings);
  return { directory: unit.path(DIRECTORY), unit, remote, install, files };
}

test('Apps Manager lists DPF Monitor and packages its preview', async () => {
  const root = join(__dirname, '../../../..');
  const entry = discoverApps(root).get('dpf-monitor');
  assert.equal(entry.name, 'DPF Monitor');
  const { image } = require('../../app.json');
  assert.ok(require(join(root, 'package.json')).build.files.includes(image));
  await fs.access(join(root, image));
});

test('DPF Monitor installs its own files and removes all of them', async t => {
  const { directory, remote, install, files } = await setup(t);
  await install();
  for (const name of PAYLOAD) assert.deepEqual(await fs.readFile(join(directory, name)), files[name]);
  assert.ok((await app.status(remote, quiet)).flags.armed);
  await app.uninstall(remote, quiet);
  await assert.rejects(fs.stat(directory), { code: 'ENOENT' });
});

test('files of another app stop the installation before the first command', async t => {
  const { unit, install, files } = await setup(t);
  const good = { ...files };
  files[MANIFEST] = Buffer.from(good[MANIFEST].toString().replace('<id>228</id>', '<id>224</id>'));
  await assert.rejects(install(), /is not a DPF Monitor file/);
  files[MANIFEST] = good[MANIFEST];
  files.nbt_sport = helper('g-force');
  await assert.rejects(install(), /Invalid nbt_sport: wrong helper/);
  assert.deepEqual(unit.sent, []);
});
