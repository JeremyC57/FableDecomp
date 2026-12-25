# C_DEFTAB_4F: definition classes: constructors with whole class tables, and the functions of those tables under their PDB names, 95 landed rows

Account C kit (builder CB4), built from the edits of orders 2 and 3 of the list of faulty class tables, group DEF. Built at 495442bc3d. Gated at 6f07d5e0af. engine/CDrunkennessDef.h, engine/CBalverineBattleDef.h and engine/CAreaOfEffectAttackDef.h get one opt-in switch each, `FABLE_RETAIL_<CLASS>_DEF_OVERRIDES`, off by default. No compiler flag changes. 90 of the 95 rows are edited. The other five, 0x0044F8C9, 0x0044FF77, 0x004D8CB5, 0x004D9176 and 0x004DA84F, have no text of their own: they include the file of an edited `Alloc` row, and they come along because their objects change. Five headers are new: engine/CAbilityDef.h, engine/CSmokeGeneratorDef.h, engine/CSpecialAbilitiesForcePushDataDef.h, engine/CSummonableCreatureDef.h and engine/CTeleporterDef.h.

**Problem.** The constructors of these definition classes were landed with small local classes and wrote a class table with one slot in place of 25. In each of the tables a function of the class itself (`Transfer`, `Copy` or `GetSizeofClass`) also had a made-up name, for example `CGiftDef_Copy` as a free function.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01231D54 `CSubDefClassBase` | 25 | not written | right | 0x004D7A60 (the table of the base class: the row emits it as an unused copy now) |
| 0x012320DC `CSpecialAbilitiesDrainLifeDataDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C301 |
| 0x01232144 `CSpecialAbilitiesForcePushDataDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C317 0x0044F8A5 |
| 0x0123241C `CHairCardDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C3D8 |
| 0x012328E4 `CAbilityDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C615 0x0044FF53 |
| 0x01232A84 `CGuildMasterDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C66D |
| 0x01232B54 `CExplosiveTrailDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C699 |
| 0x01233B7C `CCameraModeDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x0045654C 0x00456779 |
| 0x012350C4 `CSimBuildingDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004596EE 0x00459732 |
| 0x0123A814 `CLightDef` | 25 | 1 slot, 1 unnamed | right | 0x004D33C6 |
| 0x0123A904 `CHeroDef` | 25 | 1 slot, 1 unnamed | right | 0x004D3452 |
| 0x0123B3F4 `CEnemyDef` | 25 | 1 slot, 1 unnamed | right | 0x004D3DC9 |
| 0x0123B7CC `CTimeAppearanceFadeDef` | 25 | 1 slot, 1 unnamed | right | 0x004D4144 |
| 0x0123B8B4 `CGiftDef` | 25 | 1 slot, 1 unnamed | right | 0x004D4199 |
| 0x0123BF0C `CBoastingPodiumDef` | 25 | 1 slot, 1 unnamed | right | 0x004D46E3 |
| 0x0123C2E4 `CExpressionSubDef` | 25 | 1 slot, 1 unnamed | right | 0x004D4B85 |
| 0x0123C3A4 `CSummonableCreatureDef` | 25 | 1 slot, 1 unnamed | right | 0x004D4C3E 0x004D885E 0x004D8874 |
| 0x0123C964 `CTavernTableDef` | 25 | 1 slot, 1 unnamed | right | 0x004D512C |
| 0x0123CA8C `CTavernDef` | 25 | 1 slot, 1 unnamed | right | 0x004D51FF |
| 0x0123CB3C `CDrunkennessDef` | 25 | 1 slot, 1 unnamed | right | 0x004D52E8 0x004D8C91 |
| 0x0123CC3C `CFireballSpellLevelDef` | 25 | 1 slot, 1 unnamed | right | 0x004D537C |
| 0x0123D2EC `CGoldDef` | 25 | 1 slot, 1 unnamed | right | 0x004D583D |
| 0x0123D3E4 `CCoinGameObstacleDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5969 |
| 0x0123D44C `CTavernGameCoinBaseDef` | 25 | 1 slot, 1 unnamed | right | 0x004D597F |
| 0x0123D834 `CTeleporterDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5CBD 0x004D9152 |
| 0x0123D92C `CHeroSpecialMovementDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5D83 |
| 0x0123D9AC `CResurrectionItemDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5DAC |
| 0x0123DE3C `CNymphDef` | 25 | 1 slot, 1 unnamed | right | 0x004D6165 |
| 0x0123E924 `CSmokeGeneratorDef` | 25 | 1 slot, 1 unnamed | right | 0x004D7A4A 0x004DA82B |
| 0x0123E98C `CCreatureNavigationDef` | 25 | 1 slot, 1 unnamed | right | 0x004D7A60 |
| 0x0123E9F4 `CReadableDef` | 25 | 1 slot, 1 unnamed | right | 0x004D7AD3 |
| 0x01242D04 `CThunderBattleDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004E38CE 0x004E391D |
| 0x01242D6C `CWhisperBattleDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004E3939 0x004E3970 |
| 0x01242F74 `CBalverineBattleDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004E3C0E 0x004E3C52 |
| 0x0124318C `CAreaOfEffectAttackDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004E3F65 0x004E3FB4 |

