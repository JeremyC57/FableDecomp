# run nymph (agent DEF71, 2026-12-09): 0x0080F270 CTCNymph::PickNewTargetPos parameter port (closes T3 nf308 0x0074A5D0 and its stand-in table line)

HAND_TABLE_CHANGES is empty. No header, self, relabel, catalog, test or descriptive change. Base wt_T1B2 at e7eb469b38.
Row (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no open claim; T3 nf308 names this row's binder line: resolved here, T3_PULL.tsv): 0080f270.
(0x0074A5D0 itself is not touched: only the table line that targets it. A B pool header comment names it as a callee, nothing more.)

| row | self (old = new) | what |
|---|---|---|
| 0x0080F270 | `?PickNewTargetPos@CTCNymph@@IAEXXZ` | the local `positions` is `std::vector<C3DVector>` and the call is `NCreatureHiding::GetValidPositions` through `engine/NCreatureHiding.h` (the existing shared declaration); was a free `GetValidPositions` over the row-local CPositionVector stand-in. Bytes unchanged (RELOCATION_MATCH). |

Table (TABLE_CHANGES.tsv): 1 delete, `?GetValidPositions@@YIXAAUCPositionVector@@...` -> 0074a5d0 (witness 0080f270). The PDB spelling line exists (witness 008bc1a0).
Census before the delete (evidence/CENSUS_only_binder.txt): CPositionVector is named by two landed sources only, this row and 0x0091D930 (a comment
since run ora2); every other GetValidPositions source names NCreatureHiding; no header names CPositionVector.

## Evidence / inference
- Name, two sources: Ego_r.pdb 0x0075C940 + FableWin.pdb 0x025127E0 `?GetValidPositions@NCreatureHiding@@YIXAAV?$vector@VC3DVector@@...`.
- CPositionVector stays in the row as the model of CCardinalSpline::ControlPoints (the class models are still row-local: 13 SHARED_HEADER_AVAILABLE
  warnings at HEAD and new; a full header port is debt, not done here).
- The vector's inline destructor frees through `free` 0x00BFEA14 as the stand-in did.

## Gates (evidence/)
- Non-strict RELOCATION_MATCH PASS at head, new and after; strict HEADER_POLICY at head and new (identical text).
- relsym 2 problems at HEAD, new and after, the same two: the row's own stand-in callees `?LookUpSubDef@@YAPBVCDefClassBase@@PBV1@@Z` and
  `?Lookup_CSpecialEffectsDef_GetEffectFromString@@YAJPBXABVCCharString@@@Z` (inherited, same-TU stand-in idiom; not touched).
- pk (worktree and main tables + run): 1 EQ, 25 NOADDR, 0 NEQ; the gained copies are NOADDR STLport inlines. postsim 0 holds. purity genuine/genuine.
  passchk 0 bad. ppcheck 1 same. vtgate2 / vtmi OK. witness: 1 table line reproduced, 1 leaf reproduced, 0 missing pairs.
- land_check pre PASS; rest (REL=nf308) PASS (after the claim check).
- Tracker (main, fresh before): 1 move, 0074a5d0 split_fixable -> agree_pdb.
- Test unchanged.
