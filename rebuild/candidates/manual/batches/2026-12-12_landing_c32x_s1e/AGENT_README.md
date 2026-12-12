# C32X run s1e: 0x00BDB750 self respell to __uninitialized_copy<const CVertexShaderConstant*, CVertexShaderConstant*> (in place)

Coordinator ruling 2026-12-12. Land s1e first, then s1d (0x00A12D20).

| Row | Old leaf | New leaf | Test |
|---|---|---|---|
| 0x00BDB750 | `??$__uninitialized_copy@PAVC2DLineF@@PAV1@@std@@YIPAVC2DLineF@@PAV1@00ABU__false_type@0@@Z` | `??$__uninitialized_copy@PBVCVertexShaderConstant@@PAV1@@std@@YIPAVCVertexShaderConstant@@PBV1@0PAV1@ABU__false_type@0@@Z` | tests/00bdb750_test.cpp: new, links the row object (HEAD's was model-only); 351 checks |

## Why
HEAD gave the C2DLineF name to two addresses. That name belongs to 0x00A13490 (56 B, witness 0x00A13800). The landed caller
0x00BDB9F0 `vector<CVertexShaderConstant>::operator=` calls 0x00BDB750, and reloc_bindings already binds the CVertexShaderConstant
spelling to it (witness 00bdb9f0). No PDB set names either instance, so this rests on the landed caller and the element class
(Ego_r CVertexShaderConstant, 16 bytes; Ego_r has vector<CVertexShaderConstant> members, clear 0x00BC3330).

## Source
The row uses the shared engine/CVertexShaderConstant.h and stlport/fable_containers.h (FABLE_STLP_OUTOFLINE_UNINIT_COPY: the
noinline __fastcall body). It replaces the local C2DVectorF / C2DLineF / __false_type / operator new models with an explicit
instantiation of the shared template.

## Gates
- Grades: HEAD plain MATCH, strict HEADER_POLICY. New: plain MATCH, strict MATCH. Test PASS.
- objcmp against HEAD: SAME (62 B, 0 relocations); only the name changes.
- pk: 1 EQ, 1 NOADDR (the pick-any `_Construct<CVertexShaderConstant>`). gained: 0 holds.
- Post pk replay (evidence/POSTPK_S1E_S1D.txt, s1e landed first): s1e OK, s1d 0x00A12D20 OK (3 EQ; the EQ_AMBIG is gone).
- Link: the leaf is a pick-any COMDAT (selection 2, 62 B). The landed 0x00BDB9F0 object emits the same symbol with the same
  selection, size and sha1 (work/comdat.py), so there is no LNK2005.
- TABLE_CHANGES: none. tabdiff finds no binding gone or missing; the CVertexShaderConstant binding already exists.
- Tracker: 1 move, 00bdb750 `split_unknown -> agree_std` (EXPECTED_MOVES). The group sim of s1e + s1d gives the same single move
  (evidence/GROUP_TRACKER_SIM_S1E_S1D.tsv).
- T3_PORT_QUEUE (case-insensitive grep for 00bdb750): no line (evidence/T3_GREP.txt).
