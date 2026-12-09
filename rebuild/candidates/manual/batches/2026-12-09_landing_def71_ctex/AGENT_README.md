# run ctex (agent DEF71, 2026-12-09): the CCountedPointer<CTexture> stand-in selves 0x0042913A ShareData, 0x005669C0 Reset, 0x0041BD80 DeleteData (F-DEF70-13, F-DEF70-15, T3 tracker line 0x0041BD80)

HAND_TABLE_CHANGES is empty. TABLE_CHANGES is empty (every new self is the spelling the table already binds at its address). No header, test, catalog-flag
or descriptive change. relabel.tsv: 3 lines. Base wt_T1B2 at e7eb469b38.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no open claim; T3 `tracker 0x0041BD80` names 0041bd80: resolved here, T3_PULL.tsv):
0042913a 005669c0 0041bd80.

| row | self old -> new | form |
|---|---|---|
| 0x0042913A | `?ShareData@CCPtr@@QAEXPAXPAJ@Z` -> `?ShareData@?$CCountedPointer@VCTexture@@@@QAEXPAVCTexture@@PAVCCPPointerInfo@@@Z` | explicit instantiation of engine/CCountedPointer.h ShareData under optimize("s"), `_RELEASEDATA_DECL_ONLY` (the landed sibling 0x004190E2's form) |
| 0x005669C0 | `?Reset@CCountedPointer_0041bd80@@QAEXPAX@Z` -> `?Reset@?$CCountedPointer@VCTexture@@@@QAEXPAVCTexture@@@Z` | explicit instantiation of the header Reset, `_RELEASEDATA` + `_DELETEDATA_DECL_ONLY` (the landed 0x004366B0's form) |
| 0x0041BD80 | `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCTexture@@@@SIXPAX@Z` | explicit instantiation of the header DeleteData on engine/CTexture.h (FABLE_RETAIL_CTEXTURE; the landed 0x00403600's form) |

0x0041BD80 was not in the brief: the witness of the first two rows listed it as the one other-spelling pair (the deleter Reset stores), it has its own T3
line ("a good small unit") and it is an A row, so it rides with its family.

## Evidence / inference
- 0x005669C0: Ego_r.pdb 0x005DE720 + FableWin.pdb 0x022E9580; the table binds the spelling here (witness 00a6a540).
- 0x0041BD80: Ego_r.pdb 0x0042D090 + FableWin.pdb 0x01B14E29; the table binds the spelling here (witness 0041c030).
- 0x0042913A: **one PDB** (FableWin.pdb 0x01B1F606; Ego_r and Ego_d do not keep it), plus identity by address: its callee 0x0041BB30 is bound
  ReleaseData<CTexture>, its only retail caller is 0x00429A62 (call site 0x00429A6E, raw rel32 scan), the landed operator=<CTexture>, which binds this spelling.
  The catalog label `CCountedPointer<NUISystem::CAction>::ShareData` was a propagated family label (ReleaseData<CAction> is 0x00429160): relabel.
- Inferred, not proven: that no other T's ShareData was folded onto 0x0042913A by the linker (the old row comment says "family len38 x8"; the eight are separate
  addresses, each calling its own ReleaseData, so identical-COMDAT folding across T is not expected; only one caller exists).
- 0x005669C0 needs FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA: without it the Reset bytes are the same but the object's pick-any ReleaseData<CTexture> copy is
  NEQ at 0x0041BB30 (NF532-4 hold in my first gate pass); with it the copy is EQ.

## Gates (evidence/)
- Non-strict: 3 x RELOCATION_MATCH PASS at head, new and after. Strict: head had LEAF_MISMATCH (0042913a) and HEADER_POLICY (0041bd80); new is 3 x RELOCATION_MATCH PASS.
- relsym 0 problems new and after (HEAD 1: the ReleaseCur stand-in callee, gone). pk (worktree and main + run): 005669c0 1 EQ + 1 NOADDR, 0041bd80 2 NOADDR, 0 NEQ.
  postsim 0 holds (gained NOADDR: ??0CCPPointerInfo, ??1CTexture, ??_GCTexture inlines). purity genuine x3. passchk 0 bad. ppcheck 3 same. vtgate2 / vtmi OK.
  witness: 0 missing pairs, 0 other-spelling pairs.
- land_check: pre stops on the T3 hold `0041bd80 T3 tracker` (the line this run resolves): evidence/land_check_pre.txt is that stop; rest (REL=tracker) PASS.
- Tracker (main, fresh before): 3 moves, all split_fixable -> agree_pdb.
- Tests unchanged (0042913a / 0041bd80 tests are print-only; 005669c0's is a self-contained model).

## Not clean / flags
- Five other landed rows still carry the self `@OnDie@4` in self_symbols (the same generated stand-in at other addresses): not examined.
