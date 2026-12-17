# P5C_TCB_1: six CThingCreatureBase accessors take their PDB selves on engine/CThingCreatureBase.h, 7 rows, 6 tracker moves

First CThingCreatureBase unit kit (agent C, PLAN5 round 10, brief item 1: class units by size).

**Self rows (6).** Each row was a misattributed free stand-in over a row-local model, with a self of `CPixelShader_CountReferences`,
`CTCWeapon_GetAnimationSpeedValue`, `_unattributed::GetFloatThrough_...` or `CTCPhysicsStandard_CanCollideWithLandscape`. It now defines
the PDB member on the shared header's retail branch, following the 0x00662010 GetProperty / 0x00661EA0 SetUpdateMovementVectorThisFrame
precedents. Every leaf is byte-identical to retail (checked against the oracle bytes before the build); proof is leafeq.
- 0x00662030 `?GetStunnedHealthThreshold@CThingCreatureBase@@QBEMXZ`: `PDef->StunHealthThreshold` (def +0x78).
- 0x00662170 `?GetCombatType@CThingCreatureBase@@QBEJXZ`: `PDef->CombatTypeDef` (def +0x124), through the COMBATTYPE opt-in.
- 0x006625C0 / 0x006625E0 / 0x00662600 `?GetNominalMeshRadius` / `?GetNominalMeshHeight` / `?GetApproxMaxMeshHeight@CThingCreatureBase@@QBEMXZ`:
  `GetPBaseDef()->MeshRadius / MeshHeight / ApproxMaxMeshHeight`. The CDefPointer copy of CThing::PBaseDef (+0x70) is the retail
  AddRef / release pair around the +0x60 / +0x5C / +0x64 read, through the MESHSIZE opt-in.
- 0x00661E70 `?IsAbortingCurrentAction@CThingCreatureBase@@QBE_NXZ`: the AbortingCurrentAction bitfield (bit 2 of +0x15D).
Each self's landed binders already bound the PDB spelling, except 0x00661E70's binder 0x00843C10, below. The tests are rewritten as
self-contained behaviour tests with their catalog pass patterns unchanged.

**Binder row (1).** 0x00843C10 CCreatureAction_PlayIntoLoopOutOfAnimation::FinishAction: in its local CThingCreatureBase model, the stand-in
`IsBusy` becomes `IsAbortingCurrentAction` (the same warning class as HEAD; the object is equal under the rename). TABLE_CHANGES deletes the
`?IsBusy@CThingCreatureBase@@QBE_NXZ` pair.

**Header.** engine/CThingCreatureBase.h gains three add-only opt-ins, declarations only: _ISABORTINGCURRENTACTION, _GETSTUNNEDHEALTHTHRESHOLD,
and _APPROXMAXMESHHEIGHT (for a TU without PASS26). No includer preprocesses differently except the kit's rows.

**Catalog names (ORACLE_EDITS.tsv).** The five wrong auto-re names (CTCPhysicsStandard::CanCollideWithLandscape, three
CTCWeapon::GetAnimationSpeedValue, and `_global::GetMember_dword0xe0_deref0x124_00662170`) become the CThingCreatureBase member names.
Without that edit 0x00662170 would land as catalog_standin (FINDINGS.tsv line).

**Moves (6).** 00661E70, 00662030, 00662170, 006625C0, 006625E0, 00662600: split_fixable -> agree_pdb.

**LEFT (CThingCreatureBase unit).**
- Need a binder port each: 00661ec0 GetCombatManager const (binders 008e7040 / 006eba60), 00661ff0 GetSex (five stand-in binders),
  00662620 IsPerformingASneakingIncompatibleAction (self, a virtual call on the current action).
- Not built: 00661a60 / 00661cc0 (thunk / static stand-ins); the B2 / B3 / B4 / B5 binder records; C10 00662020 / 006a98d0 (no PDB name).

- Queue subject: `land: P5C_TCB_1, six CThingCreatureBase accessors take their PDB selves on engine/CThingCreatureBase.h (GetStunnedHealthThreshold, GetCombatType, GetNominalMeshRadius / Height, GetApproxMaxMeshHeight, IsAbortingCurrentAction), 7 rows, 6 tracker moves`
- Body: `PLAN5 lane C round 10, unit class:CThingCreatureBase. Self rows 0x00662030 / 0x00662170 / 0x006625C0 / 0x006625E0 / 0x00662600 / 0x00661E70 move off misattributed free stand-ins onto engine/CThingCreatureBase.h's retail branch (three add-only declaration opt-ins), byte-identical leaves (leafeq); binder 0x00843C10 respells its IsBusy stand-in to IsAbortingCurrentAction; ORACLE_EDITS fixes the five catalog names. Moves: 6 split_fixable -> agree_pdb.`
