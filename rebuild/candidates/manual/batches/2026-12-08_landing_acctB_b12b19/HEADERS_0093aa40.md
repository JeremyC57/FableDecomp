# Overlay opt-ins for row 0x0093AA40 (copied from the current repo header, add-only)
- engine/CAIStateGroup_BanditSitRoundCampfire.h: FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_INITCREATUREPOSITION -- the slot-3 override
  ?InitCreaturePosition@CAIStateGroup_BanditSitRoundCampfire@@UAE_NXZ (FableWin.pdb 0x02B7D360, public virtual; CAIStateGroupBase slot 3,
  retail vtable 0x0128B78C slot 3 = 0x0093AA40 per the row's own record). Declaration only, no layout change; off the default view like
  the INITIALISE opt-in (an includer that emits ??_7 would change slot 3). No FABLE_STATIC_ASSERT in the header (pin_asserts not needed).
