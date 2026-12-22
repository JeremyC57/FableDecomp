# GETDEF_CCREATUREABILITYDEF: 0043FFA0 is GetDef<CCreatureAbilityDef>, not <CHeroAbilityDef>
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0043ffa0 public: bool __thiscall CDefinitionManager::GetDef<class CCreatureAbilityDef>(long, class CDefPointer<class CCreatureAbilityDef const> *) const. FableWin.pdb (one PDB, exact spelling). Read: UseAbility 00665510 hands the def to virtual slot 72 (+0x120); in the CThingPlayerCreature vtable 012457FC that slot holds landed SetActionForMelee(const CCreatureAbilityDef&) 006AABE0 (both PDBs), in the CThingCreatureBase vtable 0125AC0C it holds 0066A4E0. No PDB has GetDef<CHeroAbilityDef>(long).
- 0066a4e0 protected: virtual bool __thiscall CThingCreatureBase::SetActionForMelee(class CCreatureAbilityDef const &). FableWin.pdb (one PDB, exact spelling); the row had the invented form (int), public and not virtual.
## Rows to edit (3; symbols, drafts and opt-ins: rows.tsv)
- 0043ffa0 (home): explicit instantiation of the shared header body (draft in src/; form of SR8 recipe 0078b230, graded); strong -> pick-any
- 0066a4e0 (home): real parameter type, protected virtual (draft in src/); body stays `return false`
- 00665510: drop the local def models and the stand-in body, take the shared ones, call SetActionForMelee(*def) (draft in src/)
## Header edits
- none
## Settled, do not decide again
- The def is passed by reference: the same push as the old pointer.
- No landed row names 0066A4E0 in a call; the vtable uses the address only (read).
- The nine other GetDef(long) homes have the same body: only the def type of the caller tells them apart.
## Read or inferred, other groups
- Rule 3 decides the kit: the copy of 0043FFA0 emitted by 00665510 must become equal to the home (comdat_cmp).
- Fallback for 00665510: keep the local models, only respell T, SetActionForMelee and GetDef (QBE), and delete the stand-in body, so that no fake copy of 0043FFA0 is emitted.
- Correct the header comment of 00665510 ("propagated label", slot 72 "UseAbilityDef").

STATUS: READY TO TRY (compile 3 rows; 00665510 on the shared headers is the open one)
