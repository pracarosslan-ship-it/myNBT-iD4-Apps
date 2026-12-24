<!-- SPDX-License-Identifier: GPL-3.0-only -->
<!-- the state and history of a diesel particulate filter -->

# DPF Monitor

**Vehicle information > DPF Monitor** shows the particulate filter of a diesel. **Monitor** has the values of the
moment, **Statistics** the past regenerations. The page only reads; it cannot start a regeneration.

![The DPF Monitor page](../../docs/images/dpf-monitor.png)

- The load is the soot mass of the engine control unit as a share of 45 g. That limit is an assumption, not a value
  of the car.
- **Running** means that a regeneration is requested and the exhaust before the filter has at least 450 °C. The car
  gives no state of its own here, so this is derived too.

The addresses in `reader/files.cpp` come from the tables D72N47A0, D73N57A0, D73N57E0, D70BX7A0, D75BX7A0 and D83BX7C0.
The page has not been tested on a car.

Build it with `python -B apps/dpf-monitor/build.py`; `--resources` needs no QNX and is enough for
`python -B apps/dpf-monitor/panel/test_panel.py`.
