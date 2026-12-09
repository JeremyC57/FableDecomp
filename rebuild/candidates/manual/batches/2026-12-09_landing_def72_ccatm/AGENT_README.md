# run ccatm (agent DEF72, 2026-12-09): CCountedPointer<CAtmosProcess> DeleteData 0x004A9B50 (self `@OnDie@4`, F-DEF71-1) and Reset 0x004AB300 onto engine/CCountedPointer.h

HAND_TABLE_CHANGES is empty. No header, test, catalog-flag or descriptive change. relabel.tsv: 2 lines. 2 tracker moves. No T3 pull. Base wt_T1B2 at 0f5fed3ff6.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no claim line): 004a9b50 004ab300.

| row | self old -> new | form |
|---|---|---|
| 0x004A9B50 | `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCAtmosProcess@@@@SIXPAX@Z` | explicit instantiation of the header DeleteData (the landed 0x0041BD80's form) |
| 0x004AB300 | `?Reset@CCountedPointer_004a9b50@@QAEXPAX@Z` -> `?Reset@?$CCountedPointer@VCAtmosProcess@@@@QAEXPAVCAtmosProcess@@@Z` | explicit instantiation of the header Reset, `_DELETEDATA_DECL_ONLY` (the landed 0x005669C0's form) |

engine/CAtmosProcess.h supplies the class (its out-of-line destructor).
0x004AB300 was not in the brief: it is the only thing that references the deleter (retail: one absolute reference, inside 0x004AB300; no call site), it
carried the matching address-only stand-in self, and it is an A row, so it rides with its family.

## Table (TABLE_CHANGES, 3 lines)
- delete `?Destroy_004a9b50@@YIXPAX@Z` -> 004a9b50 (witness 004ab300): census by grep over rebuild/src, rebuild/tests, rebuild/include: only 0x004AB300 names it.
- add `?DeleteData@?$CCountedPointer@VCAtmosProcess@@@@SIXPAX@Z` -> 004a9b50 (witness 004ab300).
- add `??1CAtmosProcess@@QAE@XZ` -> 006b1550 (witness 004a9b50): the self of the landed destructor row; HEAD bound it as the made-up `?Cleanup_006b1550@T@@QAEXXZ`,
  which never had a table line (the witness derive showed the pair missing in my first pass).

## Evidence / inference
- Both new selves: Ego_r.pdb + FableWin.pdb S_PUB32 (Ego_d's carved set does not hold them). The Reset spelling is already bound at 0x004AB300 (witness 004a6550).
- T: the deleter calls 0x006B1550, whose landed self is `??1CAtmosProcess@@QAE@XZ`; the Reset stores the deleter's address. Nothing inferred beyond the usual
  "no other T folded onto these addresses" (each family member has its own address and its own callee).
- Tests unchanged (print-only / self-contained models, as F-DEF70-14).

## Gates (evidence/)
- Non-strict: 2 x RELOCATION_MATCH PASS at head, new and after. Strict: head 2 x LEAF_MISMATCH; new and after 2 x RELOCATION_MATCH PASS.
- relsym 0 problems new and after (HEAD 1: the stand-in callee). pk (worktree; main + run): 004a9b50 1 NOADDR (`??_GCAtmosProcess@@QAEPAXI@Z`); 004ab300 2 NOADDR (CCPPointerInfo ctor, ReleaseData<CAtmosProcess>: no table address); 0 NEQ.
- postsim 0 holds; purity genuine x2; passchk 0 bad; ppcheck 2 same; vtgate2 / vtmi OK; witness: 2 table lines + 2 leaves reproduced, 0 missing, 0 other-spelling.
- land_check pre PASS, rest PASS (after the claim check). Tracker (main, fresh before): 004a9b50 split_unknown -> agree_pdb, 004ab300 split_fixable -> agree_pdb.
