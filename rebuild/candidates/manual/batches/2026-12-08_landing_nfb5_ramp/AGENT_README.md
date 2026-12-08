# ramp (NFB5) -- the landed binders of 0x00C0B570 respelt to `?SetTarget@CRampedParam@@QAEXMMM@Z` (libpk/CFader.h, descriptive)

**B row served:** 0x00C0B570 (account B, reserved B12A; not touched). After this run every landed object that calls it names B's descriptive
`?SetTarget@CRampedParam@@QAEXMMM@Z` (declared by libpk/CFader.h under FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29), and the table keeps one
line for it (`?SetTarget@CRampedParam@@QAEXMMM@Z 00c0b570 00c0b880`). B's catalog label for 0x00C0B570 is still `CAngleInterpolator::SetTarget`
(UNMATCHED_ROWS); B relabels at its landing. Descriptive line handed back in ../../DESCRIPTIVE_NAMES.tsv (basis `style`: B's draft + libpk
naming style; no PDB, FSE manifest or retail-string hit for CRampedParam -- libpk has no PDB).

## Witnesses (evidence/CALLERS.txt): all five real
Retail E8 calls to 0x00C0B570: 0x00C0B3CD (in 00c0b380), 0x00C0B88C (00c0b880), 0x00C25FFF (00c25ff0), 0x00C38640 (00c38600), 0x00C3A95C
(00c3a950), and 0x00C46278 inside B's reserved unlanded 0x00C461E0 (not touched). No wrong witness, so no delete for that reason.

| address | self (unchanged) | its 0x00C0B570 reference: HEAD -> new | how |
|---|---|---|---|
| 00c0b380 | ?SetSlot@CAudioParamBlock@@QAEXKPAX0@Z | ?SetTarget@CRampedParam@@QAEXPAXJ0@Z -> ...MMM@Z | local opaque CRampedParam dropped; libpk/CFader.h + PASS29; the void* slot words passed as floats (the virtual keeps libpk/CAudioParamBlock.h's void* signature) |
| 00c0b880 | ?SetTarget@CRampedParam@@QAEXMM@Z | already ...MMM@Z | unchanged source |
| 00c25ff0 | ?SetValue@CFader@@QAEXMM@Z | already ...MMM@Z (stale line @Sub_Construct@20) | unchanged source |
| 00c38600 | ?SelectNextEntryByName@CGuiControlTree@@QAEXPAX0@Z | ?Select@CGuiTree_00c38600@@QAEXPAX00@Z -> ...MMM@Z | +0xc member is now a CRampedParam; the void* words passed as floats |
| 00c3a950 | ?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMM@Z | ?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMMM@Z -> ...MMM@Z | the class derives from CRampedParam (same 0x34 layout), calls CRampedParam::SetTarget |

- Header opt-ins: only the existing FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29 (libpk/CFader.h), now defined in 00c0b380 / 00c38600 / 00c3a950.
  No header change (no HEADERS/, no ppid needed). Tests unchanged (standalone models). No flags line touched.
- Each edited row carries an `NFB5 (2026-12-08)` note on what it replaced.

## Gates (evidence/)
- GRADE_new_* = GRADE_after_* (sandbox with the table deletes) = HEAD verdicts: non-strict all 5 RELOCATION_MATCH PASS (00c38600's HEAD
  RELOC_NAME on the Select stand-in is gone; 00c0b380's RELOC_NAME on ?Update@CSprite@@QAEXXZ -> 00c15b90 is pre-existing, unrelated);
  strict: 00c0b880 / 00c3a950 PASS, 00c0b380 / 00c25ff0 HEADER_POLICY and 00c38600 LEAF_MISMATCH (no Leaf line), each exactly as HEAD.
- Objects (llvm-nm, observed on the graded objects before cleanup; not saved as a file): all 5 reference `?SetTarget@CRampedParam@@QAEXMMM@Z` and none of the five old spellings.
- RELSYM 0 problems. pk (PK.txt, PK_MAIN.txt): counts as HEAD (00c0b380 / 00c38600: 2 NOADDR statics, the EH funclet `$L<n>` and
  `__ehhandler$`, label number only renumbered); no NEQ; main tables = worktree tables.
- PPCHECK 5 same; VTGATE2 / vtmi OK new and HEAD; PURITY genuine / genuine (5).
- CENSUS_ramp.txt: 167 landed sources compiled at HEAD (0 CLFAIL; the same grep over the main checkout finds the same 167 files, all byte-equal): only the 5 rows reference any of the six spellings; `?Set@CSlot_00c0b380@@QAEXPAXJ0@Z`
  and `@Sub_Construct@20` are referenced by nobody (stale lines).
- TRACKER_ramp.txt: exactly 1 move, 0x00C0B570 split_unknown -> agree_descriptive with the handed-back descriptive line applied
  (agree_unverified without it; EXPECTED_MOVES.tsv assumes both land together).
- land_check pre stops at the claim (coordinator's); lcrest **PASS**.

## Tables
- TABLE_CHANGES.tsv: **5 deletes** (target 00c0b570): `?Set@CSlot_00c0b380@@QAEXPAXJ0@Z` (00c0b380, stale), `@Sub_Construct@20` (00c25ff0,
  stale), `?Select@CGuiTree_00c38600@@QAEXPAX00@Z` (00c38600), `?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMMM@Z` (00c3a950),
  `?SetTarget@CRampedParam@@QAEXPAXJ0@Z` (00c0b380). Kept: `?SetTarget@CRampedParam@@QAEXMMM@Z 00c0b570 00c0b880`. No add.
- SELF_SYMBOLS.tsv / relabel.tsv: none.
- Seen, not ported (../../NAME_FIXES.tsv): 0x00C3A950 is bound under two more spellings by other rows (`?SetTarget@CInterpolatedFloat@@QAEXMM@Z`
  witness 00c3a970, `?Set@CRange@@QAEXJJ@Z` witness 00c38cd0); 0x00C25FF0 as `?Transfer@CTarget_00c118e0@@QAEXPAX0@Z` (witness 00c118e0);
  the 00c38600 self is doubtful.
