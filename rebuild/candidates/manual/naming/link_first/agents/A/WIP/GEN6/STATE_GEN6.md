# STATE_GEN6 (generated and SDK names lane, successor of GEN5), started 2026-12-23
Paths: L = lane folder, KEEP = this folder. Tools here are copies of L/*.py.
## GEN_CTR_1 (in work): reconstruction of the lost row list
- The list and its name scheme are in no file. Rebuilt from Fable.exe: 41 concrete libpk list tables (lists.py / tiers.py): constructor, destructor, deleting destructor,
  middle-class destructor (7 bytes, self ??1T@@QAE@XZ) and its deleting destructor, two unwind funclets each.
- Precedent: the CSegment rows of GEN_LIST_1 (libpk/CSegmentFile.h, PKCTRKeyedList.h).
- mkrows.py -> GEN_CTR_1_ROWS.tsv: 290 rows = 41 families of 7 (each concrete table pairs with exactly one middle table, read from the unwind funclets) + 3 rotations; 48 are not open in the tracker (binders).
- Asked main 01:3x: class name for the middle tables without typed comparators (recommend PKCTRKeyedList_<table> / PKCTRUnkeyedList_<table>, generated:link-only); claims in CLAIM_REQUEST.txt.
- Order: thinneed.py, then pilot = CListItem family (012b1b78, 012b1c40, 012b1d50, 012b1d98), then the other families in parts, cut along families. Census cache must be DONE (all five logs) before prep / proofs.
- MAIN 2026-12-23 01:5x, new order: (1) NE3_SAL_MIXER_1 + GEN_SDK_3 together (tell NE4 and main which rows are taken from NE3.txt); (2) open link data: 00cb2820 gSkinIME, 009d9c80 LibraryStateBlockFunctions,
  01229480/0121e260, 01229e20, 0122a460 AutoTinyReverseLoopObjects, 00c4c8b0 g_slaveClass_0139ca38 (check HEAD first); (3) LK2's new open list; (4) GEN_CTR_1 and the rest.
- RULING GEN_CTR_1: PKCTRKeyedList_<table> / PKCTRUnkeyedList_<table>, generated:link-only; typed tables keep PKCTRKeyedList<...>; slot_name_check clean; one address per name; concrete classes keep CVtable_<table>. Claims granted.

## Findings of order items 1 and 2 (01:30 UTC, checked at 7b8a205111)
Item 2
- 01229480 / 01229e20 / 0122a460 are the atexit destructors (`_$E2`) of the statics that 0121e260 (CTCWife::WifeAppearanceDialogueGroupStemNames), 0121f2d0 (CTCFireheartMinigame::BlockNames) and 01221d20 (CAIStateGroup_OpinionReactionRoot::Behaviours) define. Fix: Option S thin rows that include the initializer's source, leaf `_$E2` (precedents 012294a0, 0122a890). Old binding to drop: AutoTinyReverseLoopTarget::Invoke 0099eae0 and three g_AutoTinyReverseLoopObjects_*.
- gSkinIME (013ac708): no row fault; the tool must take 0x00404040 at +4 (symbolColor) as a number from the declared type. For LK2.
- LibraryStateBlockFunctions (01396510, 7 pointers): points at five 4-byte statics 01396530..01396540 = StateBlockFunctionSolid / AlphaAdditive / AlphaMultiply / AlphaBoolean / AlphaText (FableWin.pdb, dynamic initializer names). A test compile (t/a.cpp) shows VC7.1 initialises table and statics statically, table first, statics behind it, as retail. So one row's TU can define all of it (engine/CStateBlockFunction*.h exist, opt-in macros).
- g_slaveClass_0139ca38: a static PKRASlaveObject-like object with vtable 012b93dc (inline ctor 00c62f50 stores it; PassToSlave 00c62e60 is a slot). It is the callback handed to ReadBlocks: rows 00c4c8b0, 00c4cab0 (00c4cab0 in NE3.txt).
Item 1
- The 0139c988 block is g_SalCaps (engine/CodaCaps.h), 012b5ad8 = SAL_DefaultCaps, 0143bb58 = CODA (engine/CCodaContext.h), 0143bc2c = g_pSal, 0143bc00 = CODA_Buffers, 0143bdb0 = g_OpenAL. Rows with other names: 00c448a0 00c4d340 00c43910 00c449c0 00c418c0 00c3e260 00c3f110 00c448d0 00c43390 (block); 00c336a0 00c33600 00c44360 00c33670 00c334d0 00c43390 00c3dde0 00c3cd00 (CODA); 00c57460 (g_OpenAL).
