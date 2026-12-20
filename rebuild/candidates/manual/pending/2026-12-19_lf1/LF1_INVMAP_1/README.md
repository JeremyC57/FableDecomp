# LF1_INVMAP_1: CTCInventoryMap::FakeClosingScreenPC defines its PDB name instead of the Close stand-in, and CTCInventory::ClosePCMapMenu calls it

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_INVMAP_1.tsv`, `logs/edits.patch`). Built at 6c5509f184. Gated at 6c5509f184: `KIT_LF1_INVMAP_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x005FAD30 `?FakeClosingScreenPC@CTCInventoryMap@@QAEXXZ` (was `?Close@@YIXPAUS@@@Z`).

**Headers.** engine/CTCInventoryMap.h: guarded opt-in FABLE_RETAIL_CTCINVENTORYMAP_FAKECLOSINGSCREENPC (declaration only, public).

**Body.** Clears MapList +0x214 and pmap_real +0x188 (FABLE_RETAIL_CTCINVENTORYMAP_MAPMEMBERS).
**Folded binder.** 0x00584FE3 CTCInventory::ClosePCMapMenu calls it on the shared header class.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x005FAD30 (`CWADFile::Close` -> `CTCInventoryMap::FakeClosingScreenPC`).

**Link items cleared (1).** 0x005FAD30 (C_strong): it stops defining the shared stand-in `Close` spelling and defines its PDB spelling, which the binder 0x00584FE3 calls.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 005fad30 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCInventoryMap::FakeClosingScreenPC defines its PDB name instead of the Close stand-in, and CTCInventory::ClosePCMapMenu calls it, 1 rows, 1 tracker moves (LF1 kit LF1_INVMAP_1)`
- Body: `CTCInventoryMap::FakeClosingScreenPC 0x005FAD30 takes its PDB name; CTCInventory::ClosePCMapMenu 0x00584FE3 binds it. Built at 6c5509f184: 1 moves expected (split_unknown -> agree_pdb).`
