# C_DEFTAB_3F: definition classes and the combat ability data: constructors with whole class tables, and the functions of those tables under their PDB names, 84 landed rows

Account C kit (builder CB4), built from the edits of orders 2 and 3 of the list of faulty class tables, groups DEF and OTHER. Built at b9fa29f066. Gated at 08aa9a712a. Seven shared headers get opt-in switches, off by default: engine/CCarrySlotDef.h, engine/CTattooDef.h, engine/CCombatAbilityAttackBase.h, engine/CCombatAbilityMeleeAttackData.h, engine/CCombatAbilityProjectileAttackData.h, engine/CCombatAbilityStrafingData.h and engine/CSpecialAbilitiesThunderLightningStormDef.h. No compiler flag changes. Gate step 4b on the kit: 2,491 rows can reach the headers, no row outside the kit reads a different text.

**Problem.** The constructors of these classes were landed with small local classes and wrote a class table with one or two slots in place of 25 (4 for the combat ability data). In many of the tables a function of the class itself also had a made-up name.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01230BA0 `CDefPointeeBase` | 10 | 2 slots, 1 wrong, 1 unnamed | right | 0x0044C108 0x0044C1DC 0x0044C29C 0x0044C3AA 0x0044C503 0x0044C535 0x0044C54D 0x0044C565 0x0044C57D 0x0044C59D 0x0044F753 0x0044F7FE 0x0044F81A 0x0044FA51 0x0044FA6D 0x0044FCD7 0x0044FD16 0x0044FD55 0x0044FD94 0x0044FDD3 0x0044FE12 0x00453867 0x004D36FE 0x004D3F83 0x004D5056 0x004D7A25 0x004D7F91 0x004D7FAD 0x004D83EF 0x004D8A48 0x004DA809 0x004DDB2C 0x004DED22 0x004DFF04 0x004E015E 0x004E017A 0x004E11DC 0x004E11F8 0x004E2154 0x004E247A 0x004E3C97 0x004E3CB3 0x00F29C10 0x00F29C50 |
| 0x01230BCC `CDefClassBase` | 25 | 1 slot | right | 0x0044FCD7 0x0044FD16 0x0044FD55 0x0044FD94 0x0044FDD3 0x0044FE12 0x00F29C10 0x00F29C50 |
| 0x01230CBC `CParentDefClassBase` | 25 | 1 slot | right | 0x00F29C10 0x00F29C50 |
| 0x01231DBC `CInventoryItemDef` | 25 | 1 slot | right | 0x0044C108 |
| 0x01231F04 `CCarrySlotDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C1DC 0x0044F753 |
| 0x01232074 `CHeroMarriageDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C29C 0x0044F7FE 0x0044F81A |
| 0x012323B4 `CTattooDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C3AA 0x0044FA51 0x0044FA6D |
| 0x01232484 `CCombatAbilityData` | 4 | 1 slot | right | 0x0044C47B 0x0044C4AB 0x0044C4D5 0x0044C503 0x0044C535 0x0044C54D 0x0044C565 0x0044C57D 0x0044C59D 0x0044FCD7 0x0044FD16 0x0044FD55 0x0044FD94 0x0044FDD3 0x0044FE12 0x00452B4D |
| 0x01232498 `CCombatAbilityMeleeAttackData` | 4 | 1 slot, 1 unnamed | right | 0x0044C47B 0x0044FCD7 0x0044FD16 0x0044FD55 0x0044FD94 |
| 0x012324AC `CCombatAbilityStrafingData` | 4 | 1 slot | right | 0x0044C4AB 0x0044FDD3 |
| 0x012324C0 `CCombatAbilityProjectileAttackData` | 4 | 1 slot | right | 0x0044C4D5 0x0044FE12 |
| 0x012324D4 `CCombatAbilityAttackBase` | 25 | 1 slot, 1 unnamed | right | 0x0044C503 0x0044FCD7 0x0044FD16 0x0044FD55 0x0044FD94 |
| 0x0123253C `CCombatAbilityBlockCounterAttackDef` | 25 | 1 slot | right | 0x0044C535 0x0044FD16 |
| 0x012325A4 `CCombatAbilityFlourishCounterAttackDef` | 25 | 1 slot | right | 0x0044C54D 0x0044FD55 |
| 0x0123260C `CCombatAbilityGetHitCounterAttackDef` | 25 | 1 slot | right | 0x0044C565 0x0044FD94 |
| 0x01232674 `CCombatAbilityStrafeDef` (at HEAD under the name `CCombatAbilityStrafeDef_Retail`) | 25 | 1 slot, 1 unnamed | right | 0x0044C57D |
| 0x012326DC `CCombatAbilityUseProjectileWeaponDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C59D 0x0044FE12 |
| 0x01232D1C `CDegradableDef` | 25 | 1 slot, 1 unnamed | right | 0x00453867 |
| 0x01233974 `CHeroAbilityDef` | 25 | 25 slots, 3 wrong | right | 0x0045604D |
| 0x0123405C `CSpecialAbilitiesAssassinRushDef` | 25 | 25 slots, 3 wrong | right | 0x00457073 |
| 0x012341FC `CSpecialAbilitiesBerserkDef` | 25 | 1 slot, 1 unnamed | right | 0x004572CE 0x004573E1 0x004573FD |
| 0x01234264 `CSpecialAbilitiesBulletTimeDef` | 25 | 1 slot, 1 unnamed | right | 0x00457537 0x004575E0 0x004575FC |
| 0x01234334 `CSpecialAbilitiesEnflameDef` | 25 | 25 slots, 3 wrong | right | 0x00457716 |
| 0x0123460C `CSpecialAbilitiesLightningSpellDef` | 25 | 1 slot, 1 unnamed | right | 0x00457B8B 0x00457C84 0x00457CA0 |
| 0x01234814 `CSpecialAbilitiesThunderLightningStormDef` | 25 | 25 slots, 3 wrong | right | 0x00457F73 0x00458017 |
| 0x012354A4 `CResource` | 10 | 1 slot | not written | 0x0044FCD7 0x0044FD16 0x0044FD55 0x0044FD94 0x0044FDD3 0x0044FE12 |
| 0x012360A4 `CQuickAccessItemButtonGuiDef` | 25 | 26 slots, 4 wrong | right | 0x0046EE2D |
| 0x01236174 `CLensFlareElementDef` | 25 | 25 slots, 3 wrong | right | 0x0046F6DC 0x00476D9D |
| 0x01236504 `CAbilityTrackLevelDef` | 25 | 26 slots, 4 wrong | right | 0x004787F6 |
| 0x0123AC1C `CTrophyDef` | 25 | 1 slot, 1 unnamed | right | 0x004D36FE 0x004D7F91 0x004D7FAD |
| 0x0123B59C `COpinionOfHeroDef` | 25 | 1 slot, 1 unnamed | right | 0x004D3F83 0x004D83EF |
| 0x0123C7F4 `CActivateQuestDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5056 0x004D8A48 |
| 0x0123E8BC `CBedDef` | 25 | 1 slot, 1 unnamed | right | 0x004D7A25 0x004DA809 |
| 0x0124131C `CBuyableHouseDef` | 25 | 1 slot, 1 unnamed | right | 0x004DDB2C 0x004E015E 0x004E017A |
| 0x01241A4C `CTavernGameSpotTheAdditionDef` | 25 | 1 slot, 1 unnamed | right | 0x004DED22 0x004E11DC 0x004E11F8 |
| 0x01241DDC `CVillageDef` | 25 | 1 slot, 1 unnamed | right | 0x004DFF04 0x004E2154 |
| 0x012428B4 `CContainerRewardHeroDef` | 25 | 1 slot, 1 unnamed | right | 0x004E247A 0x004E3C97 0x004E3CB3 |
| 0x012FB2F0 `CArenaWaveDef` | 25 | 2 slots, 1 wrong, 1 unnamed | not written | 0x00F25F50 |
| 0x012FB630 `CRegionScriptDef` | 25 | 2 slots, 1 wrong | right | 0x00F29C10 0x00F29C50 |

2. **The combat ability data.** 0x0044C47B, 0x0044C4AB and 0x0044C4D5 were landed on models with a made-up slot 0; the three rows, the base 0x0044C503 and the five definitions that hold the data now use the shared headers with one switch, `FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS`. 0x0044C57D had a made-up class name (`CCombatAbilityStrafeDef_Retail`). 0x00452B14, 0x00452B93 and 0x00452BB4 hand the base part to `CPersistContext::Transfer<CCombatAbilityData>` 0x00452B4D.

3. **Members with their own type.** Where a constructor of Fable.exe sets a member through the constructor of the member's class, the store stands behind the store of the class table; with a plain `long` and an initialiser VC7.1 puts it before. The header switches named above give such members their type of Ego_r.pdb.

4. **Three functions that the rows call take their real names too**, so that one address has one name. 0x00452B4D was landed as `CScrollingComponent_ChangeState`; its bytes are the check `CheckCRC("")`, a default value `CCombatAbilityData(COMBAT_ABILITY_INTERFACE_NULL)` and, for the modes 2 and 3, the value's own virtual `TransferBinaryIn` and `TransferBinaryOut`. 0x00453EF1 and 0x00453F18 are the assignments of `CCombatAbilityMeleeAttackData` and `CCombatAbilityData` (Ego_r.pdb, Ego_d.pdb, FableWin.pdb). The class records of Ego_r.pdb and FableWin.pdb flag both as compiler-generated; they are thin rows on 0x00453ED2, whose unit has VC7.1 write them, and change from a strong function to a pick-any copy (HOME_CHANGE.tsv). The callers 0x00452B93 `CCombatAbilityStrafeDef::Transfer` and 0x00453F3F `CCombatAbilityGetHitCounterAttackDef::Copy` keep their names and now stand on the shared headers; their callees had stand-in names. 0x00461BB7, the assignment of the blocking data, only takes the right class name for its base, so that 0x00453F18 has one name everywhere (its four calls in Fable.exe: 0x00453EFA, 0x00453F7B, 0x00453FAB, 0x00461BC0). Two of these callers, 0x00453F63 and 0x00453F93, are not in the kit: they bind this name at HEAD already. The new test of 0x00452B4D checks what the old one did, and also the order, the arguments and all six modes.

5. **Homes of the slots 0, 18, 19 and 20** take the PDB names of the table's class. The deleting destructors are thin rows on the constructor's unit (Option S, owner ruling of 2026-11-24).

6. **Three compiler-generated destructors change from a strong function to a pick-any copy** (HOME_CHANGE.tsv): 0x0044FA6D `CTattooDef::~CTattooDef` (Ego_r.pdb and FableWin.pdb), 0x004E017A `CBuyableHouseDef::~CBuyableHouseDef` (0x004F824B, 0x01B9D6E1) and 0x004E11F8 `CTavernGameSpotTheAdditionDef::~CTavernGameSpotTheAdditionDef` (0x004F941C, 0x01BB7D55). They had landed as `CDefPointeeBase_Derived_<address>`. The class records of both PDBs flag them as compiler-generated, and none stores a class table of its own (EXTRA_RULES, 2026-12-19). The release and the debug build of the PDBs both have the destructors 0x004E017A and 0x004E11F8 in tc_register.obj; account A put the two on the MAY list of home_change.py (4c60e79468). They are thin rows on the constructor units 0x0044C3AA, 0x004DDB2C and 0x004DED22, which write them beside the class table.

7. **Six more compiler-generated destructors become pick-any** (`HOME_CHANGE.tsv`), because the deleting destructor of each is a row of this kit and its object holds a copy of the destructor: 0x004E3CB3 `~CContainerRewardHeroDef`, 0x0044F81A `~CHeroMarriageDef`, 0x004573FD `~CSpecialAbilitiesBerserkDef`, 0x004575FC `~CSpecialAbilitiesBulletTimeDef`, 0x00457CA0 `~CSpecialAbilitiesLightningSpellDef` and 0x004D7FAD `~CTrophyDef`. Ego_r.pdb and FableWin.pdb flag all six as compiler-generated; the only caller of each is its deleting destructor. They keep their names and are thin rows on the unit of the constructor. No landed object outside the kit holds a copy of one.

8. **The constructor 0x00F29C10 of `CRegionScriptDef` becomes a thin row of 0x00F29FA0**, the landed unit of `CRegionScriptDef::Alloc`, which expands it and writes the whole class table 0x012FB630. Ego_r.pdb and FableWin.pdb flag the constructor as compiler-generated and nothing in Fable.exe calls it; it is on the MAY list of home_change.py. 0x00F29FA0 itself does not change.

9. **Selection change (step 7d).** 12 homes, 0x0044FA6D, 0x004E017A, 0x004E11F8, 0x00453EF1, 0x00453F18, 0x004E3CB3, 0x0044F81A, 0x004573FD, 0x004575FC, 0x00457CA0, 0x004D7FAD, 0x00F29C10, go from strong to pick-any. All are compiler-generated in both PDBs, on the MAY list and in HOME_CHANGE.tsv; the items above give the evidence for each.

10. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x0044F753 | 0x0044C1DC |
| 0x0044F7FE | 0x0044C29C |
| 0x0044F81A | 0x0044C29C |
| 0x0044FA51 | 0x0044C3AA |
| 0x0044FA6D | 0x0044C3AA |
| 0x0044FCD7 | 0x0044C503 |
| 0x0044FD16 | 0x0044C535 |
| 0x0044FD55 | 0x0044C54D |
| 0x0044FD94 | 0x0044C565 |
| 0x0044FDD3 | 0x0044C57D |
| 0x0044FE12 | 0x0044C59D |
| 0x00453EF1 | 0x00453ED2 |
| 0x00453F18 | 0x00453ED2 |
| 0x004573E1 | 0x004572CE |
| 0x004573FD | 0x004572CE |
| 0x004575E0 | 0x00457537 |
| 0x004575FC | 0x00457537 |
| 0x00457C84 | 0x00457B8B |
| 0x00457CA0 | 0x00457B8B |
| 0x00458017 | 0x00457F73 |
| 0x004D7F91 | 0x004D36FE |
| 0x004D7FAD | 0x004D36FE |
| 0x004D83EF | 0x004D3F83 |
| 0x004D8A48 | 0x004D5056 |
| 0x004DA809 | 0x004D7A25 |
| 0x004E015E | 0x004DDB2C |
| 0x004E017A | 0x004DDB2C |
| 0x004E11DC | 0x004DED22 |
| 0x004E11F8 | 0x004DED22 |
| 0x004E2154 | 0x004DFF04 |
| 0x004E3C97 | 0x004E247A |
| 0x004E3CB3 | 0x004E247A |
| 0x00F29C10 | 0x00F29FA0 |

11. **49 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| fable_string.h | 5: 0x0044C549 0x0044C599 0x00452398 0x00453ED2 0x00454AB2 |
| engine/CCombatAbilityStrafeDef.h, engine/CSubDefClassBase.h, fable_string.h | 2: 0x0044C57D 0x00452B93 |
| engine/CCombatAbilityUseProjectileWeaponDef.h, engine/CSubDefClassBase.h, fable_string.h | 2: 0x0044C59D 0x00452BB4 |
| engine/CActivateQuestDef.h, fable_string.h | 2: 0x004D5056 0x004E0E79 |
| engine/CContainerRewardHeroDef.h, fable_string.h | 2: 0x004E247A 0x004E2497 |
| engine/CInventoryItemDef.h | 1: 0x0044C108 |
| engine/CCarrySlotDef.h, fable_string.h | 1: 0x0044C1DC |
| engine/CHeroMarriageDef.h, fable_string.h | 1: 0x0044C29C |
| engine/CTattooDef.h, fable_string.h | 1: 0x0044C3AA |
| engine/CCombatAbilityMeleeAttackData.h, engine/CDefString.h, fable_string.h | 1: 0x0044C47B |
| engine/CCombatAbilityStrafingData.h, engine/CDefString.h, fable_string.h | 1: 0x0044C4AB |
| engine/CCombatAbilityProjectileAttackData.h, engine/CDefString.h, fable_string.h | 1: 0x0044C4D5 |
| engine/CCombatAbilityAttackBase.h, engine/CSubDefClassBase.h, fable_string.h | 1: 0x0044C503 |
| engine/CCombatAbilityBlockCounterAttackDef.h, engine/CSubDefClassBase.h, fable_string.h | 1: 0x0044C535 |
| engine/CCombatAbilityFlourishCounterAttackDef.h, engine/CSubDefClassBase.h, fable_string.h | 1: 0x0044C54D |
| engine/CCombatAbilityFlourishCounterAttackDef.h, fable_string.h | 1: 0x0044C561 |
| engine/CCombatAbilityGetHitCounterAttackDef.h, engine/CSubDefClassBase.h, fable_string.h | 1: 0x0044C565 |
| engine/CSubDefClassBase.h, fable_string.h | 1: 0x00452B14 |
| engine/CCombatAbilityData.h, engine/CDataOutputStream.h, engine/CPersistContext.h, engine/CPersistTraits.h, fable_compiler.h, fable_string.h | 1: 0x00452B4D |
| engine/CDegradableDef.h | 1: 0x00453867 |
| engine/CCombatAbilityGetHitCounterAttackDef.h, fable_string.h | 1: 0x00453F3F |
| engine/CHeroAbilityDef.h, fable_string.h | 1: 0x0045604D |
| engine/CSpecialAbilitiesAssassinRushDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00457073 |
| engine/CSpecialAbilitiesBerserkDef.h, fable_string.h | 1: 0x004572CE |
| engine/CSpecialAbilitiesBulletTimeDef.h, fable_string.h | 1: 0x00457537 |
| engine/CSpecialAbilitiesEnflameDef.h, fable_string.h | 1: 0x00457716 |
| engine/CSpecialAbilitiesLightningSpellDef.h, fable_string.h | 1: 0x00457B8B |
| engine/CSpecialAbilitiesThunderLightningStormDef.h, fable_string.h | 1: 0x00457F73 |
| engine/CCombatAbilityData.h, fable_string.h | 1: 0x00461BB7 |
| engine/CQuickAccessItemButtonGuiDef.h | 1: 0x0046EE2D |
| engine/CLensFlareElementDef.h | 1: 0x0046F6DC |
| engine/CAbilityTrackLevelDef.h | 1: 0x004787F6 |
| engine/CTrophyDef.h, fable_string.h | 1: 0x004D36FE |
| engine/COpinionOfHeroDef.h, fable_string.h | 1: 0x004D3F83 |
| engine/CBedDef.h, fable_string.h | 1: 0x004D7A25 |
| engine/CBuyableHouseDef.h, fable_string.h | 1: 0x004DDB2C |
| engine/CTavernGameSpotTheAdditionDef.h, fable_string.h | 1: 0x004DED22 |
| engine/CVillageDef.h, fable_string.h | 1: 0x004DFF04 |
| engine/CDataOutputStream.h, engine/CDefString.h, engine/CMemoryDataInputStream.h, fable_string.h | 1: 0x007B5740 |
| engine/CArenaWaveDef.h | 1: 0x00F25F50 |
| engine/CRegionScriptDef.h | 1: 0x00F29C50 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB. All new names are, apart from deleting destructors, which the compiler writes, and `??$Transfer@VCCombatAbilityData@@@CPersistContext@@QAEXAAVCCombatAbilityData@@@Z` (0x00452B4D; callers 0x00452B14, 0x00452B93 and 0x00452BB4, and the landed 0x00465C54). Both PDBs know this template only with the member name in front (`QAEXPBDAAV...`, Ego_r.pdb 0x00455AA5, FableWin.pdb 0x0199CD0C). The parameter list is read from Fable.exe: the caller passes one argument and the function ends in `ret 4`; the PDB form has one parameter more. So it is the one-argument form, like ten landed homes of the same template.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. 0x0044C47B (`CCombatAbilityMeleeAttackData`) takes an `ECombatAbilityInterfaceType`, not a `long` (Ego_r.pdb 0x00451E16, FableWin.pdb 0x0194D039); the calls of 0x0044C3EE, 0x0044C4AB and 0x0044C4D5 get the same type.

**Rows (84).** Two rows more, 0x0044F65A and 0x00F29CE0, are graded with the kit (86 below); their sources do not change.

- 0x0044C108 `??0CInventoryItemDef@@QAE@XZ`
- 0x0044C12F `?GetSizeofClass@CInventoryItemDef@@UAEKXZ`
- 0x0044C1DC `??0CCarrySlotDef@@QAE@XZ`
- 0x0044C29C `??0CHeroMarriageDef@@QAE@XZ`
- 0x0044C3AA `??0CTattooDef@@QAE@XZ`
- 0x0044C47B `??0CCombatAbilityMeleeAttackData@@QAE@W4ECombatAbilityInterfaceType@@@Z`
- 0x0044C4AB `??0CCombatAbilityStrafingData@@QAE@W4ECombatAbilityInterfaceType@@@Z`
- 0x0044C4D5 `??0CCombatAbilityProjectileAttackData@@QAE@W4ECombatAbilityInterfaceType@@@Z`
- 0x0044C503 `??0CCombatAbilityAttackBase@@QAE@W4ECombatAbilityInterfaceType@@@Z`
- 0x0044C535 `??0CCombatAbilityBlockCounterAttackDef@@QAE@XZ`
- 0x0044C549 `?GetSizeofClass@CCombatAbilityBlockCounterAttackDef@@UAEKXZ`
- 0x0044C54D `??0CCombatAbilityFlourishCounterAttackDef@@QAE@XZ`
- 0x0044C561 `?GetSizeofClass@CCombatAbilityFlourishCounterAttackDef@@UAEKXZ`
- 0x0044C565 `??0CCombatAbilityGetHitCounterAttackDef@@QAE@XZ`
- 0x0044C57D `??0CCombatAbilityStrafeDef@@QAE@XZ`
- 0x0044C599 `?GetSizeofClass@CCombatAbilityStrafeDef@@UAEKXZ`
- 0x0044C59D `??0CCombatAbilityUseProjectileWeaponDef@@QAE@XZ`
- 0x0044F753 `??_GCCarrySlotDef@@UAEPAXI@Z`
- 0x0044F7FE `??_GCHeroMarriageDef@@UAEPAXI@Z`
- 0x0044F81A `??1CHeroMarriageDef@@UAE@XZ`
- 0x0044FA51 `??_GCTattooDef@@UAEPAXI@Z`
- 0x0044FA6D `??1CTattooDef@@UAE@XZ`
- 0x0044FCD7 `??_GCCombatAbilityAttackBase@@UAEPAXI@Z`
- 0x0044FD16 `??_GCCombatAbilityBlockCounterAttackDef@@UAEPAXI@Z`
- 0x0044FD55 `??_GCCombatAbilityFlourishCounterAttackDef@@UAEPAXI@Z`
- 0x0044FD94 `??_GCCombatAbilityGetHitCounterAttackDef@@UAEPAXI@Z`
- 0x0044FDD3 `??_GCCombatAbilityStrafeDef@@UAEPAXI@Z`
- 0x0044FE12 `??_GCCombatAbilityUseProjectileWeaponDef@@UAEPAXI@Z`
- 0x00452398 `?Transfer@CHeroMarriageDef@@UAEXAAVCPersistContext@@@Z`
- 0x00452B14 `?Transfer@CCombatAbilityAttackBase@@UAEXAAVCPersistContext@@@Z`
- 0x00452B4D `??$Transfer@VCCombatAbilityData@@@CPersistContext@@QAEXAAVCCombatAbilityData@@@Z`
- 0x00452B93 `?Transfer@CCombatAbilityStrafeDef@@UAEXAAVCPersistContext@@@Z`
- 0x00452BB4 `?Transfer@CCombatAbilityUseProjectileWeaponDef@@UAEXAAVCPersistContext@@@Z`
- 0x00453867 `??0CDegradableDef@@QAE@XZ`
- 0x00453ED2 `?Copy@CCombatAbilityFlourishCounterAttackDef@@UAEXPBVCDefClassBase@@@Z`
- 0x00453EF1 `??4CCombatAbilityMeleeAttackData@@QAEAAV0@ABV0@@Z`
- 0x00453F18 `??4CCombatAbilityData@@QAEAAV0@ABV0@@Z`
- 0x00453F3F `?Copy@CCombatAbilityGetHitCounterAttackDef@@UAEXPBVCDefClassBase@@@Z`
- 0x00454AB2 `?Copy@CCombatAbilityBlockCounterAttackDef@@UAEXPBVCDefClassBase@@@Z`
- 0x0045604D `??0CHeroAbilityDef@@QAE@XZ`
- 0x00457073 `??0CSpecialAbilitiesAssassinRushDef@@QAE@XZ`
- 0x004572CE `??0CSpecialAbilitiesBerserkDef@@QAE@XZ`
- 0x004573E1 `??_GCSpecialAbilitiesBerserkDef@@UAEPAXI@Z`
- 0x004573FD `??1CSpecialAbilitiesBerserkDef@@UAE@XZ`
- 0x00457537 `??0CSpecialAbilitiesBulletTimeDef@@QAE@XZ`
- 0x004575E0 `??_GCSpecialAbilitiesBulletTimeDef@@UAEPAXI@Z`
- 0x004575FC `??1CSpecialAbilitiesBulletTimeDef@@UAE@XZ`
- 0x00457716 `??0CSpecialAbilitiesEnflameDef@@QAE@XZ`
- 0x00457B8B `??0CSpecialAbilitiesLightningSpellDef@@QAE@XZ`
- 0x00457C84 `??_GCSpecialAbilitiesLightningSpellDef@@UAEPAXI@Z`
- 0x00457CA0 `??1CSpecialAbilitiesLightningSpellDef@@UAE@XZ`
- 0x00457F73 `??0CSpecialAbilitiesThunderLightningStormDef@@QAE@XZ`
- 0x00458017 `??_GCSpecialAbilitiesThunderLightningStormDef@@UAEPAXI@Z`
- 0x00461BB7 `??4CCombatAbilityBlockingData_Retail@@QAEAAU0@ABU0@@Z`
- 0x0046EE2D `??0CQuickAccessItemButtonGuiDef@@QAE@ABV0@@Z`
- 0x0046F6DC `??0CLensFlareElementDef@@QAE@ABV0@@Z`
- 0x00476D9D `??$uninitialized_fill_n@PAVCLensFlareElementDef@@IV1@@std@@YIPAVCLensFlareElementDef@@PAV1@IABV1@@Z`
- 0x004787F6 `??0CAbilityTrackLevelDef@@QAE@ABV0@@Z`
- 0x004D36FE `??0CTrophyDef@@QAE@XZ`
- 0x004D3F83 `??0COpinionOfHeroDef@@QAE@XZ`
- 0x004D5056 `??0CActivateQuestDef@@QAE@XZ`
- 0x004D7A25 `??0CBedDef@@QAE@XZ`
- 0x004D7F91 `??_GCTrophyDef@@UAEPAXI@Z`
- 0x004D7FAD `??1CTrophyDef@@UAE@XZ`
- 0x004D83EF `??_GCOpinionOfHeroDef@@UAEPAXI@Z`
- 0x004D8A48 `??_GCActivateQuestDef@@UAEPAXI@Z`
- 0x004DA809 `??_GCBedDef@@UAEPAXI@Z`
- 0x004DDB2C `??0CBuyableHouseDef@@QAE@XZ`
- 0x004DED22 `??0CTavernGameSpotTheAdditionDef@@QAE@XZ`
- 0x004DFF04 `??0CVillageDef@@QAE@XZ`
- 0x004E015E `??_GCBuyableHouseDef@@UAEPAXI@Z`
- 0x004E017A `??1CBuyableHouseDef@@UAE@XZ`
- 0x004E0E79 `?Copy@CActivateQuestDef@@UAEXPBVCDefClassBase@@@Z`
- 0x004E11DC `??_GCTavernGameSpotTheAdditionDef@@UAEPAXI@Z`
- 0x004E11F8 `??1CTavernGameSpotTheAdditionDef@@UAE@XZ`
- 0x004E2154 `??_GCVillageDef@@UAEPAXI@Z`
- 0x004E247A `??0CContainerRewardHeroDef@@QAE@XZ`
- 0x004E2497 `?GetSizeofClass@CContainerRewardHeroDef@@UAEKXZ`
- 0x004E3C97 `??_GCContainerRewardHeroDef@@UAEPAXI@Z`
- 0x004E3CB3 `??1CContainerRewardHeroDef@@UAE@XZ`
- 0x007B5740 `?Transfer@CActivateQuestDef@@UAEXAAVCPersistContext@@@Z`
- 0x00F25F50 `?Copy@CArenaWaveDef@@UAEXPBVCDefClassBase@@@Z`
- 0x00F29C10 `??0CRegionScriptDef@@QAE@XZ`
- 0x00F29C50 `?GetSizeofClass@CRegionScriptDef@@UAEKXZ`
- 0x0044F65A `??_GCInventoryItemDef@@UAEPAXI@Z`
- 0x00F29CE0 `??_GCRegionScriptDef@@UAEPAXI@Z`

**Own functions.** All 84 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at 852470063f: pre-check PASS; step 4: 93 of 93 rows; step 4c: 299 references, 0 BAD; step 4d: 86 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 77 OK, 9 BETTER. Behaviour tests, `logs/kit_tests.log`: 86 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

No line had to be corrected.

**Open, as at HEAD.** 0x00461BB7 takes engine/CCombatAbilityData.h for its base and keeps its own landed name `CCombatAbilityBlockingData_Retail::operator=`; both PDBs have it as `??4CCombatAbilityBlockingData@@QAEAAV0@ABV0@@Z`. The row and its callers take that name in a later naming kit. In the table above "not written" means that the row no longer emits this table: Fable.exe does not store it there either. The four block abilities (0x00453E2D, 0x00453E51 and their derived classes) are in another kit.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. None of them is used: no class table and no function of the same object refers to one.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??$Transfer@VCDefString@@@CPersistContext@@QAEXPBDAAVCDefString@@@Z` | 0x007E3AA0 | 1: 0x007B5740 | none |
| `??$Transfer@_N@CPersistContext@@QAEXPBDAA_N@Z` | 0x004107C0 | 1: 0x007B5740 | none |

## Landing

- Queue subject: `land: definition and combat ability constructors write whole class tables whose functions have their PDB names, 84 rows (C_DEFTAB_3F)`
- Body: `The constructors of these definition classes stand on the shared headers, and every class table they write has all slots of Fable.exe. The functions in those tables that had landed as free functions with made-up names are members of the class again.`
