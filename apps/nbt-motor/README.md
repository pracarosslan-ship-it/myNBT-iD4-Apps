<!-- SPDX-License-Identifier: GPL-3.0-only -->
<!-- nine live readings of a diesel on one page -->

# NBT Motor

**Vehicle information > NBT Motor** shows engine speed, boost, temperatures, rail pressure, consumption, filter
pressure, fuel and battery on one page, and above them whether the particulate filter is regenerating.

![The NBT Motor page](../../docs/images/nbt-motor.png)

Let **Detect control units** in the Apps Manager find the engine table, or choose it there: boost and rail pressure are
scaled differently from engine to engine. **Running** is derived as in the [DPF Monitor](../dpf-monitor/README.md). The page has not been tested on a car.

Build it with `python -B apps/nbt-motor/build.py`; `--resources` needs no QNX and is enough for
`python -B apps/nbt-motor/panel/test_panel.py`.
