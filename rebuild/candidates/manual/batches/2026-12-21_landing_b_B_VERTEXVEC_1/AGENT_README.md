# B_VERTEXVEC_1: std::__copy_backward_ptrs<C3DVertex2*> 0x00A95A70 takes its caller's spelling on the shared headers; vector<C3DVertex2>::_M_fill_insert 0x00A97040 is ported off its row-local models

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_VERTEXVEC_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 4e565494a0. Gated at 854ee944f2: `KIT_B_VERTEXVEC_1_GATES_PASS` (`logs/land_check.log`).
**REVIEW** (binder port of row-local class / std models onto the shared headers; no header edit).

**Problem.** 0x00A95A70 was a stand-in (`CopyBackwardPtrs_Element32_00a95a70` over a size-only model) while its only caller, vector<C3DVertex2>::_M_fill_insert
0x00A97040, spells `std::__copy_backward_ptrs<C3DVertex2*, C3DVertex2*>` and emits its own pick-any copy (group 2 split_unknown). That copy differs from
retail 0x00A95A70, so a MATCH self and the binder's copy would be two different pick-any definitions of one symbol.

**Rows (2).**
- 0x00A95A70 `??$__copy_backward_ptrs@PAVC3DVertex2@@PAV1@@std@@YIPAVC3DVertex2@@PAV1@00ABU__false_type@0@@Z`: one explicit instantiation on stlport/fable_containers.h +
  engine/C3DVertex2.h (Ego_r.pdb, 0x20 bytes); MATCH; out of line and `__fastcall` through the existing FABLE_RETAIL_THEME_FILL_HELPERS_PASS30 opt-in (with
  FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD), no per-row flag, no header edit.
- Copy row (binder port) 0x00A97040 `?_M_fill_insert@?$vector@VC3DVertex2@@...@QAEXPAVC3DVertex2@@IABV3@@Z` (spelling unchanged): its row-local C3DVertex2 / vector /
  helper models are replaced by the shared headers (FABLE_RETAIL_STLP_VECTOR, _M_insert_overflow declaration only, THEME_FILL_HELPERS_PASS30, FILL_NOINLINE,
  FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N). RELOCATION_MATCH (leafeq). Every shared pick-any COMDAT comdat_cmp IDENTICAL to the self (5), to the landed homes
  0x00A95A10 (1), 0x00A94600 fill (1), 0x00A94950 (1), 0x00A96B30 (2), and 0x00ABD150 (0). No new row-local model.

**Names.** The self spelling is in no PDB name set (grep -F of the full mangled name in egor / fablewin / egod_carved: 0; their vector<C3DVertex2> members are
Dinkumware spellings). DESCRIPTIVE.tsv adds it, basis `one-source:caller-binding`. ORACLE_EDITS.tsv respells the stand-in catalog name. 0x00A97040 keeps its spelling.

**Not taken (found while building).** 0x00A95A10 / 0x00A94950 (__uninitialized_copy / __uninitialized_fill_n<C3DVertex2*>, MATCH on the same headers) and
_M_insert_overflow 0x00A96B30 (RELOCATION_MATCH as vector<C3DVertex2>::_M_insert_overflow, the type 0x00A97040 binds): 0x00A96B30 binds the two helpers under its
row-local `SKeyRecord32` spelling, and its respell is blocked because C3DPrimitive2::InitialiseFromMeshFileData 0x00A91640 (header vector, /d2inlT106) emits a
referenced pick-any copy of `?_M_insert_overflow@?$vector@VC3DVertex2@@...` that comdat_cmp reads DIFFERENT (its default inline helpers), and declaring it
there (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY) breaks that row (4344 -> 5717 bytes). Gate 6b of the first build caught it.

**Link items cleared (group 2 wrong binding).** 0x00A95A70.

**Home changes.** The self becomes the pick-any home of its instance; the caller's copy stays (IDENTICAL). No copy retired.

**Rows touched that are in band, not on B_LIST / out of band.** 0x00A97040 (copy row, in band, not on B_LIST). Nothing out of band.

**Moves.** EXPECTED_MOVES.tsv: 0x00A95A70 split_unknown -> agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: std::__copy_backward_ptrs<C3DVertex2*> 0x00A95A70 takes its caller's spelling on the shared headers and vector<C3DVertex2>::_M_fill_insert 0x00A97040 drops its row-local models, 2 rows, 1 tracker move`
- Body: `Link-first group 2 (account B, B2): the helper was a stand-in over a size-only model while _M_fill_insert spelt the C3DVertex2 instance and kept its own non-retail pick-any copy. The row now explicitly instantiates the shared header template over engine/C3DVertex2.h with the existing out-of-line fastcall opt-in (MATCH, leafeq); 0x00A97040 is ported onto stlport/fable_containers.h (RELOCATION_MATCH), its copies comdat_cmp IDENTICAL to the homes. Descriptive one-source:caller-binding name, catalog stand-in name respelt. Built at 4e565494a0.`