One more table has every slot right, as at HEAD.

**Rows outside the kit that hold one of these tables.** The `Alloc` rows, the units of the thin rows above, have them right. Only 0x01231D54 `CSubDefClassBase`, the base, was still short in two rows, 0x004E2DE7 and 0x004E32C2; C_DEFTAB_6 has landed with both.

2. **Each constructor row is a thin row on the unit of its `Alloc`** (Option S, owner ruling of 2026-11-24): it has no code of its own. Both PDBs mark the default constructor of each class as compiler-generated in the type records (rule R1, owner, 2026-12-06). `Alloc` is `return new CLASS;`, so VC7.1 writes the constructor, the deleting destructor and the class table there. The bytes of the constructor in that object are equal to Fable.exe, with every call.

3. **The homes of the slots 18, 19 and 20 are members of their class now.** They were free functions with an unused second parameter, or members of helper classes. `Transfer` hands each member to `CPersistContext::Transfer<T>` in the order of the class; `Copy` calls `CDefClassBase::operator=` 0x00431F10 and then copies each member, which is the member-wise assignment expanded as in Fable.exe; `GetSizeofClass` returns `sizeof` of the class. Members have their names from Ego_r.pdb.

4. **SLOT0 deleting destructors take their PDB names** (`??_G` with the class of the table) and are thin rows on the same units.

5. **0x004D7A60 (the constructor of CCreatureNavigationDef) writes its function itself and is no thin row.** The unit of its `Alloc` is compiled for small size, which aligns a function to one byte; the landed object has the alignment 16, and 0x004D7A60 is a multiple of 16 in Fable.exe, so the build refuses the step down. The row therefore builds the compiler's own constructor from the same shared header under /O2; its 18 bytes are equal to Fable.exe.

6. **The Alloc rows 0x0044F8A5, 0x0044FF53, 0x004D885E, 0x004D8C91, 0x004D9152 and 0x004DA82B** use the shared header in place of a class of their own. The bytes and the calls do not change. 0x004D885E had a model with an opaque body; its constructor 0x004D4C3E is not expanded there but called, in Fable.exe and in the object.

7. **Selection change (step 7d).** 2 homes, 0x004D4C3E, 0x004D537C, go from strong to pick-any. They are the default constructors of `CSummonableCreatureDef` and `CFireballSpellLevelDef`; both PDBs mark them as compiler-generated in the class records, and VC7.1 writes such a constructor as a pick-any copy in the unit that uses it (`Alloc`). They stand on the MAY list and in HOME_CHANGE.tsv. Seven more homes, 0x00456779, 0x00459732, 0x004D8874, 0x004E391D, 0x004E3970, 0x004E3C52, 0x004E3FB4 (all of them deleting destructors), go from strong to pick-any.

8. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x0044C301 | 0x0044F85F |
| 0x0044C317 | 0x0044F8A5 |
| 0x0044C3D8 | 0x0044FA96 |
| 0x0044C615 | 0x0044FF53 |
| 0x0044C66D | 0x0045006B |
| 0x0044C699 | 0x004500F7 |
| 0x0045654C | 0x0045D4D9 |
| 0x00456779 | 0x0045D4D9 |
| 0x004596EE | 0x00462995 |
| 0x00459732 | 0x00462995 |
| 0x004D33C6 | 0x004D7C73 |
| 0x004D3452 | 0x004D7CFF |
| 0x004D3DC9 | 0x004D835A |
| 0x004D4144 | 0x004D84C8 |
| 0x004D4199 | 0x004D8547 |
| 0x004D46E3 | 0x004D8736 |
| 0x004D4B85 | 0x004D8818 |
| 0x004D4C3E | 0x004D885E |
| 0x004D512C | 0x004D8AF6 |
| 0x004D51FF | 0x004D8BE1 |
| 0x004D52E8 | 0x004D8C91 |
| 0x004D537C | 0x004D8D10 |
| 0x004D583D | 0x004D8EC5 |
| 0x004D5969 | 0x004D8F0B |
| 0x004D597F | 0x004D8F51 |
| 0x004D5CBD | 0x004D9152 |
| 0x004D5D83 | 0x004D9198 |
| 0x004D5DAC | 0x004D91DE |
| 0x004D6165 | 0x004D93A0 |
| 0x004D7A4A | 0x004DA82B |
| 0x004D7AD3 | 0x004DAA0E |
| 0x004D8874 | 0x004D885E |
| 0x004E38CE | 0x004E4624 |
| 0x004E391D | 0x004E4624 |
| 0x004E3939 | 0x004E4667 |
| 0x004E3970 | 0x004E4667 |
| 0x004E3C0E | 0x004E4883 |
| 0x004E3C52 | 0x004E4883 |
| 0x004E3F65 | 0x004E6CF3 |
| 0x004E3FB4 | 0x004E6CF3 |

9. **50 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| fable_string.h | 8: 0x0044C6AB 0x00452B04 0x00453178 0x00453DC7 0x004DE9F3 0x004E0F02 0x004E1394 0x007E81B0 |
| engine/CSummonableCreatureDef.h | 4: 0x004D4C54 0x004D885E 0x004DE891 0x004E0CC0 |
| engine/CSpecialAbilitiesForcePushDataDef.h | 2: 0x0044F8A5 0x00453AC7 |
| engine/CAbilityDef.h | 2: 0x0044FF53 0x004540D3 |
| engine/CCreatureNavigationDef.h, fable_string.h | 2: 0x004D7A60 0x004DD9FE |
| engine/CReadableDef.h, fable_string.h | 2: 0x004D7AE5 0x004E00A3 |
| engine/CTeleporterDef.h | 2: 0x004D9152 0x004DEF0F |
| engine/CSmokeGeneratorDef.h | 2: 0x004DA82B 0x004DD9DD |
| engine/CHeroDef.h, fable_string.h | 2: 0x004DDEAA 0x004E0331 |
| engine/CGiftDef.h, fable_string.h | 2: 0x004DE545 0x004E077D |
| engine/CSpecialAbilitiesDrainLifeDataDef.h, fable_string.h | 1: 0x00453AAE |
| engine/CCameraModeDef.h, fable_string.h | 1: 0x0045655E |
| engine/CSimBuildingDef.h, fable_string.h | 1: 0x00459704 |
| engine/CLightDef.h, fable_string.h | 1: 0x004D33D8 |
| engine/CEnemyDef.h, fable_string.h | 1: 0x004D3DDB |
| engine/CExpressionSubDef.h, fable_string.h | 1: 0x004D4B97 |
| engine/CTavernDef.h, fable_string.h | 1: 0x004D5211 |
| engine/CFireballSpellLevelDef.h, fable_string.h | 1: 0x004D538E |
| engine/CGoldDef.h, fable_string.h | 1: 0x004D584F |
| engine/CCoinGameObstacleDef.h, fable_string.h | 1: 0x004D597B |
| engine/CTavernGameCoinBaseDef.h, fable_string.h | 1: 0x004D5991 |
| engine/CNymphDef.h, fable_string.h | 1: 0x004D6177 |
| engine/CDrunkennessDef.h | 1: 0x004D8C91 |
| engine/CTimeAppearanceFadeDef.h, fable_string.h | 1: 0x004DE50C |
| engine/CHeroSpecialMovementDef.h, fable_string.h | 1: 0x004DEF3D |
| engine/CBoastingPodiumDef.h, fable_string.h | 1: 0x004E0A4E |
| engine/CTavernTableDef.h, fable_string.h | 1: 0x004E0EE3 |
| engine/CDrunkennessDef.h, fable_string.h | 1: 0x004E0F1B |
| engine/CThunderBattleDef.h, fable_string.h | 1: 0x004E38E4 |
| engine/CBalverineBattleDef.h, fable_string.h | 1: 0x004E3C24 |
| engine/CAreaOfEffectAttackDef.h, fable_string.h | 1: 0x004E3F7B |
| engine/CWhisperBattleDef.h, fable_string.h | 1: 0x004E4648 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB. All new names are.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. None.

