# K_THINGOFFSET three searches read CThing eight bytes too far: READY, 3 rows; graded and tested 2026-12-23 (SR29)

Three rows whose own copy of `CThingSearchTools::GetPBestThing` reads the wrong bytes of CThing. This is a behaviour fault, not only a name: with the row's object linked first, the wrong copy runs. It closes no name of the original lists by itself; K_SCANINCL (home 0048bc40) needs it first. No header edit, nothing needed before it.

- **00917050** GetPNearestFreeLogPile, **009170b0** GetPNearestBonfire, **009652c0** CAIStateGroup_RecoverStealableItem::FindPTargetPoint. Their local CThing derives from CBaseObject (8 bytes) and then has `_pad04[0x14]`, so UID stands at +0x20 and not at +0x18, the type flags at +0x74 and not at +0x6C, and the state byte at +0x99 and not at +0x91. The row's own code touches none of these members, so the row matched all the same.
- Change: `_pad08[0x10]` for `_pad04[0x14]`, one line per row.

Copies cured (all used by the row or by that copy): GetPBestThing EQUAL to 00916f30, 00916fc0 and 00965180; CThing::IsIncludedInThingScans (33 bytes, unused) now reads +0x91; IsThingOfType reads +0x6C. RS4's list calls the three GetPBestThing copies "same", but with all_blocks_run = no: that verdict is wrong (told to SR28).
The same local CThing stands in 0093b1d0 00958770 0091b190 00929f10; no byte of their objects depends on it, so they stay.
To claim: 00917050 009170b0 009652c0. B7's kit k7ab binds a name in the first two but does not edit their sources.

Rows (3):

- 00917050 `<plans>/src4/K_THINGOFFSET/00917050.cpp`: RELOCATION_MATCH; test PASS; self stays
- 009170b0 `<plans>/src4/K_THINGOFFSET/009170b0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 009652c0 `<plans>/src4/K_THINGOFFSET/009652c0.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (0): .

Lines table: `<plans>/K_THINGOFFSET_lines.tsv` (3 self, 3 source, 3 test, 3 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
