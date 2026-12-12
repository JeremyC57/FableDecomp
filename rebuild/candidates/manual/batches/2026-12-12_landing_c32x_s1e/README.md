# Landing c32x_s1e (2026-12-12): 0x00BDB750 respelled to the CVertexShaderConstant `__uninitialized_copy` instance (in place)

Agent C32X (Codex pass 32 regate), coordinator account A, landing group C32XT (land_cw.sh: session_kit/run_template.sh, land_check
pre / land / post). Agent README: AGENT_README.md.

## Rows (in place)

| address | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x00BDB750 | `??$__uninitialized_copy@PBVCVertexShaderConstant@@PAV1@@std@@YIPAVCVertexShaderConstant...` | HEADER_POLICY | MATCH | MATCH | PASS |

## Notes
- 0x00BDB750 carried `??$__uninitialized_copy@PAVC2DLineF@@...` while its landed caller 0x00BDB9F0 (`vector<CVertexShaderConstant>::operator=`)
  and reloc_bindings (witness 0x00BDB9F0) bind `__uninitialized_copy<const CVertexShaderConstant*, CVertexShaderConstant*>` to it; the tracker
  had it split_unknown over the two spellings, and the wrong name made Codex row 0x00A12D20's own `<C2DLineF*>` copy read EQ_AMBIG. The row is
  now an explicit instantiation of the shared STLport template (FABLE_STLP_OUTOFLINE_UNINIT_COPY, engine/CVertexShaderConstant.h); the local
  C2DVectorF / C2DLineF / __false_type / operator new models are gone. objcmp against HEAD: SAME (62 B). Strict HEADER_POLICY -> MATCH.
- The test is a new link-subject test (351 checks) replacing HEAD's model-only one. Its pick-any leaf COMDAT equals 0x00BDB9F0's copy
  (selection, size, sha1): no LNK2005. No table change; no T3 line.

## Coordinator's checks (land_check reports)
- screen ($L/s1e): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XT done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 0 of 0 table lines reproduced (0 through a slot), 0 not
(group) tracker against base.json: exactly the 1 expected moves; agree_pdb 34507, agree_std 5681

## Debt
None (HEAD's R-HOSTMODEL test replaced by a link-subject test).
