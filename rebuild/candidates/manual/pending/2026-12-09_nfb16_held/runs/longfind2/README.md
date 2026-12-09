# run longfind2 (agent NFB16): DRAFT, NOT READY TO LAND

Binder ports for 4 longfind binders that are already on stlport/fable_map.h. Each one moves its find call to the member-template
spelling that longfind1 gave the self:
- 0x00801920: FABLE_RETAIL_STLP_TREE_CONSTFIND -> _CONSTFIND_TEMPLATE_BODY (calls 0x008014F0).
- 0x0055F3B0: + FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE (calls 0x00566F50).
- 0x007735D0: + FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE (calls 0x00701FC0).
- 0x008028D0: + FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE (calls 0x007F9830).

All 4 grade RELOCATION_MATCH, both non-strict and strict, at HEAD tables (runwork/longfind2_work/grade_new_*.txt).

## Not done
- TABLE_CHANGES. Each port would delete one line and add one: delete the non-template `?find@?$_Rb_tree@...` line, add the `??$find@...`
  line, same target, this row as witness.
- The census of other landed objects that reference the non-template spellings, which decides whether those lines can be deleted.
  0x00773790 (GetAttitudeSellPriceMultiplier) calls 0x00701FC0 too, and the engine/CTargetingDef.h includers may instantiate the inline
  TargetingRanges.find. The census was killed partway: x/lf/cen holds partial objects.
- The rest of the gates (pk, after-tables, witness, land_check, post simulation).
