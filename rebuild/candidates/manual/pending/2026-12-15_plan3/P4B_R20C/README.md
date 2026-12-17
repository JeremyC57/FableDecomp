# Kit P4B_R20C (truth fix, STL-R2): 0x006F5C10 takes FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, so the `_Rb_global<bool>::_M_decrement` copy its 30 Option S includers carry grades EQ

Agent B, PLAN5 round 20 (brief work order item 3; coordinator ruling STL-R2, PLAN4 6.4: its own truth-fix kit, never folded).
Measurement and kit inputs: `$S/p4b/r20/c/meas.py` (compiles every includer with HEAD's text and with the define), `r20/c/cmp.py`
(per-object COMDAT diff), kit assembled by hand (no rename).

## Change
- One line in `rebuild/src/compiled/00/6f/CCreatureActionBase_StatRegisterClass_006f5c10.cpp`: `#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY`
  (after `FABLE_RETAIL_STLP_MAP`; the lane text `$S/p4b/stl4/port/006f5c10.cpp` of round 8 carries the same line). It selects
  stlport/fable_map.h's existing opt-in body of `std::_Rb_global<bool>::_M_decrement` (the retail 57-byte form at 0x004294E2).
- Owners (OWNERS.tsv, 31): 0x006F5C10 and the 30 landed rows whose source includes it verbatim (Option S; `grep -rl
  CCreatureActionBase_StatRegisterClass_006f5c10 rebuild/src`), each with its own `// Leaf:` symbol. ROWS.txt empty (no row link).
- Measured (head/new objects of all 30 includers): 13 objects are byte-identical (7c OBJEQ_RENAME PASS, 0 map lines); in the other 17
  and in 0x006F5C10 itself, the only differing COMDAT is `?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z`.
  Those 18 owners carry a LEAFEQ.tsv line (own leaf, no map): every leaf is equal (7d LEAFEQ PASS).
- pk_all: the `_M_decrement` copy (home 0x004294E2) is NEQ in 18 HEAD objects (64 vs 57 bytes) and EQ in all 18 new objects; the kit
  gains no NEQ (EQ 828, NOADDR 1152, NEQ 0).

## Tracker moves: EXPECTED_MOVES.tsv
0 (dry run with the 31 owners; gain_spelling 0). A truth fix: it removes 18 NEQ debt copies of one pick-any COMDAT and unblocks rows whose
TU includes 0x006F5C10 (E1 cluster (b), per the STL-R2 ruling); no naming move by itself.

## Gate
Gated at a2740af5b8 (`$S/gate_slot.sh bash gate20.sh P4B_R20C OUT`): `KIT_P4B_R20C_GATES_PASS` (425 s; log `logs/gate.log`).
- Step 1: include gate (every includer an owner). Step 4: 31 / 31 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf).
- Step 5: pk_all NEQ 0 gained; no-home copies gained 0. Step 6: vtgate2 18 objects with a vftable, 18 OK. Step 6b: 0 new selves.
- Step 7c: 13 OBJEQ_RENAME PASS; 7d: 18 LEAFEQ PASS; 7b owner link LNK2005 / LNK1169 gained 0. Step 8: moves 0 = expected 0.
- No T3 lines, no table changes, no other repo file.

## Landing
- **Queue subject:** `fix: 0x006F5C10 takes the retail _Rb_global<bool>::_M_decrement body (STL-R2 truth fix): the copy its 31 owner objects carry grades EQ, 18 NEQ debt copies gone, 0 tracker moves (PLAN5 kit P4B_R20C)`
- **Body:** `One opt-in define in 0x006F5C10 selects fable_map.h's existing retail _M_decrement body. All 30 Option S includers are owners: 13 objects are byte-identical, the other 17 and 0x006F5C10 differ only in that COMDAT (leaf equal), which now matches retail 0x004294E2.`
