# run substr (agent DEF73, 2026-12-09): CCharString::GetSubString 0x0099EC70 self onto the two-PDB const by-value spelling, row onto fable_string.h (F-DEF72-1)

HAND_TABLE_CHANGES is empty. No header, test, catalog or descriptive change. relabel.tsv empty (class / leaf labels unchanged). 1 tracker move. No T3 pull. Base wt_T1B2 at 67fc937ca2.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no claim line): 0099ec70.

| row | self old -> new | form |
|---|---|---|
| 0x0099EC70 | `?GetSubString@CCharString@@QAEPAV1@PAV1@KK@Z` -> `?GetSubString@CCharString@@QBE?AV1@KK@Z` | 50-line row-local model with gotos -> three statements on fable_string.h (the landed GetAsUpperCase 0x0099EE20's macro set + `_NULLSTRING` + `_SUBSTRING`) |

Body: `CCharString result; result.SetString(GetAsCharArray() + start, end - start); return result;` (header inline default constructor, SetString, copy constructor, destructor).

## Table (TABLE_CHANGES, 2 lines, both deletes)
- delete `_g_emptyCharStringData` -> 0129aaf4 (witness 0099ec70) and `_g_charStringRefTrace_013bd800` -> 013bd800 (witness 0099ec70): made-up extern "C" spellings of
  CCharString::NullChar / CCharString::NoStrings. Census (evidence/CENSUS_only_binder.txt, grep over rebuild/src + rebuild/include of the worktree and main): only this row names either.
  The row now binds `?NullChar@CCharString@@1DB` and `?NoStrings@CCharString@@1JA`, both already in the table (witnesses 00ae8d50, 009a08b0); AllocStringData / UnassignString unchanged.

## Evidence / inference
- Name: Ego_r.pdb + FableWin.pdb S_PUB32 `?GetSubString@CCharString@@QBE?AV1@KK@Z` (evidence/PDB_names.txt); Ego_d's carved set does not hold it. The table already binds it here (witness 004af350).
- Inferred: the statement shape (default-construct, then SetString) from the instruction order (the instance counter is bumped before this string's text is read); the parameter
  names `start`, `end` (the header's declaration calls the second `length`; the body subtracts start from it, as the CWideString twin's comment says).
- Compiler fact used (new, for GOTCHAS): VC7.1 keeps a local's member in a callee-saved register across a call, and drops the reload, only when the bodies of every callee that
  receives the local's address are in the translation unit (here AllocStringData and UnassignString, the header's FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29 inline bodies). With the
  two declared only, the same source is 51 instructions with eax / ebx in place of edi / edx. This is also why the CWideString twin 0x0099BDB0 (name debt, queue land1011m) graded
  195 v 179 by value: its AllocStringData / UnassignString bodies were not in the TU. Not tried here.
- Test unchanged (self-contained model of the old signature, as F-DEF70-14): not shipped.

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS at head, new and after. Strict: head LEAF_MISMATCH; new and after RELOCATION_MATCH PASS.
- relsym 0 problems (head, new, after). pk (worktree; main + run): 7 EQ, 13 NOADDR, 0 NEQ (20 gained pick-any copies of the header inlines; the EQ ones include
  AllocStringData and UnassignString against their owner rows). postsim 0 holds; purity genuine / genuine; passchk 0 bad; ppcheck 1 same; vtgate2 / vtmi OK;
  witness 1 table line + 1 leaf reproduced, 0 missing, 0 other-spelling.
- land_check pre PASS, rest PASS (after the claim check). Tracker (main, fresh before): 0099ec70 split_fixable -> agree_pdb.
