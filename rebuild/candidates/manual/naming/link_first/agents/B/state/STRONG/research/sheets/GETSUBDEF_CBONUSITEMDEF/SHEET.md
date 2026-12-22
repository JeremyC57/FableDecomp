# GETSUBDEF_CBONUSITEMDEF (all five SR8 groups of home 007e1d30: one kit)

## Names
- 007e1d30 CDefClassBase::GetSubDef<CBonusItemDef>, name already right and the home pick-any: Ego_r.pdb and FableWin.pdb, and the literal "CBonusItemDef" in the body (read). No edit.
- 007e1eb0 new self CTCCarriedActionUseRead::OnActionUse(CThing&), public virtual: both PDBs, and vtable slot 28 as its landed siblings 007ed870 007edbe0 007edd60 (read). Old label "vfunc_28".

## Rows to edit (rows.tsv has symbols, recipes and opt-ins)
- 007e1eb0: new self; row-local model goes, shared headers; its own GetSubDef copy goes.
- 007ed870: own copy goes. Three more callees get right names: 005d8e50 ReturnToInventory, 006644f0 SetCurrentAction, 007ed780 the CCreatureAction_ShowItemToThing constructor.
- 007edbe0, 007edd60: own copy goes.
- 00847be0: name was right, but its copy is STRONG and differs (153 v 182 bytes). The recipe emits the shared body.
- 007eda90: right name, IDENTICAL pick-any copy. Nothing.
- No other landed row binds or defines the name.

## Settled, do not decide again
- The header opt-ins are all at HEAD; no header edit.
- 5 recipes RELOCATION_MATCH in the wave 2 screen; the GetSubDef copy equals the home in each (objects on disk).
- The spelling of 005d8e50 and 006644f0 that 007ed870 drops is still used by 007ed560 (and 007ed0a0 007ed170): those lines stay, see tables.tsv. Not part of this kit.

## To check before the build
- comdat_cmp of SetDynamicCast<CDefClassBase const> on CDefPointer<CBonusItemDef const> against the LANDED 00592ee3: a comparison with an old trial object said DIFFERENT at equal size (47 v 47). Pick-any, not called, in all five recipes. If the landed copy also differs, find out which body is retail's before gating.
- HasTC (004118c0) and ??1CCreatureAction_ShowItemToThing (007ed750): new unreferenced pick-any copies; the source of both homes shows the pick-any form (inferred, not compared).

## Follow-up, not needed here
- 007edbe0 emits pick-any ??1CCreatureAction_UseWallMount@@UAE@XZ; its home 007df380 still has the stand-in self ?DestroyMembers@CCreatureAction_007df380@@QAEXXZ (FableWin.pdb has the right name; binder 007df770).

STATUS: READY
