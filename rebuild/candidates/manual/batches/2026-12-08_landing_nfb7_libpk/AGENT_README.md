# libpk (NFB7, PRIORITY nfb7) -- the 0x00C3A950 / 0x00C25FF0 libpk callee spellings collapsed onto one name each; 0x00C38600 and the CAudioParamBlock slot go to rulings

No B address is touched (none of the 5 rows, nor 0x00C25FF0 / 0x00C38600 / 0x00C0B380, is in UNMATCHED_ROWS.tsv). FABLE_ROOT wt_BEH69 at 06cb20ecd1.
libpk has no PDB: every libpk name here is descriptive (DESCRIPTIVE_NAMES.tsv, basis `style`).

| address | old self | new self | role |
|---|---|---|---|
| 00c3a950 | `?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMM@Z` | `?SetTarget@CInterpolatedFloat@@QAEXMM@Z` | the landed 0x00C3A970 constructor's class (it binds this spelling); descriptive line handed back |
| 00c2d210 | unchanged | unchanged | caller: local `CInterpolatedFloat_00c3a950` renamed `CInterpolatedFloat` |
| 00c2d5e0 | unchanged | unchanged | caller: the same rename |
| 00c38cd0 | unchanged | unchanged | caller: the made-up `CRange::Set(long,long)` replaced by `CInterpolatedFloat::SetTarget(float,float)`; the long words pass as their float bits (`*reinterpret_cast<float*>(&x)`, the NFB5 0x00C0B380 precedent); own signature kept |
| 00c118e0 | unchanged | unchanged | caller: the made-up `CTarget_00c118e0::Transfer(void*,void*)` replaced by `CFader::SetValue(float,float)` (0x00C25FF0's landed self) through libpk/CFader.h; own void* signature kept (R-NFB7-2) |

## Why not the CRampedParam spelling
0x00C0B880 is `?SetTarget@CRampedParam@@QAEXMM@Z` with the same bytes as 0x00C3A950 (two retail copies, no ICF fold: different addresses, each
called). One address, one name: 0x00C3A950 takes the class its own constructor 0x00C3A970 names, and the kept binding
`?SetTarget@CInterpolatedFloat@@QAEXMM@Z 00c3a950 00c3a970` now equals its self.

## Header (HEADERS/libpk/CFader.h, add-only)
`FABLE_RETAIL_CFADER_SETVALUE_DECL`: `void SetValue(float value, float time); // 0x00C25FF0` declared only, inside `struct CFader` after GetOutput.
Defined only by 0x00C118E0. HDRCHECK2: default and the three existing macros `=same`, the new macro DIFF. PPID_includers.txt: all 57 transitive
includers (sources and tests) preprocess identically with the run header swapped in; positive control 0x00C118E0 DIFF, the four rows that do not
define the macro `same`. (ppid.sh now links tests/ src/ oracles/ beside the swapped include/ so `../tests/...` includes resolve; the first run's
6 test DIFFs were that artifact.)

## Gates (evidence/)
- GRADE (runwork) HEAD and new: RELOCATION_MATCH PASS non-strict x5. Strict, the same at HEAD, new and after: 0x00C3A950 PASS; 0x00C2D210 /
  0x00C38CD0 / 0x00C118E0 LEAF_MISMATCH (pre-existing Leaf lines / catalog display names); 0x00C2D5E0 HEADER_POLICY (its pre-existing local CString;
  the R-NFB1-2 / R-NFB3-1 precedent: no new debt). GRADE_after_* in the sandbox root carrying this run's self, tables and relabel.
- RELSYM: 5 objects, 0 problems. pk (pk_new_*): unchanged from HEAD (0x00C2D5E0 1 EQ + 3 NOADDR, 0x00C118E0 2 NOADDR); no NEQ anywhere.
- CENSUS_libpk.txt: 169 landed sources, 0 CLFAIL. At HEAD `?SetTarget@CInterpolatedFloat@@QAEXMM@Z` is defined by no source (used by 0x00C3A970
  only), so the new self collides with nothing; each deleted spelling is referenced only by the row that drops it; `?SetValue@CFader@@QAEXMM@Z` is
  defined only by 0x00C25FF0.
- PPCHECK same; VTGATE2 / vtmi GATE2 OK (new + HEAD); PURITY genuine/genuine x5.
- TRACKER_libpk.txt: 2 moves (EXPECTED_MOVES.tsv). land_check pre stops at the claim (coordinator's); lcrest **PASS**.
- Tests: the HEAD tests are kept (standalone behaviour models; none uses the row source; pass patterns unchanged).

## Tables
- SELF_SYMBOLS.tsv / relabel.tsv: 00c3a950.
- TABLE_CHANGES.tsv, **reloc_bindings lines deleted (3), none respelt or added**:
  `?Set@CRange@@QAEXJJ@Z 00c3a950 00c38cd0`, `?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMM@Z 00c3a950 00c2d210`,
  `?Transfer@CTarget_00c118e0@@QAEXPAX0@Z 00c25ff0 00c118e0`.
- Kept, now equal to the target's self: `?SetTarget@CInterpolatedFloat@@QAEXMM@Z 00c3a950 00c3a970`.
- DESCRIPTIVE_NAMES.tsv: 00c3a950 (also in the root DESCRIPTIVE_NAMES.tsv).

## Not ported (root RULINGS_NEEDED.tsv / NAME_FIXES.tsv)
- 0x00C38600 (R-NFB7-1): slot 2 of vtable 0x012B53AC; its self `?SelectNextEntryByName@CGuiControlTree@@QAEXPAX0@Z` borrows a real PDB GUI class
  (Ego_r 0x00BB82B0 is the real one) for a libpk body; the whole vtable family is address-suffixed made-up classes. A new class / virtual
  signature in that family is a ruling, not a port.
- 0x00C118E0's own name and void* signature (R-NFB7-2): slot 36 of the CSoundEventManager table 0x012B2748, referenced only there.
- libpk/CAudioParamBlock.h SetSlot (vtable 0x012B1E84 slot 0) void* -> float (R-NFB7-3): a virtual-signature change in a shared header.
