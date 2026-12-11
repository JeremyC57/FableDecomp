# C32X run s1n: Codex pass 32 row 0x007C81F0 CTCHitOnCollision::OnCollision (new row; cleared by run s1)

Row: 0x007C81F0 `?OnCollision@CTCHitOnCollision@@QAEXABVC3DVector@@0AAVCThing@@@Z`. New row, C32V run form. PDB sets: egor, fablewin.
- **Source:** Codex's, unchanged.
- **Test:** a C32X port of Codex's test (bucket-B shape: three linker aliases).
- **STATUS before:** HELD on TRK:007c8130 (would have been standin -> split_unknown) and BOUNDS:CODE:007c84f0:GAP. Run s1 clears the first; this run's BOUNDS line clears the second.

## Gates
- **Grade:** RELOCATION_MATCH PASS, strict and plain. Purity genuine (source and test). No banned text.
- **pk_all:** 6 EQ, 55 NOADDR, no NEQ. vtgate2 OK.
- **objcheck9:** 0 bad.
- **pk after the table add:** the row object defines the `__find` COMDAT itself (NOADDR before the add). Its code is identical to s1's 0x007C8130 object (MATCH), so it reads EQ at 0x007C8130 once bound (evidence/PK_FIND_COMDAT.txt).
- **Link (full-definer /FORCE):** 6 definers, 0 own duplicates. Relinked with s1's new 0x007C8130 object: 0 duplicates (evidence/LINK_with_s1.txt).

## Test port (tests/007c81f0_test.cpp)
The changes are written in the test's header comment; the checks and the 4096 x 2 case loop are unchanged.
1. `FABLE_TEST_LINK_SUBJECT`: the test links the row object.
2. CHitParameters' map / augmentation-vector members are the header's raw 12-byte storage in the test TU (DAMAGEMAP / AUGMENTATIONS off, ADDDAMAGE on). The layout is unchanged, and the test's `~CHitParameters` (called out of line by the row, 0x00789358) destroys no member.
3. The row's out-of-line `std::map<EDamageAttribute,float>` constructor is an explicit member specialization in the test.
4. The unused FABLE_TEST_REAL_APPEND arm is dropped.

Result: 8192 cases, 81,320 checks, 0 errors, PASS (evidence/hostmodel.out: links-row). The test keeps Codex's models of the row's callees, so DEBT.tsv carries an R-HOSTMODEL line, as for 0x007AA880.

## BOUNDS.tsv
One line: 0x007C84F0, 18 bytes, FUN_007c84f0, a tail start.
- The row ends with `ret 0Ch` at 0x007C84ED, exactly at 0x007C84F0.
- The 18-byte routine there is the STLport `find` forwarder shape: `__fastcall`, it calls __find 0x007C8130, `ret 4`. No reference to it exists in the exe.
- Its instantiation is not proven.
- The rest of the 38-byte manifest gap is padding and the landed 0x007C8510 CTCHitOnCollision::GetInterfaceType.

## Table (TABLE_CHANGES.tsv: two adds, witness 0x007C81F0)
- `??$__find@PAPAVCThingGameObject@@PAV1@@std@@YIPAPAVCThingGameObject@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z` -> 0x007C8130 (s1's new self spelling).
- `?push_back@?$vector@PAVCThingGameObject@@...@QAEXABQAVCThingGameObject@@@Z` -> 0x0078915C.

## Tracker
- evidence/TRACKER_SIM.tsv (read by the lander): this run's increment on top of s1 is none. 0x007C8130 stays agree_std, now with this caller's spelling too.
- evidence/TRACKER_SIM_combined_s1_s1n.tsv: s1 + s1n together, 0x007C8130 standin -> agree_std.

## T3_PORT_QUEUE lines settled
None (no line for 0x007C81F0 / 0x007C8130 / 0x007C84F0). T3_PULL.tsv is empty.

## Landing order
After s1.
