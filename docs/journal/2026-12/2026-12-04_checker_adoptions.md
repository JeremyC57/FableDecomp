# 2026-12-04 (Account A): four checker proposals from the Codex review adopted

Source: `handoff/CHECKER_REVIEW.md` in the owner's Codex next-50 hand-back. Each patch was read and reviewed (with the advisor), then
re-proved here; nothing from the ZIP was executed. The owner approved applying ranks 3, 10 (EH iterators only), 18 and 45 after the
review. Held, not applied: rank 41 (listed static-lifetime proof), rank 19 (OpenAL constructor column; collides with rank 41),
rank 10's GameCODA C-export lane (a naming-policy decision: new `SDK` verdict, vendor objects at grade time), rank 44 (needs the
final linked PE + MAP, which the row grader never sees).

## What changed in `tools/decomp_pipeline/`
- **Rank 3, `operator!=` templates** (`msvc_demangle.function_template_name`, `reloc_identity.label_agrees`): `??$?9` is parsed
  and compared with the same qualified-template check as `??$?8`. Before, `operator!=<CThing>` at 0x005CBDD2 always warned
  RELOC_NAME. Test: `tests/test_reloc_template_labels.py` (wrong operator, `std::`, const and wrong-argument labels rejected).
- **Rank 10, CRT EH iterators** (`label_agrees`): `??_L@YGXPAXIHP6EX0@Z1@Z` agrees only with `` `eh_vector_constructor_iterator' ``
  and `??_M@YGXPAXIHP6EX0@Z@Z` only with `` `eh_vector_destructor_iterator' `` (the catalog's spellings at 0x00F3FB96 /
  0x00BFEED8; the library-signature scan matches them to msvcrt.lib ehvecctr.obj / ehvecdtr.obj at high confidence, and 0x00F3FB96
  grades LIBRARY_MATCH; 0x00BFEED8 is a C++ reconstruction whose leaf `___ehvec_dtor@16` is not yet the CRT name); any other `??_L@` / `??_M@` spelling disagrees.
  Test: `tests/test_x86_eh_iteration.py` (swapped operation, `YA` convention, changed argument list, truncated / extended names).
- **Rank 18, fold ledger in the reloc check** (`registered_function_folds`, `check`): a spelling `rebuild/oracles/fold_list.tsv`
  records as folded reads as the kept spelling, only at the ledger's address, both for the one-identity-per-target check and for
  the label check. The tracker already read the ledger (R498-5). Two lines added at 0x0099A300 (below).
- **Rank 45, exact COFF function** (`function_relocs`, new `_coff_function_relocs`): when objdump's length-matched block does not
  name the leaf (objdump can attach another COFF section's local label; Codex reports 0x0092E3E0 and 0x00904310 grading a different function in
  its fixture objects), the
  relocations come from the single COFF public named by the leaf, if it has the retail length and only DIR32 / REL32
  relocations; otherwise the old choice stands. Coordinator changes to Codex's patch: no exception (falls back instead), the
  anonymous-namespace hash is wildcarded as in verify_and_land, and `RELOC_SECTION_LOG=1` prints each row where the branch is used.
- Controls written here, not Codex's: `tests/test_reloc_folds_sections.py` (fold honoured at its address; ledger line removed ->
  RELOC_IDENTITY + RELOC_NAME; call moved 16 bytes -> RELOC_IDENTITY; contradictory ledger rejected; synthetic COFF with a
  misnamed objdump block, hash wildcard, and fallbacks on wrong length, absent leaf and a SECREL relocation).

## Fold ledger lines (0x0099A300)
`??1CActionBase@CTCScriptedControl@@UAE@XZ` and `??1CActionTurnToFacePosition@NTCScriptedControl@@UAE@XZ` fold into the kept
`??1CBaseClassNonCopyable@@MAE@XZ` (Ego_r + FableWin; the catalog name). Evidence: both folded names are FableWin publics
(S_GPROC32 0x0255B7A0 / 0x02567480, tc_scripted_control.obj); retail ??_G 0x007185B0 and 0x00718630 (vtable 0x01265504 / 0x01265534
slot 0) call 0x0099A300; and each body, compiled with ~CBaseClass / ~CBaseClassNonCopyable (and ~CActionBase) in one TU as in
tc_scripted_control.cpp, grades RELOCATION_MATCH at 0x0099A300 under strict leaf and strict relocations (c7 01 <??_7CBaseClass
0x01231710> c3). Alone in its TU, ~CActionTurnToFacePosition is 11 bytes (it calls ~CActionBase), so the TU shape matters.
No landed row spells either folded name yet, so the tracker does not move.

## Effect on landed rows
- Strict re-grade (headers, leaf, relocations) of the 39 rows that relocate `??$?9`, `??_L@` / `??_M@`, the two iterators
  themselves and the 0x0099A300 rows, with the old and the new checker: four rows go from RELOC_IDENTITY (a RELOC_NAME warning) to
  RELOCATION_MATCH: 0x0064C869 (`operator!=<CThing>`), 0x00C6A280, 0x00C6A2E0, 0x00C75440 (EH iterators). No row goes the other
  way; the other 35 grade the same (0x00C6A340 / 0x00C75980 still fail on an unrelated `??1CDspGain@@UAE@XZ` binding conflict).
