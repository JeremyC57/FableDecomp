# HELD_00414f30: the graded port of 0x00414F30 onto engine/CConsoleCommandBase.h (F-B1P2-9), held on NF532-4

Not a landing run: RESULTS verdict `HELD`. HEAD 15be84dc4f. Rulings: RN-WH4A-CV-2 (blocking), RN-WH4A-CV-1 (../RULINGS_NEEDED.tsv).

## What is here
- `rows/00414f30.cpp`, `orig/`, `head/payload.json`; `HEADERS/` = the unit CV1 header pair plus the add-only opt-in
  `FABLE_RETAIL_CCONSOLECOMMANDBASE_TYPE_CTOR` (PASS29 branch: `CConsoleCommandParameters(EGenericVarType)` declaration, inline
  `CConsoleInputBase(const CCharString&)`, inline `CConsoleCommandBase(const CCharString&, const EGenericVarType&)`,
  `virtual ~CConsoleCommandBase();`, the three overrides of slots 2-4). `HEADERS_full.diff`: +52 lines, 0 removed, against the repo.
- TABLE_CHANGES.tsv (1 delete, 4 slot adds), EXPECTED_MOVES.tsv (0x00414F30, 0x0122E638 split_fixable -> agree_pdb), T3_PULL.tsv (nf294).

## Grades (evidence/; all from the pass that ran the four rows together)
- vland new: RELOCATION_MATCH PASS, strict too; graded symbol = the Leaf `??0CConsoleCommandBase@@QAE@ABVCCharString@@ABW4EGenericVarType@@@Z`
  (fablewin_pdb_names only: one PDB set). Leaf RAW_EQUAL 49 / 49, relocation offsets equal, one rename at +0x1c
  (`??_7CConsoleCommandBase_Retail@@6B@` -> `??_7CConsoleCommandBase@@6B@`). `.drectve` equal. Purity genuine (HEAD genuine).
- Slots (slots_run1/): `??_7CConsoleCommandBase@@6B@` 6 of 6 and `??_7CConsoleInputBase@@6B@` 5 of 5 on retail's targets (HEAD: two
  one-slot stand-ins). laymove: sizeof 20 / 20, Name +4, ParamTypes +8 SAME_OFFSET.
- Definer link: 0 added (run1: 18 ext objects; fourrow_unit_43ext.txt: 43 ext objects). Tracker run1: the 2 moves above (with CV1's 3),
  0 new splits. name_gate FAIL (6) -> FAIL (1).
- **pk (pk_addrs/SUMMARY.txt): one NEQ.** `??_GCConsoleCommandBase@@UAEPAXI@Z` pick-any, 30 v 61 at 0x00414FC0, leafref n / reach n: the
  NF532-4 hold. `??_GCConsoleInputBase` EQ 39 / 39 at 0x00413480; everything else NOADDR.

## Why this source form (evidence/probes/)
1. Body in the row, implicit `~CConsoleCommandBase`: `??_G` 30 v 61, and a pick-any implicit `??1` (34 v 40).
2. Body in the row, in-class inline `virtual ~CConsoleCommandBase() { }`: `??1` EQ 40 / 40 at 0x00414F90, but `??_G` still calls it
   (30 v 61), and the pick-any `??1` sits beside the NoDuplicates owner rows 0x00414F90 / 0x00414FC0.
3. Body in the row, destructor declared only: 1 new LNK2005 against the landed 0x006BBC30 object, whose TU carries a pick-any copy of this
   constructor (EQ 49 / 49 at 0x00414F30: retail has the constructor inline).
4. (this package) Constructor inline in the header; a TU-internal class `CConsoleCommandBaseConstructorReference` calls it from one
   out-of-line constructor under `#pragma inline_depth(0)` (pragma precedent: landed 0x007A0D90), so the COMDAT is emitted: 0 duplicates.
The 30-byte `??_GCConsoleCommandBase` is in all four forms and in four HEAD objects (0x00419D90, 0x009ED190, 0x006BBC30, 0x00413C50:
evidence/census/pk_head_*.txt); the exact 61-byte copy is landed row 0x00414FC0, whose one-level vector model lets the compiler expand the
destructor. A header form whose `??_G` expands it through the real std::vector chain was not found (F-WH4A-CV-2).

## To land after a yes on RN-WH4A-CV-2 and -1
Regrade at the then-current HEAD on top of unit CV1 (the package assumes CV1's header hunk and its table line
`??_ECConsoleInputBase@@UAEPAXI@Z 00413480 00413780`), then apply TABLE_CHANGES.tsv and expect EXPECTED_MOVES.tsv.
