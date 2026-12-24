<!-- SPDX-License-Identifier: GPL-3.0-only -->
<!-- what the diesel pages share -->
# Diesel pages

`diesel.hpp` keeps the decoded replies of a diesel control unit (DDE) and drops old ones. `panel/tiles.py` draws the
tiles of `apps/dpf-monitor` and `apps/nbt-motor`, so both look alike.

The regeneration state is derived, no DID reports it directly:

| Shown | DID `44BB` (Regenerationsanforderung) | Temperature before the filter `44EF` |
|---|---|---|
| not running | 0 | any |
| requested | not 0 | below 450 °C or missing |
| running | not 0 | 450 °C and more |

The DIDs and scales come from the tables D72N47A0, D73N57A0, D73N57E0, D70BX7A0, D75BX7A0 and D83BX7C0.
