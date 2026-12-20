# LF5_GATHERPT_1: CTCGatherPointBuilding::IsPointInside defines its PDB name instead of the shared Run@T stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_GATHERPT_1.tsv`, `logs/edits.patch`). Built at 09835f3a6f. Gated at 09835f3a6f: `KIT_LF5_GATHERPT_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x007FFD40 `?IsPointInside@CTCGatherPointBuilding@@MBE_NABVC3DVector@@@Z` (was `?Run_0082d000@Sub@@QAEXXZ`).

**Headers.** None changed. A local CTCGatherPointBuilding over the shared engine/CTCGatherPointBase.h (no shared header models the derived class), with the Ego_r.pdb member POwner and the PDB access.

**Row.** CTCGatherPointBuilding::IsPointInside 0x007FFD40: `mov ecx,[ecx+1Ch] ; jmp` to CThingBuilding::IsPointInside (landed 0x0082D000 with that PDB spelling), written as `return POwner->IsPointInside(point);`. RELOCATION_MATCH.
**Name.** The retail vftable of CTCGatherPointBuilding holds 0x007FFD40 at slot 28 and 0x007FFD50 at slot 29; Ego_r's CTCGatherPointBuilding::IsPointInside 0x007F33D0 is followed by CTCGatherPointBuilding::Init 0x007F33E0, and engine/CTCGatherPointBase.h declares slot 28 IsPointInside (pure) / slot 29 Init. The map's CAND (?GlobalUpdate@CTCBase) is wrong.
**Finding (not in this kit).** 0x007FFD50 (landed as CTCGatherPointBuilding::vfunc_29) is CTCGatherPointBuilding::Init (slot 29, Ego_r 0x007F33E0), and 0x007FFD60 (CTCGatherPointRadialArea::vfunc_28) is CTCGatherPointRadialArea::IsPointInside (slot 28 of 0x012422E4, Ego_r 0x007F33F0): placeholder names to respell, not link-breaking.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (1).** a group-1 collision (C_strong, C_shared_spelling_head) on the made-up stand-in ?Run@T@@QAEXXZ: it stops defining it and defines its PDB spelling; its callee binding moves from ?Run_0082d000@Sub@@QAEXXZ to the PDB spelling 0x0082D000 defines (HAND_ADD, 1 line).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 007ffd40 standin -> agree_pdb; 0082d000 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCGatherPointBuilding::IsPointInside defines its PDB name instead of the shared Run@T stand-in, 1 rows, 2 tracker moves (LF3 kit LF5_GATHERPT_1)`
- Body: `The building gather point's containment test takes its PDB name. Built at 09835f3a6f: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
