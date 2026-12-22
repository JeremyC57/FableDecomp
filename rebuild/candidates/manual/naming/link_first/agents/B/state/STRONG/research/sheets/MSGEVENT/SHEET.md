# MSGEVENT

## Names
- 00969760 CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind2<IsOfType,IsTargettedAtThing> >: both PDBs (read); it calls 008d46d0, the FindMostRecentMessage of the same filter (read). Its twin 0091a670 is the Bind3 instance.
- 006af290 CMessageEventFilter_IsTargettedAtThing(const CThing&): Ego_r 006c9980, FableWin 02111e70; 13 landed binders.
- 006af2b0 CMessageEventFilter_IsOriginatedByThing(const CThing&): name right, only the selection changes.
- 008d46d0, 0090dee0 FindMostRecentMessage<Bind2<IsOfType, IsTargettedAtThing / IsOriginatedByThing> >: both PDBs; homes unchanged, already pick-any.

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 006af290: self respelt (it is the IsTargettedAtThing ctor, not IsOriginatedByThing) and strong -> pick-any. Only the ctor home changes to pick-any (rule 3 b: body already inline in engine/CMessageEventFilters.h, plus an address-of helper in the row).
- 006af2b0: strong -> pick-any, name unchanged; needed because 009415b0 newly emits a pick-any copy. Only the ctor home changes to pick-any (rule 3 b: body already inline in engine/CMessageEventFilters.h, plus an address-of helper in the row).
- 00969760: new self; explicit instantiation of the shared member template (engine/CAIStateGroupBase.h)
- 009683a0: binds the new 00969760 name, the right ctor and the template 008d46d0; the opt-in ..._CREATURE_POINTER_OWNER_PASS32 keeps its ??_G copy equal to 004d6931
- 0091cdc0: binds 008d46d0 and 006af290 under their right names (shared filter headers)
- 00922600: binds 008d46d0 right
- 009226b0: binds 008d46d0 and 006af290 right
- 0092c5a0: binds 008d46d0 and 006af290 right; gains two differing, unreferenced pick-any copies (GetTC<CTCCreatureModeManager> 70 v 75 bytes, home 005cc447; PeekTC<const CTCEntityEvents> 67 v 75, home 005d86e5): two `pick-any debt` lines, both homes stand earlier in catalog order
- 0097d360: binds 008d46d0 right (class, not struct, CFilter_Bind2)
- 009415b0: binds 0090dee0 and the ctor right
- 008d04e0: binds 008d46d0 right; row-local filter / event / manager models replaced by the shared headers

## Header edits (from SR14/recipes/headers.patch; take only these files)
- engine/CMessageEventFilters.h: new add-only opt-in FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_UID_CTOR (the UID constructor of FableWin.pdb 0x02B00F90, one PDB; expanded in place)

## Settled, do not decide again
- 006af1e0 is on A's in-flight list, so it is left OUT. Its right self is ??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z (both PDBs; recipe recipes/006af1e0.cpp grades MATCH, stays strong). 12 landed rows already refer to that name; the kit adds references to it, no definition.
- 009415b0 must not land before 006af2b0 is pick-any.
- The comments in the recipes that call 006af290 / 006af2b0 a "strong home" are out of date once this kit lands; change the wording.

STATUS: READY without 006af1e0 (tried: every row in 'Rows to edit' graded MATCH / RELOCATION_MATCH in SR14's tree; not run: gate, behaviour tests; five of the six landed 006af2b0 copies read as EQUAL, 00958770 not compared). 006af1e0 WAITS for A.
