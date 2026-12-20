# B_HEAPPOP_1: __pop_heap 0x00A462A0 and sort_heap 0x00A466F0 over C3DSkeletalBoneMorph leave their local stand-ins for the shared STLport heap and C3DSkeletalBoneMorph headers, with the spellings their callers bind

Account B link-first kit (B2, group 2 follow-up of B_BONEHEAP_1). Built with `respell_batch.py prep / build --headers` (hand row edits;
`logs/B_HEAPPOP_1.tsv`, `logs/edits.patch`). Built at 8943a6176a. Gated at acc71aea68.
**REVIEW** (self respells of two row-local stand-ins onto the shared headers; no header edit; the follow-up B_BONEHEAP_1 named in its FINDINGS).

**Problem.** __partial_sort 0x00A46940 binds the STLport spellings `??$__pop_heap@PAVC3DSkeletalBoneMorph@@...@std@@YIX...` (0x00A462A0)
and `??$sort_heap@PAVC3DSkeletalBoneMorph@@...@std@@YIX...` (0x00A466F0). Both rows were row-local stand-ins (local CCharString /
C3DSkeletalBoneMorph models, plain global functions) spelt `?__pop_heap@@YIX...PAJ@Z` and `?sort_heap@@YIX...`; sort_heap bound __pop_heap by
the non-template spelling and __pop_heap bound __adjust_heap 0x00A46040 as the non-template `?__adjust_heap@@YIXPAVC3DSkeletalBoneMorph@@JJ...`
(probe: 0x00A462A0 split_unknown, 0x00A466F0 split_fixable).

**Rows (2).**
- 0x00A462A0 self respell `?__pop_heap@@YIXPAVC3DSkeletalBoneMorph@@00V1@P6I_NABV1@2@ZPAJ@Z` ->
  `??$__pop_heap@PAVC3DSkeletalBoneMorph@@V1@P6I_NABV1@0@ZH@std@@YIXPAVC3DSkeletalBoneMorph@@00V1@P6I_NABV1@2@ZPAH@Z`: one explicit
  instantiation of the stlport/fable_containers.h FABLE_RETAIL_STLP_HEAP body (out-of-line __fastcall __pop_heap over the declared
  __adjust_heap; the form of the landed CAnimationEntry row 0x005E21F0) over engine/C3DSkeletalMorph.h C3DSkeletalBoneMorph (existing
  FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30; Ego_r.pdb / FableWin.pdb 20-byte element, implicit copy / assignment) and fable_string.h CCharString.
  Flags unchanged (none; the template is __fastcall through FABLE_STLP_FASTCALL). RELOCATION_MATCH (as at HEAD), pk_all NEQ 0. It now binds
  0x00A46040 as `??$__adjust_heap@PAVC3DSkeletalBoneMorph@@HV1@P6I_NABV1@0@Z@std@@...`, the spelling __make_heap 0x00A46350 binds.
- 0x00A466F0 self respell `?sort_heap@@YIXPAVC3DSkeletalBoneMorph@@0P6I_NABV1@1@Z@Z` ->
  `??$sort_heap@PAVC3DSkeletalBoneMorph@@P6I_NABV1@0@Z@std@@YIXPAVC3DSkeletalBoneMorph@@0P6I_NABV1@1@Z@Z`: explicit instantiation of the
  FABLE_RETAIL_STLP_SORT_HEAP_BODY body (pop_heap / __pop_heap_aux inline) with FABLE_RETAIL_STLP_HEAP's out-of-line __pop_heap (the form of the
  landed row 0x005E2FB0), same headers. Flags unchanged (none). RELOCATION_MATCH (as at HEAD), pk_all NEQ 0; __pop_heap is called out of line
  as in retail and its pick-any copy is IDENTICAL to the new self 0x00A462A0.
- comdat_cmp of the shared pick-any COMDATs: 0x00A466F0 v 0x00A462A0 5 shared / 0 differ; 0x00A462A0 v __partial_sort 0x00A46940 (HEAD)
  3 / 0, v __make_heap 0x00A46350 (HEAD) 3 / 0; 0x00A466F0 v 0x00A46940 3 / 0. No row-local class model is left in either row. The behaviour
  tests are self-contained copies of the old shapes and are left unchanged.

**Names.** grep -F of the full spellings in egor / fablewin / egod_carved: sort_heap 0 / 1 / 0 (FableWin.pdb
`??$sort_heap@PAVC3DSkeletalBoneMorph@@P6I_NABV1@0@Z@std@@...`: one PDB set, proven, no descriptive line), __pop_heap 0 / 0 / 0 (the PDBs
are Dinkumware): DESCRIPTIVE.tsv adds it (`one-source:caller-binding`, the binding of __partial_sort 0x00A46940). The two old non-template
spellings lose their only binders; TABLE_CHANGES deletes them (definer_check 0 kept).

**Link items cleared (group 2 wrong binding).** 0x00A462A0 (split_unknown -> agree_descriptive), 0x00A466F0 (split_fixable ->
agree_pdb). Neither is on B_LIST (both in band, not on B_LIST): they are the B_BONEHEAP_1 follow-up main asked for. 0x00A46040 loses its
third spelling (`?__adjust_heap@@...`) but stays split at this base until B_BONEHEAP_1 (committed by B, not yet landed) respells its self
(FINDINGS.tsv); this kit does not touch 0x00A46040's source, so the two kits are independent.

**Home changes.** None (each row stays the home of its own instance; no copy retired).

**Rows touched that are in band, not on B_LIST / out of band.** 0x00A462A0, 0x00A466F0 (in band, not on B_LIST). Nothing out of band.
In no pause file.

**Moves.** EXPECTED_MOVES.tsv: 0x00A462A0 split_unknown -> agree_descriptive (the build predicts agree_std; the DESCRIPTIVE line makes it
agree_descriptive), 0x00A466F0 split_fixable -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: __pop_heap 0x00A462A0 and sort_heap 0x00A466F0 over C3DSkeletalBoneMorph move onto the shared STLport heap and C3DSkeletalBoneMorph headers with the spellings __partial_sort binds, 2 rows, 2 tracker moves`
- Body: `Link-first group 2 follow-up (account B, B2): two row-local stand-ins spelt as plain global functions now are explicit instantiations of the fable_containers.h STLport heap bodies (FABLE_RETAIL_STLP_HEAP / _SORT_HEAP_BODY, the landed 0x005E21F0 / 0x005E2FB0 forms) over engine/C3DSkeletalMorph.h + fable_string.h, flags unchanged, both RELOCATION_MATCH, pick-any copies IDENTICAL; sort_heap takes its FableWin.pdb name, __pop_heap a descriptive one-source:caller-binding name. Built at 8943a6176a.`
