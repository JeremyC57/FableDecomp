# run hover7 (agent DEF66, 2026-12-09): 0x008EBAE0 __uninitialized_fill_n<CHoverState> and 0x008EBDD0 CCountedPointer<CHoverAnim>::DeleteData: self respell + re-port (PRIORITY beh71 rest)

HAND_TABLE_CHANGES is empty. One header opt-in (HEADERS/engine/NCreatureMode_CModeHoverBase.h). No test change, no table line. 2 rows, both ACCEPT.
Independent of stb7 and hover6 (hover6 has no header; this header is main HEAD's file plus one add-only block).

| row | old self | new self |
|---|---|---|
| 0x008EBAE0 | `??$__uninitialized_fill_n@PAUCHoverState@NCreatureMode@@IU12@@std@@YIPAUCHoverState@NCreatureMode@@PAU12@IABU12@ABU__false_type@@@Z` (row-local struct CHoverState directly in NCreatureMode, global __false_type) | `??$__uninitialized_fill_n@PAVCHoverState@CModeHoverBase@NCreatureMode@@IV123@@std@@YIPAVCHoverState@CModeHoverBase@NCreatureMode@@PAV123@IABV123@ABU__false_type@0@@Z` |
| 0x008EBDD0 | `?DeleteObject@SCountedNamedRecord_008ebdd0@@SIXPAU1@@Z` (made-up record {long, CCharString}) | `?DeleteData@?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@SIXPAX@Z` |

Both matched on the first compile (after one clang-gate fix: the row forward-declares CAnimationEntry instead of including its header).

## Names
- 0x008EBDD0: `?DeleteData@?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@SIXPAX@Z` is in ghidra_out/egor_pdb_names.tsv (0x00911D40) and
  fablewin_pdb_names.tsv (0x02AD43B0). In retail the only reference to 0x008EBDD0 is the count block built by CCountedPointer<CHoverAnim>(T*) 0x008EBE90, whose landed
  row already binds this spelling here (main reloc_bindings). The body (`test ecx; ~CCharString at +4; operator delete`) is `delete static_cast<CHoverAnim*>(data)`
  for the Ego_r CHoverAnim record (12 bytes, CCharString AnimName at +4).
- 0x008EBAE0: STLport instance, descriptive-by-library (both PDBs are Dinkumware builds): the element is the nested CHoverState (Ego_r class key), the spelling is the
  one the landed caller 0x008EC070 binds here and the one the sister 0x008EBA90 __uninitialized_copy self carries.

## Header (add-only, default off)
engine/NCreatureMode_CModeHoverBase.h: `FABLE_RETAIL_CMODEHOVERBASE_HOVERANIM` defines the nested CHoverAnim after its forward declaration (which stays):
`const CAnimationEntry* AnimToUse` +0, `CCharString AnimName` +4, `bool Looping` +8 (Ego_r.pdb record) and the inline constructor
`CHoverAnim(const CAnimationEntry&, const CCharString&, bool)` (FableWin.pdb `??0CHoverAnim@CModeHoverBase@NCreatureMode@@QAE@ABVCAnimationEntry@@ABVCCharString@@_N@Z`).
The includer declares CAnimationEntry first. logs/ppid.txt: all 18 landed includers preprocess identically; control 008ebdd0 DIFF, 008ebae0 same (it does not
define the macro). Descriptive: the constructor's parameter names, and the `const` on AnimToUse (the layout TSV prints `CAnimationEntry *`; the FableWin constructor
takes a const reference).

## Tables
- SELF_SYMBOLS: 2 respells, leaf_given = the full symbol.
- TABLE_CHANGES / relabel / T3_PULL / CATALOG_CHANGES: none (the two caller lines already carry the new spellings; the manifest names are already
  std::__uninitialized_fill_n and CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>::DeleteData). No reloc_bindings line deleted or respelt.

## Gates (evidence/)
- Grades non-strict: HEAD, new, after tables: 2 RELOCATION_MATCH PASS. Strict: both LEAF_MISMATCH at HEAD -> RELOCATION_MATCH PASS new and after.
- relsym 0 problems at HEAD, new, after. pk_all (worktree tables; main tables + run): no NEQ; gained copies are NOADDR (inline _Construct / CHoverState copy
  constructor; ~CHoverAnim and the non-virtual `??_GCHoverAnim@...@@QAEPAXI@Z` delete helper, which has no table address). Post simulation 0 holds.
- ppcheck 2 same. purity genuine / genuine. passchk 0 bad. vtgate2 / vtmi OK. land_check pre: screen OK, stops at the claim check; lcrest PASS.
- Witness: 0 table lines to reproduce, 0 rows with a missing pair, derive proposes 0 lines.
- Tracker against main (fresh before): 008ebae0 split_unknown -> agree_std; 008ebdd0 split_fixable -> agree_pdb (EXPECTED_MOVES.tsv).
