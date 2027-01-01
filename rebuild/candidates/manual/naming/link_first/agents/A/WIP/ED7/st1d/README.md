# C_STRONG_1D: the two safe-region functions of CTCHeroStats use the shared bodies

Two rows, both proven by the builder: 0x0057DE57 `PrepareToKickHeroToMostRecentSafeRegion` and its neighbour 0x0057DF85 `KickHeroToMostRecentSafeRegion`. Both keep their bytes and their call targets. One shared header gets a switch, one catalog line changes. No new row, no name move, no asm, no volatile.

**Real faults of the head, cured here**

- **0x0057DE57** held a strong `GetPFirstLeafThing` of 74 bytes (home 0x005800D6, 91 bytes), and wrong copies of the list iterator constructor 0x0041C780 and the tree iterator comparison 0x0041C830.
- **0x0057DF85** uses a copy of 0x005800D6 of its own, 72 bytes: the combined filter is called there, and expanded in Fable.exe. Four small functions differ too: `CGameEvent(long)` 0x004159B0, the list iterator functions 0x0041C7A0 and 0x0041C7C0, and 0x0041C830.
- In the kit's objects every function that has an address is equal to Fable.exe, 7 in the first and 10 in the second (logs/control/copies_head_and_kit.txt).

0x0057DF85 was not in my first plan. Step 6b of the first build found its copy, and account A claimed the row.

## What needs reading

- **Header switch FABLE_RETAIL_CTCHEROSTATS_PREPARETOKICK** in engine/CTCHeroStats.h (agreed by account A), off by default: one declaration, non-virtual, with its address like its neighbours. The name is that of FableWin.pdb (tc_hero_stats.cpp 2067-2102). `--headers` read 248 rows that include the header; only 0x0057DE57 differs.
- **Catalog line of 0x0057DE57**: CompilerFlags from `/O2 /Oy /W3 /O1 /Oy-` to `/O2 /Oy /W3`. Those are the base flags of verify_and_land.py; 64 landed rows have the same value. The field stays because catalog_edits.py does not delete a CompilerFlags field. 0x0057DF85 keeps its /GS.
- **Size pragma behind the headers** in both rows: the functions are size bodies in Fable.exe, the shared iterators and `CGameEvent(long)` are not.
- **0x0057DE57**: local classes are gone. The form `if (...) { } else {` stays, because the bytes need it. `GetPFirstLeafThing` goes from strong to pick-any; it is a template of thing_search_tools.hpp 398-413 (FableWin.pdb). 6b finds its copy, the home's and that of 0x0057DF85 identical.
- **0x0057DF85**: one more switch that exists already (FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE), nothing else.
- The verifier's check on the two sources and the two tests gives no SHARED_HEADER_AVAILABLE note. The objects also hold inline functions without an address; none of them is reached from a row's own function.

## Tests

- 0x0057DE57: new test, 20,000 cases on the row's own object.
- 0x0057DF85: the landed test held a copy of the function and tested that; it never ran the row's object. The copy is out, and five linker lines map names whose access letter the test changes. The 11,520 cases are the old ones and pass with the head's object too.
- Wrong variants (logs/variants.txt): 9 of 9 rejected for 0x0057DE57, 16 of 16 for 0x0057DF85.

## Results

- builder, at 584e236673: 2 rows proven, 0 self respellings, 0 table lines, 0 lines left
- strict leaf and headers: 2 of 2 RELOCATION_MATCH with PASS
- tests: 2 of 2 PASS
- 3d: orphan_check rc 0
- 6: 73 references, 0 bad; no class table in either object
- 6b: 0 clashes, 0 debts of the head, 1 name from strong to pick-any, 2 identical pick-any copies
- 7b: 0 duplicate lines, 2 at the head; gained 0
- package gate PASS, pre-check PASS

Hand-written file: CATALOG_EDITS.tsv, one line. The builder ran twice, each time with a local commit that held only this line (b3f373cf22, then 4c1e7c78b3). Both are taken back and were never pushed.

## Not checked

- No full link and no run of the game.
- The test of 0x0057DF85 has a part for other compilers (without _MSC_VER). It relied on the copy of the function that is gone; I did not build it that way.
- The behaviour tests use stand-ins for what the functions call, not Fable.exe in the emulator.

## Landing

- Queue subject: `land: the two safe-region functions of CTCHeroStats use the shared bodies`
- Body: `PrepareToKickHeroToMostRecentSafeRegion stood on local classes and brought a shortened strong copy of the marker search 0x005800D6; its neighbour KickHeroToMostRecentSafeRegion used a differing copy as well. Both take the shared template and iterator bodies now, equal to Fable.exe. Both functions keep their bytes and call targets.`
