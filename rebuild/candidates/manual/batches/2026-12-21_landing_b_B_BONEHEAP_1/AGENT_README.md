# B_BONEHEAP_1: __adjust_heap<C3DSkeletalBoneMorph*> 0x00A46040 leaves its local stand-in for the shared STLport heap and C3DSkeletalBoneMorph headers, so __push_heap 0x00A45BC0 is bound by its own spelling

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_BONEHEAP_1.tsv`, `logs/edits.patch`). Built at 963fea16ee. Gated at 8a755922e2.
**REVIEW** (second B2i kit; self respell of a row-local stand-in onto the shared headers; no header edit).

**Problem.** __push_heap<C3DSkeletalBoneMorph*> 0x00A45BC0 carries the STLport spelling
`??$__push_heap@PAVC3DSkeletalBoneMorph@@HV1@P6I_NABV1@0@Z@std@@YIXPAVC3DSkeletalBoneMorph@@HHV1@P6I_NABV1@2@Z@Z`, but its only caller,
__adjust_heap 0x00A46040, was an 11-line row-local stand-in (local CCharString, MorphVector and C3DSkeletalBoneMorph models, global
`_Adjust_heap` / `_Push_heap` templates) and bound it as `??$_Push_heap@VC3DSkeletalBoneMorph@@...` (link probe: wrong_nonrow_copy_pickany),
while 0x00A46040 itself was spelt `??$_Adjust_heap@...` although its caller __make_heap 0x00A46350 binds the STLport
`??$__adjust_heap@PAVC3DSkeletalBoneMorph@@HV1@P6I_NABV1@0@Z@std@@...` spelling.

**Rows (1).**
- 0x00A46040 self respell `??$_Adjust_heap@VC3DSkeletalBoneMorph@@P6I_NABV1@0@Z@@YIXPAVC3DSkeletalBoneMorph@@HHV0@P6I_NABV0@2@Z@Z` ->
  `??$__adjust_heap@PAVC3DSkeletalBoneMorph@@HV1@P6I_NABV1@0@Z@std@@YIXPAVC3DSkeletalBoneMorph@@HHV1@P6I_NABV1@2@Z@Z`: one explicit
  instantiation of the STLport 4.6 _heap.c body in stlport/fable_containers.h (existing FABLE_RETAIL_STLP_DECAL_HEAP) over
  engine/C3DSkeletalMorph.h C3DSkeletalBoneMorph (existing FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30; Ego_r.pdb / FableWin.pdb 20-byte
  element, implicit copy / assignment) and fable_string.h CCharString (FABLE_RETAIL_CCHARSTRING). Row flags unchanged (`/O2 /Oy /Gr`, as at
  HEAD). RELOCATION_MATCH (as at HEAD), pk_all NEQ 0: its __push_heap pick-any copy is EQ to retail 0x00A45BC0 (179 bytes, called out of
  line as in retail). No row-local class model is left. Its behaviour test is a self-contained copy of the old shape and is left unchanged.
- comdat_cmp of the new object's shared pick-any COMDATs: vs the self 0x00A45BC0 (HEAD) 3 shared / 0 differ; vs __make_heap 0x00A46350
  (HEAD) 3 / 0.

**Names.** grep -F of the full spellings in egor / fablewin / egod_carved: __adjust_heap 0 / 0 / 0, __push_heap 0 / 0 / 0 (the PDBs are
Dinkumware). DESCRIPTIVE.tsv adds both (`one-source:caller-binding`: 0x00A46350 binds the __adjust_heap spelling, 0x00A46040 now binds the
__push_heap one). Old spellings `??$_Adjust_heap@...` (no binder) and `??$_Push_heap@...` (only binder 0x00A46040): TABLE_CHANGES deletes
the latter; definer_check 0 kept.

**Link items cleared (group 2 wrong binding).** 0x00A45BC0 (split_unknown -> agree_descriptive). 0x00A46040 is renamed onto the
spelling its __make_heap caller binds but stays split: __pop_heap 0x00A462A0 (row-local model, in band, not on B_LIST) binds it as the
non-template `?__adjust_heap@@YIXPAVC3DSkeletalBoneMorph@@JJV1@P6I_NABV1@2@Z@Z` (FINDINGS.tsv; follow-up: port 0x00A462A0 and sort_heap
0x00A466F0, same shape).

**Home changes.** None (0x00A46040 stays the home of its instance; 0x00A45BC0 stays the pick-any home of __push_heap; no copy retired).

**Rows touched that are in band, not on B_LIST / out of band.** 0x00A46040 (self, in band, not on B_LIST: the caller row the on-list
0x00A45BC0 needs). Nothing out of band. In no pause file.

**Moves.** EXPECTED_MOVES.tsv: 0x00A45BC0 split_unknown -> agree_descriptive (the build predicts agree_std; the DESCRIPTIVE line makes it
agree_descriptive).

**Left.** 0 lines.

## Landing
- Queue subject: `land: __adjust_heap<C3DSkeletalBoneMorph*> 0x00A46040 moves onto the shared STLport heap and C3DSkeletalBoneMorph headers with the spelling __make_heap binds, so __push_heap 0x00A45BC0 is bound by its own spelling, 1 row, 1 tracker move`
- Body: `Link-first group 2 (account B, B2): 0x00A46040 was a row-local stand-in spelt _Adjust_heap that bound __push_heap 0x00A45BC0 as _Push_heap. It is now one explicit instantiation of the fable_containers.h STLport heap body over engine/C3DSkeletalMorph.h + fable_string.h (existing opt-ins, flags unchanged), RELOCATION_MATCH, its __push_heap copy EQ to retail; two descriptive one-source:caller-binding names. Built at 963fea16ee.`
