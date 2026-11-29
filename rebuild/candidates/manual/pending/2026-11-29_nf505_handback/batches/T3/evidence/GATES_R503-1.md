# T3: the R503-1 thunk-unit gates (in place of ALL_EQ), per (owner, thunk), 15 / 15
- **Both leaves grade at their own addresses:** the thin rows' `_$E2` RELOCATION_MATCH PASS at the thunk addresses (work/vland_T3n.log,
  strict the same); the owners' `_$E1` RELOCATION_MATCH PASS at the initializer addresses (the owners' HEAD compile, tc_t3own). HEAD
  stand-in rows graded RELOCATION_MATCH PASS too (vland_T3h).
- **reloc_identity absolute on `_$E2`:** two pairs per thunk: the class destructor (`??1CCharString@@QAE@XZ` / `??1CWideString@@QAE@XZ`)
  is SELF at its address; the other is the owner's file-static datum (`_<X>`, the anchor's X), which rgate504 lists as NEW_BAD only
  because a TU-local name has no tracker self: R501-4 (a file-static datum is not a binding; the anchor names it). No other pair.
- **`.drectve` equal, datum section and size kept, external definitions equal, `_$E2` bytes and relocations equal:** thin object v
  owner object, 15 / 15 PASS (evidence/T3GATE.tsv, tools/t3gate505.py).
- **Every symbol gained is a PDB name / every function copy gained pk EQ or NOADDR:** the thin object gains no external function copy
  over the HEAD stand-in object (evidence/T3_GAINED.tsv); name_gate 0 -> 0 FAIL on all 15 (namegate_summary.tsv).
- **Definers:** 13 / 15 equal; the two tc_door thunks lose the stand-in rows' own pick-any `??_GCCharString@@QAEPAXI@Z` copy (CCharString
  has no vftable; no definer is added) and gain the owner's string literal `??_C@...`, which rgate504's `??_` filter also lists.
- **Table:** the two tc_door stand-in thunks witnessed `?SDoorOpenAnim@?A0x...@@3VCCharString@@B` / `?SDoorCloseAnim@...` (013BAD34 /
  013BAD38); the thin rows bind the file-static `_SDoorOpenAnim` / `_SDoorCloseAnim`, so both lines are deleted (TABLE_CHANGES.tsv, R501-4).
- **The einit lines take the thunk from the owner's compiled relocation** (EINIT_EVIDENCE.tsv, tools/einitev505.py): the owner object's
  `_$E1` has exactly one dir32 relocation to `_$E2`, after a `push` opcode; the retail push operand at that offset is the thunk; vland's
  reloc identity names `_$E2 -> <thunk>` for every owner. A body match cannot do this: 221 retail thunks share the CCharString shape
  (40 the CWideString one) with relocations masked.
- **Hashes:** each EINIT_THUNKS line carries the owner's naming_status.row_sha1; the 15 equal their einit_anchors.tsv lines (the owners
  are unchanged).
- **Owners in the batch:** each owner is listed unchanged (rows/ = the landed text, kind S) so the unit is whole; only the 15 thunks are
  locked (owners are not edited).