- Rank 45 on 546 rows with objects cached from the next-50 landing grades: no row's relocation set changes. The landed 0x0092E3E0
  and 0x00904310, re-graded strict old vs new with `RELOC_SECTION_LOG=1`, grade the same and the new branch does not fire: Codex's
  failure is in its own fixture sources and was not reproduced here (the synthetic COFF test covers the mechanism). A full-corpus
  re-grade was not run; rows where the branch fires show up under `RELOC_SECTION_LOG=1`. `reloc_rename.py` keeps its own copy of
  the objdump block selection without this fix.
- The 4 gains are a floor: rows that call `operator!=<CThing>` or reach the iterators through a plain `new T[n]` without naming
  them in the source were not in the 39 and can only gain.
- These checker changes land no row by themselves: the hand-back rows they were proposed for (0x00848020 for rank 3, Codex's
  rank-18 / rank-45 source reworks) are not graded or landed here and stay reserved in UNMATCHED_ROWS.
- Production callers (verify_and_land, name_gate, rtti_bases) import the patched `tools/decomp_pipeline/msvc_demangle.py`; the
  older copy in `naming/` is read only by a few archived agent tools (nf303) by explicit path.

| row | old | new |
|---|---|---|
| 00401400 | LEAF_MISMATCH(?VectorDestructorIterator@@YGXPAXIHP6IX0@Z@Z) | LEAF_MISMATCH(?VectorDestructorIterator@@YGXPAXIHP6IX0@Z@Z) |
| 0064c869 | RELOC_IDENTITY | RELOCATION_MATCH |
| 007185b0 | LEAF_MISMATCH(?CActionBase_scalar_deleting_destructor@@YIPAXPAUCActionBase) | LEAF_MISMATCH(?CActionBase_scalar_deleting_destructor@@YIPAXPAUCActionBase) |
| 00718630 | LEAF_MISMATCH(?CActionTurnToFacePosition_scalar_deleting_destructor@@YIPAX) | LEAF_MISMATCH(?CActionTurnToFacePosition_scalar_deleting_destructor@@YIPAX) |
| 00719120 | HEADER_POLICY | HEADER_POLICY |
| 0083f9b0 | HEADER_POLICY | HEADER_POLICY |
| 0099a300 | RELOCATION_MATCH | RELOCATION_MATCH |
| 00bfe96b | LIBRARY_MATCH | LIBRARY_MATCH |
| 00bfeed8 | LEAF_MISMATCH(___ehvec_dtor@16) | LEAF_MISMATCH(___ehvec_dtor@16) |
| 00c08880 | HEADER_POLICY | HEADER_POLICY |
| 00c0a9a0 | HEADER_POLICY | HEADER_POLICY |
| 00c0b200 | HEADER_POLICY | HEADER_POLICY |
| 00c22840 | HEADER_POLICY | HEADER_POLICY |
| 00c239b0 | HEADER_POLICY | HEADER_POLICY |
| 00c23e00 | HEADER_POLICY | HEADER_POLICY |
| 00c24050 | HEADER_POLICY | HEADER_POLICY |
| 00c2d2f0 | LEAF_MISMATCH(??0C3DMeshVolume_00c2d2f0@@QAE@PAXPBUC3DVector_00c2d2f0@@000) | LEAF_MISMATCH(??0C3DMeshVolume_00c2d2f0@@QAE@PAXPBUC3DVector_00c2d2f0@@000) |
| 00c2d3b0 | LEAF_MISMATCH(??1CArtResourceSet_00c2d3b0@@QAE@XZ) | LEAF_MISMATCH(??1CArtResourceSet_00c2d3b0@@QAE@XZ) |
| 00c39130 | RELOC_IDENTITY | RELOC_IDENTITY |
| 00c3cb30 | HEADER_POLICY | HEADER_POLICY |
| 00c3e2a0 | HEADER_POLICY | HEADER_POLICY |
| 00c3efa0 | HEADER_POLICY | HEADER_POLICY |
| 00c3f030 | HEADER_POLICY | HEADER_POLICY |
| 00c592c0 | RELOCATION_MATCH | RELOCATION_MATCH |
| 00c592f0 | LEAF_MISMATCH(?UpdateEnvelope@CLimiter@@QAEXXZ) | LEAF_MISMATCH(?UpdateEnvelope@CLimiter@@QAEXXZ) |
| 00c59570 | LEAF_MISMATCH(??0CLimiter@@QAE@XZ) | LEAF_MISMATCH(??0CLimiter@@QAE@XZ) |
| 00c69680 | RELOCATION_MATCH | RELOCATION_MATCH |
| 00c69880 | RELOCATION_MATCH | RELOCATION_MATCH |
| 00c698d0 | RELOCATION_MATCH | RELOCATION_MATCH |
| 00c69990 | RELOCATION_MATCH | RELOCATION_MATCH |
| 00c6a280 | RELOC_IDENTITY | RELOCATION_MATCH |
| 00c6a2e0 | RELOC_IDENTITY | RELOCATION_MATCH |
| 00c6a340 | RELOC_IDENTITY | RELOC_IDENTITY |
| 00c6a650 | HEADER_POLICY | HEADER_POLICY |
| 00c6a780 | HEADER_POLICY | HEADER_POLICY |
| 00c75440 | RELOC_IDENTITY | RELOCATION_MATCH |
| 00c75530 | RELOCATION_MATCH | RELOCATION_MATCH |
| 00c75980 | RELOC_IDENTITY | RELOC_IDENTITY |
| 00f3fb96 | LIBRARY_MATCH | LIBRARY_MATCH |
