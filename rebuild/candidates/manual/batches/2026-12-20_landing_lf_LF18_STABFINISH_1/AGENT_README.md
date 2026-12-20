# LF18_STABFINISH_1: CCreatureAction_StabbedToDeath's FinishAction override (vftable slot 4) takes its own PDB name instead of CCreatureAction_Die's, on the shared virtual model (group-1 collision cleared; its base-call binding resolves)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF18_STABFINISH_1.tsv`, `logs/edits.patch`). Built at 0bf9b0aeba. Gated at 0bf9b0aeba: `KIT_LF18_STABFINISH_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0087E840 `?FinishAction@CCreatureAction_StabbedToDeath@@UAEXXZ` (was `?FinishAction@CCreatureAction_Die@@UAEXXZ`).

**Headers.** none. The row uses the existing engine/CCreatureAction_StabbedToDeath.h virtual model (FABLE_RETAIL_CCREATUREACTION_STABBEDTODEATH_VIRTUAL_MODEL, which already declares slot 4 at 0x0087E840) over engine/CCreatureActionBase.h with FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE.

**Form:** a mis-named virtual override respelled from its RTTI slot plus two PDB sets (as the mis-named-??_G ruling does for deleting destructors), ported onto the class's existing shared virtual model. The twin 0x008ED830 (CCreatureAction_Die::FinishAction, agree_pdb) keeps its spelling.
**Binders.** curbind (current-sha census) finds no binder of 0x0087E840 under any spelling; the old spelling stays defined at 0x008ED830, so no LEFT line. The row's own call to 0x00694430 moves from the made-up ?FinishAction@Base@@UAEXXZ (unresolved) to the landed self ?FinishAction@CCreatureActionBase@@UAEXXZ (HAND line).
**Row.** The probe grades RELOCATION_MATCH: the base call, PCreature (+0x08) through the header's CIntelligentPointer<CThingCreatureBase>::operator-> (GetPItem 0x00A01B50), CThing::Kill 0x004C9B80. Row-local Base / CCreatureAction_Die / RetObj / SubObj models leave; none are added. The object gains only unreached no-home pick-any copies of CIntelligentPointer<CThingCreatureBase>::Get / operator->; it emits no vftable. The behaviour test keeps its self-contained copy of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (2).** group 1 collision cleared: ?FinishAction@CCreatureAction_Die@@UAEXXZ (0x0087E840 leaves for its own PDB spelling; 0x008ED830 keeps it); unresolved binding resolved: 0x0087E840's call to 0x00694430 now binds ?FinishAction@CCreatureActionBase@@UAEXXZ.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0087e840 rtti_conflict -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCreatureAction_StabbedToDeath's FinishAction override (vftable slot 4) takes its own PDB name instead of CCreatureAction_Die's, on the shared virtual model (group-1 collision cleared; its base-call binding resolves), 1 rows, 1 tracker moves (LF3 kit LF18_STABFINISH_1)`
- Body: `The stabbed-to-death action's finish step takes its own name from its vtable slot and both PDBs, instead of sharing the plain death action's name. Built at 0bf9b0aeba: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