**Rows (90 edited)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x0044C301 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C317 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C3D8 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C615 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C66D | (caller) | own name unchanged; new callee names: none | |
| 0x0044C699 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C6AB | `CExplosiveTrailDef_GetSizeofClass(CExplosiveTrailDef const *)` | `CExplosiveTrailDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x0044F8A5 | (caller) | own name unchanged; new callee names: none | |
| 0x0044FF53 | (caller) | own name unchanged; new callee names: none | |
| 0x00452B04 | `CHairCardDef_Transfer(CHairCardDef *, int, CPersistContext &)` | `CHairCardDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x00453178 | `CExplosiveTrailDefPersist::Transfer(CPersistContext &)` | `CExplosiveTrailDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x00453AAE | `CSpecialAbilitiesDrainLifeDataDef_Copy(CSpecialAbilitiesDrainLifeDataDef *, int, CSpecialAbilitiesDrainLifeDat` | `CSpecialAbilitiesDrainLifeDataDef::Copy(CDefClassBase const *)` | Ego_r.pdb and FableWin.pdb |
| 0x00453AC7 | `CSpecialAbilitiesForcePushDataDef_Copy(CSpecialAbilitiesDrainLifeDataDef *, int, CSpecialAbilitiesDrainLifeDat` | `CSpecialAbilitiesForcePushDataDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x00453DC7 | `CHairCardDef_Copy(CHairCardDef *, int, CHairCardDef *)` | `CHairCardDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x004540D3 | `CAbilityDef_Copy(CAbilityDef *, void *, CAbilityDef const *)` | `CAbilityDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x0045654C | (caller) | own name unchanged; new callee names: none | |
| 0x0045655E | `CCameraModeDef_GetSizeofClass(CCameraModeDef *)` | `CCameraModeDef::GetSizeofClass(void)` | Ego_r.pdb and FableWin.pdb |
| 0x00456779 | `CCameraModeDef_scalar_deleting_destructor(CCameraModeDef *, int, unsigned int)` | `CCameraModeDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004596EE | (caller) | own name unchanged; new callee names: none | |
| 0x00459704 | `CSimBuildingDef_Transfer(CVillagerInteractionsDef *, void *, CPersistContext *)` | `CSimBuildingDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x00459732 | `CSimBuildingDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CSimBuildingDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004D33C6 | (caller) | own name unchanged; new callee names: none | |
| 0x004D33D8 | `CLightDef_GetSizeofClass(void)` | `CLightDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D3452 | (caller) | own name unchanged; new callee names: none | |
| 0x004D3DC9 | (caller) | own name unchanged; new callee names: none | |
| 0x004D3DDB | `CEnemyDef_GetSizeofClass(void)` | `CEnemyDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D4144 | (caller) | own name unchanged; new callee names: none | |
| 0x004D4199 | (caller) | own name unchanged; new callee names: none | |
| 0x004D46E3 | (caller) | own name unchanged; new callee names: none | |
| 0x004D4B85 | (caller) | own name unchanged; new callee names: none | |
| 0x004D4B97 | `CExpressionSubDef_GetSizeofClass(void)` | `CExpressionSubDef::GetSizeofClass(void)` | Ego_r.pdb and FableWin.pdb |
| 0x004D4C3E | (caller) | own name unchanged; new callee names: none | |
| 0x004D4C54 | (caller) | own name unchanged; new callee names: none | |
| 0x004D512C | (caller) | own name unchanged; new callee names: none | |
| 0x004D51FF | (caller) | own name unchanged; new callee names: none | |
| 0x004D5211 | `CTavernDef_GetSizeofClass(void)` | `CTavernDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D52E8 | (caller) | own name unchanged; new callee names: none | |
| 0x004D537C | (caller) | own name unchanged; new callee names: none | |
| 0x004D538E | `CFireballSpellLevelDef_GetSizeofClass(void)` | `CFireballSpellLevelDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D583D | (caller) | own name unchanged; new callee names: none | |
| 0x004D584F | `CGoldDef_GetSizeofClass(void)` | `CGoldDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D5969 | (caller) | own name unchanged; new callee names: none | |
| 0x004D597B | `CCoinGameObstacleDef_GetSizeofClass(void)` | `CCoinGameObstacleDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D597F | (caller) | own name unchanged; new callee names: none | |
| 0x004D5991 | `CTavernGameCoinBaseDef_GetSizeofClass(void)` | `CTavernGameCoinBaseDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D5CBD | (caller) | own name unchanged; new callee names: none | |
| 0x004D5D83 | (caller) | own name unchanged; new callee names: none | |
| 0x004D5DAC | (caller) | own name unchanged; new callee names: none | |
| 0x004D6165 | (caller) | own name unchanged; new callee names: none | |
| 0x004D6177 | `CNymphDef_GetSizeofClass(void)` | `CNymphDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D7A4A | (caller) | own name unchanged; new callee names: none | |
| 0x004D7A60 | (caller) | own name unchanged; new callee names: none | |
| 0x004D7AD3 | (caller) | own name unchanged; new callee names: none | |
| 0x004D7AE5 | `CReadableDef_GetSizeofClass(void)` | `CReadableDef::GetSizeofClass(void)` | FableWin.pdb |
| 0x004D885E | (caller) | own name unchanged; new callee names: none | |
| 0x004D8874 | `CSummonableCreatureDef_scalar_deleting_destructor(CSummonableCreatureDef *, int, unsigned int)` | `CSummonableCreatureDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004D8C91 | (caller) | own name unchanged; new callee names: none | |
| 0x004D9152 | (caller) | own name unchanged; new callee names: none | |
| 0x004DA82B | (caller) | own name unchanged; new callee names: none | |
| 0x004DD9DD | `CSmokeGeneratorDef_Transfer(CGuildMasterDef *, void *, CPersistContext *)` | `CSmokeGeneratorDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004DD9FE | `CCreatureNavigationDef_Transfer(CCarrySlotDef *, void *, CPersistContext *)` | `CCreatureNavigationDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004DDEAA | `CHeroDef_Transfer(CGuildMasterDef *, void *, CPersistContext *)` | `CHeroDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004DE50C | `CTimeAppearanceFadeDef_Transfer(CCarrySlotDef *, void *, CPersistContext *)` | `CTimeAppearanceFadeDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004DE545 | `CGiftDef_Transfer(CGuildMasterDef *, void *, CPersistContext *)` | `CGiftDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004DE891 | `CSummonableCreatureDef_Transfer(CGuildMasterDef *, void *, CPersistContext *)` | `CSummonableCreatureDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004DE9F3 | `CTavernDef_Methods::Transfer(CPersistContext *)` | `CTavernDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004DEF0F | `CTeleporterDef_Transfer(CTCNoiseDef *, void *, CPersistContext *)` | `CTeleporterDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004DEF3D | `CHeroSpecialMovementDef_Transfer(CCarrySlotDef *, void *, CPersistContext *)` | `CHeroSpecialMovementDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004E00A3 | `CReadableDef_Copy(CReadableDef *, int, CDefClassBase const *)` | `CReadableDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x004E0331 | `CHeroDef_Copy(CHeroDef *, int, CDefClassBase const *)` | `CHeroDef::Copy(CDefClassBase const *)` | Ego_r.pdb and FableWin.pdb |
| 0x004E077D | `CGiftDef::Copy(CDefClassBase const *)` | `CGiftDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x004E0A4E | `CBoastingPodiumDef::Copy(CDefClassBase const *)` | `CBoastingPodiumDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x004E0CC0 | `CSummonableCreatureDef_Copy(CSummonableCreatureDef *, void *, CDefClassBase const *)` | `CSummonableCreatureDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x004E0EE3 | `CTavernTableDef_Copy(CTavernTableDef *, void *, CDefClassBase const *)` | `CTavernTableDef::Copy(CDefClassBase const *)` | Ego_r.pdb and FableWin.pdb |
| 0x004E0F02 | `CTavernDef_Copy(CTavernDef *, int, CDefClassBase const *)` | `CTavernDef::Copy(CDefClassBase const *)` | Ego_r.pdb and FableWin.pdb |
| 0x004E0F1B | `CDrunkennessDef_Copy(CDrunkennessDef *, int, CDefClassBase const *)` | `CDrunkennessDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x004E1394 | `CResurrectionItemDef_Copy(CResurrectionItemDef *, int, CResurrectionItemDef const *)` | `CResurrectionItemDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x004E38CE | (caller) | own name unchanged; new callee names: none | |
| 0x004E38E4 | `CThunderBattleDef_Transfer(CCameraManagerSetDef *, void *, CPersistContext *)` | `CThunderBattleDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004E391D | `CThunderBattleDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CThunderBattleDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004E3939 | (caller) | own name unchanged; new callee names: none | |
| 0x004E3970 | `CWhisperBattleDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CWhisperBattleDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004E3C0E | (caller) | own name unchanged; new callee names: none | |
| 0x004E3C24 | `CBalverineBattleDef_Transfer(CVillagerInteractionsDef *, void *, CPersistContext *)` | `CBalverineBattleDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004E3C52 | `CBalverineBattleDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CBalverineBattleDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004E3F65 | (caller) | own name unchanged; new callee names: none | |
| 0x004E3F7B | `CAreaOfEffectAttackDef_Transfer(CCameraManagerSetDef *, void *, CPersistContext *)` | `CAreaOfEffectAttackDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004E3FB4 | `CAreaOfEffectAttackDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CAreaOfEffectAttackDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004E4648 | `CWhisperBattleDef_Copy(CCardDef *, int, CDefClassBase const *)` | `CWhisperBattleDef::Copy(CDefClassBase const *)` | FableWin.pdb |
| 0x007E81B0 | `CReadableDef_Transfer::Transfer(CPersistContext &)` | `CReadableDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |

**Own functions.** All 95 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at ebde88e0d3: pre-check PASS; step 4: 100 of 100 rows; step 4c: 183 references, 0 BAD; step 4d: 95 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 95 OK. Header check (step 4b on the kit): three shared headers change and five are new; 3 rows of HEAD reach the changed ones, and the text after the preprocessor is the same for all of them. Behaviour tests, `logs/kit_tests.log`: 95 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

No line had to be corrected.

**Open, as at HEAD.** The definition classes whose constructor needs a member type that the shared header does not have yet follow in the next kits of this group. Rows outside the kit that have a local class `CTeleporterDef`, `CSmokeGeneratorDef`, `CSummonableCreatureDef`, `CSpecialAbilitiesForcePushDataDef` or `CAbilityDef` can take the new headers later.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

The kit does not change this one copy. It comes from a class in the row that this kit does not touch; what it does differently was not run. It is not used: no class table and no function of the same object refers to it.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??$Transfer@_N@CPersistContext@@QAEXPBDAA_N@Z` | 0x004107C0 | 1: 0x007E81B0 | none |

## Landing

- Queue subject: `land: definition constructors write whole class tables whose Transfer, Copy and GetSizeofClass have their PDB names, 95 rows (C_DEFTAB_4F)`
- Body: `The constructors of these definition classes are the compiler's own and stand on the unit of Alloc now, on the shared headers. The functions in their class tables that had landed as free functions with made-up names are members of the class again, under the names of the PDBs.`
