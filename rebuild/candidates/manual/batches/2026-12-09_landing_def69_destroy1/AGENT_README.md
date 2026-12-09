# run destroy1 (agent DEF69, 2026-12-09): 0x00519F50 is std::_Destroy<CStaticMapGenerationVisibiilityInfo::CMapDesc> (D-NFB17-3 / D-DEF64-7, held since NFB17)

HAND_TABLE_CHANGES is empty. No table, header, test, T3 or descriptive change; SELF_SYMBOLS 1 respell; relabel 1 line. Rows: 0x00519F50, 0x0051AC70 (both A's landed
rows; checked 2026-12-09 against UNMATCHED_ROWS.tsv, pending/2026-12-09_b_authoring, batches/*acctB*/rows.txt and T3_PORT_QUEUE: no hit). Independent of the crime runs.

| row | self | what |
|---|---|---|
| 0x00519F50 | `??1CRetailTree_erase004a9cb0@@QAE@XZ` -> `??$_Destroy@UCMapDesc@CStaticMapGenerationVisibiilityInfo@@@std@@YIXPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@@Z` | explicit instantiation of the header's fastcall `_Destroy` (stlport/fable_containers.h FABLE_RETAIL_STLP_DESTROY_FASTCALL, unchanged header) over a CMapDesc holding `std::set<long> VisibleMaps` |
| 0x0051AC70 | unchanged (`__destroy_aux<CMapDesc*>`) | its row-local `_Destroy` gets `__fastcall`: the row's pick-any `_Destroy<CMapDesc>` copy then carries the new self and reads EQ at 0x00519F50 (was a cdecl NOADDR copy) |

## Name: one PDB set (noted), plus retail evidence
- FableWin.pdb 0x01CE94E0 carries exactly `??$_Destroy@UCMapDesc@CStaticMapGenerationVisibiilityInfo@@@std@@YIXPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@@Z`
  (read in ghidra_out/fablewin_pdb_names.tsv; not in the Ego_r or Ego_d sets): fastcall, as this row.
- Retail (verified by compile + grade): the row is RELOCATION_MATCH PASS strict and non-strict; the landed `__destroy_aux<CMapDesc*>` 0x0051AC70, which calls
  `_Destroy(&*first)` and expands it in line, emits the same function as a pick-any copy that pk reads EQ at 0x00519F50 once its `_Destroy` is fastcall like
  its own self (YI).
- Reasoning (inference): the body is the implicit ~CMapDesc expanded in line; the three destructor names with these bytes are taken (0x004AC140, 0x004AC8A0,
  0x00517850) and retail folds no identical COMDATs; the address sits in the world-map TU's block of CMapDesc / CSeaBodyDesc STLport helpers; an unreferenced
  out-of-line fastcall `_Destroy` copy is the known 0x004DD6F3 pattern (NF398).

## Gates (evidence/)
- Non-strict: both RELOCATION_MATCH PASS at head, new, after. Strict: 0x00519F50 LEAF_MISMATCH -> RELOCATION_MATCH PASS; 0x0051AC70 RELOCATION_MATCH PASS as HEAD.
- relsym 0 problems; pk 0 NEQ (0x00519F50 4 EQ; 0x0051AC70 5 EQ against main tables + run, the gained one being the `_Destroy` copy at 0x00519F50); postsim 0 holds;
  purity genuine x2; passchk 0 bad; ppcheck 2 same; vtgate2 / vtmi OK; land_check pre PASS, rest PASS; witness 0 rows with a missing pair.
- Tracker (main, fresh before): exactly EXPECTED_MOVES.tsv (00519f50 agree_unverified -> agree_pdb).
- The unchanged behaviour test of 0x00519F50 models the old stand-in destructor (same bytes; as F-DEF68-7).
- After the final comment edit of the row (PDB line) only the new grades were rerun (GRADE_new_*: unchanged results); the other evidence is from the build before that comment edit.
