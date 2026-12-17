# P5C_TCB_2: CThingCreatureBase::GetCombatType becomes an Option S thin row of GetPCombatTypeDef's unit, and GetPrefferedCombatDistance binds the const GetPCombatTypeDef, 2 rows, 2 tracker moves

Small follow-up to P5C_TCB_1 (agent C, PLAN5 round 10, unit class:CThingCreatureBase), at the coordinator's request.

**0x00662170 GetCombatType (self).** The row was the free stand-in `?CPixelShader_CountReferences@@YIKPAVCPixelShader@@@Z`. The landed
GetPCombatTypeDef row 0x00664D40 defines `?GetCombatType@CThingCreatureBase@@QBEJXZ` strongly, out of line, and expands it inline in
GetPCombatTypeDef (its 268-byte leaf needs the inline body: dropping the definition turns it into a call, and an `inline` definition still
emits a pick-any copy beside the strong home). That is retail's own shape, one compiland, so 0x00662170 becomes an Option S thin row of
0x00664D40 (the 0x008E3700 precedent, OPTION_S.tsv). 0x00664D40 is unchanged. The leaf's 13 bytes equal the retail oracle; proof is leafeq
(stand-in -> PDB self). The test is rewritten as a self-contained behaviour test with the same pass pattern. ORACLE_EDITS.tsv renames the
catalog name `_global::GetMember_dword0xe0_deref0x124_00662170` to `CThingCreatureBase::GetCombatType`; without it the address would land
as catalog_standin (FINDINGS.tsv line).

**0x00667C00 GetPrefferedCombatDistance (binder of 0x00664D40).** Its local model declared `CDefPointer<CCombatTypeDef>
GetPCombatTypeDef() const`. It now declares the PDB `CDefPointer<const CCombatTypeDef>`, with the local ref-count helpers made const
(`mutable` count). The leaf is byte-identical; only the callee's spelling changes.

**Moves (2).** 00662170 and 00664D40: split_fixable -> agree_pdb.

**LEFT.** The X8b line 00669640 (GetDef<CCombatTypeDef>, the S2_K002 strong DIFFERENT caller copy in 0x007363A0) is not touched here:
it is a port of 0x007363A0, not of this unit's rows.

- Queue subject: `land: P5C_TCB_2, CThingCreatureBase::GetCombatType becomes an Option S thin row of GetPCombatTypeDef's unit and GetPrefferedCombatDistance binds the const GetPCombatTypeDef, 2 rows, 2 tracker moves`
- Body: `PLAN5 lane C round 10, unit class:CThingCreatureBase (P5C_TCB_1 follow-up). 0x00662170 drops its CPixelShader_CountReferences stand-in and becomes an Option S thin row of 0x00664D40, whose TU defines ?GetCombatType@CThingCreatureBase@@QBEJXZ out of line and inline-expands it, as retail (leafeq; ORACLE_EDITS fixes the catalog name). Binder 0x00667C00 declares CDefPointer<const CCombatTypeDef> GetPCombatTypeDef() const. Moves: 00662170, 00664D40 split_fixable -> agree_pdb.`
