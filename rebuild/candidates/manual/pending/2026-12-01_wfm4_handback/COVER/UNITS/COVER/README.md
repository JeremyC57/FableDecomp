# WM4COVER unit run COVER (1 row, 1 unit): owner 0x0097B3F0 CCreatureAction_JumpOutFromCover ctor, ported onto the header's inline body

Lock owner WM4COVER (released at hand-back). Land this run dir with land_all first. Then land the NEW row 0x0097A1B0 (../../NEW) with
verify_and_land. Its gates were graded on top of this unit (../../GATES.md).

## Unit 0097b3f0
- Change:
  - Drop `#define FABLE_RETAIL_JUMP_OUT_FROM_COVER_OWNER_PASS30` and the out-of-line definition. The row now sees the in-class inline
    constructor of engine/CCreatureAction_JumpOutFromCover.h, which is the same text.
  - An anonymous-namespace helper constructs one action from it, so VC7.1 emits it out of line as a pick-any COMDAT (GOTCHAS nf86 / nf88,
    the local-object form of landed 0x00B9C110; `// Fidelity: scaffolding, not retail`).
- Why: the new row 0x0097A1B0 includes the header without the owner macro and emits the constructor pick-any. Beside HEAD's NoDuplicates
  copy that is an LNK2005. R-WFM2-DUP makes the new row wait for this port.
- Header: unchanged. No HEADERS/ dir and no diff.
- Object, HEAD v new (symcmp, every external symbol; evidence/objeq_owner_head_v_new.txt):
  - the leaf is RAW_EQUAL: 117 bytes, 6 relocations, selection NoDuplicates -> Any;
  - `??0C3DVector@@QAE@ABV0@@Z`, the vftable, the `SWORD_SWING` string and `??_G` are RAW_EQUAL with the same selection;
  - gained: the 45-byte per-TU helper and the 5-byte pick-any `??1CCreatureAction_JumpOutFromCover@@UAE@XZ` (NOADDR, leafref n / reach n).
- Grades:
  - vland HEAD (HEAD source + HEAD test): RM PASS non-strict and strict.
  - vland new: RM PASS non-strict and strict.
  - `.drectve` EQUAL; purity genuine; name_gate PASS -> PASS.
  - pk `--leaf --addrs`: `??_G` EQ at 0x0097B4C0 in both, 0 NEQ.
- Test (tests/0097b3f0_test.cpp): HEAD's test without the owner define and without its own out-of-line copy of the constructor. It
  therefore runs the header's inline body (the row's code) through the same instrumented stubs. PASS.
- Table:
  - The three lines this row witnesses (the vftable, the Initialise slot and the Clone slot) reproduce (evidence/slots).
  - TABLE_CHANGES: 2 adds, two self-check slot pairs (HP26 witness-stage form) this row's vftable has always emitted untabled; no spelling count changes; severable.
  - `apply_table --dry`: misses 0; multi-target 21 -> 21.
- Tracker: no move of its own (EXPECTED_MOVES is empty). With NEW, the only moves are the two descriptive data addresses (../../NEW).
- Definer link: B adds 0; the planted control C adds +1 (evidence/link).
- T3_PULL: 8 lines name the row's relocation targets (CCombatActionBase ctor, CCharString ctor / dtor). All are pull_and_restore and none
  is answered. 0x0097B3F0 itself is in no line.
- head/payload.json: built with lane_tools/recheck.py from the HEAD files. Its source and test equal orig/.
