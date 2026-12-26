# C_DEFTAB_2F: the constructors of definition classes write their whole class tables, 102 landed rows

Account C kit (builder CB4), built from the edits of orders 2 and 3 of the list of faulty class tables, group DEF; among them the classes whose constructors C_MAPCTOR_1 respelled, and three classes left over from the other kits of the group. Built at 335aa371ad. Gated at 0d26d2e3bc. engine/CClockDef.h is new. engine/CChestDef.h gets one opt-in switch, `FABLE_RETAIL_CCHESTDEF_MEMBER_TYPES`, off by default. Five headers get one opt-in switch each, `FABLE_RETAIL_<CLASS>_IMPLICIT_CTOR`, off by default, under which the class declares no default constructor: engine/CTargetingDef.h, CMaterialDef.h, CFlammableDef.h, CTrapDef.h and CTavernGameCardBaseDef.h (there also without the declared copy constructor, which would keep the compiler from writing a default one; both PDBs flag it as compiler-generated too). The other rows use switches that are there.

**Problem.** The constructors of these definition classes were landed with small local classes that have one virtual function. Each such row wrote a class table with one slot in place of the 25 of Fable.exe, and its object can be the one from which the linker takes the table. Eight more definition classes had a table with one slot, with three wrong slots or with an unnamed deleting destructor, for the same reason or because the deleting destructor was landed under a made-up name.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01230BA0 `CDefPointeeBase` | 10 | 1 slot | right | 0x004304E0 0x004317B0 0x004317D0 0x00432C40 0x004340D0 0x0044C146 0x0044C32D 0x0044C37E 0x0044C394 0x0044C5BD 0x0044C5D3 0x0044C5FF 0x0044C62B 0x0044C641 0x0044C657 0x0044C683 0x0044F607 0x004538CB 0x004546F5 0x0045470E 0x004D3291 0x004D330A 0x004D33B0 0x004D340C 0x004D35CC 0x004D3642 0x004D3826 0x004D38B7 0x004D3926 0x004D4578 0x004D462A 0x004D488B 0x004D4FFD 0x004D50A0 0x004D5116 0x004D5392 0x004D59C8 0x004D5B03 0x004D5C31 0x004D5C77 0x004D5DD5 0x004D5DFE 0x004D5F95 0x004D618E 0x004D648D 0x004D64E6 0x004D65EF 0x004D665E 0x004D669A 0x004D79F9 0x004D8072 0x004E1195 0x004E284B 0x004E2869 0x004E2DB2 0x004E2DCB 0x004E380E 0x004E3DC3 0x004E3E2A 0x004E4477 0x004E4552 0x004E5CF2 0x004E5EEC |
| 0x01230BCC `CDefClassBase` | 25 | 1 slot | right | 0x004304E0 0x004317B0 0x004317D0 0x00432C40 0x004340D0 |
| 0x01230CBC `CParentDefClassBase` | 25 | 1 slot | right | 0x004304E0 0x004317B0 0x004317D0 0x00432C40 0x004340D0 |
| 0x01230EEC `NUISystem::CUIMiscThingsDef` | 25 | 25 slots, 1 unnamed | right | 0x004304E0 0x004317B0 0x004317D0 0x00432C40 |
| 0x012311F4 `CEngineVideoOptionsDef` | 25 | 1 slot | right | 0x004340D0 |
| 0x01231E34 `CPhysicsDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C146 |
| 0x012321AC `CCreatureStatsDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C32D |
| 0x012322E4 `CBonusItemDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C37E |
| 0x0123234C `CHeroTitleDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C394 |
| 0x01232744 `CDragonActionSwoopDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C5BD |
| 0x012327AC `CDragonActionNapalmDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C5D3 |
| 0x0123287C `CAugmentationDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C5FF |
| 0x0123294C `CJackDragonDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C62B |
| 0x012329B4 `CBriarRoseDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C641 |
| 0x01232A1C `CSnowTrollDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C657 |
| 0x01232AEC `CSummonerDef` | 25 | 1 slot, 1 unnamed | right | 0x0044C683 |
| 0x01232BBC `CThingMultiArrowShotDef` | 25 | 1 slot, 1 unnamed | right | 0x0044F607 |
| 0x01232D84 `CTargetingDef` | 25 | 1 slot, 1 unnamed | right | 0x004538CB 0x004546F5 0x0045470E |
| 0x012332CC `CThingSwitchDef` | 25 | 1 slot, 1 unnamed | right | 0x00454EFF |
| 0x0123346C `CInventoryCategoryDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00455572 0x0045569C |
| 0x012334D4 `CMessageEventDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004556B8 0x0045585A |
| 0x012336DC `CMaterialDef` | 25 | 25 slots, 3 wrong | right | 0x00455CD1 0x0045C2CA |
| 0x01233C4C `CCameraManagerSetDef` | 25 | 26 slots, 4 wrong | right | 0x00456802 |
| 0x01233CB4 `CHeroPostcardGeneratorDef` | 25 | 26 slots, 4 wrong | right | 0x0045686D |
| 0x01233EBC `CCombatDialogueDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00456DE3 0x00456EED |
| 0x012344D4 `CSpecialAbilitiesGhostSwordDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004579F7 0x00457A67 |
| 0x012347AC `CSpecialAbilitiesDrunkennessDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00457EFD 0x00457F57 |
| 0x01234C24 `CLightningDef` | 25 | 26 slots, 4 wrong | right | 0x004588FB |
| 0x01234F24 `CCreatureAbilityDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x0045933D 0x00459407 |
| 0x01234FF4 `CPlayerDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x0045956C 0x004595E3 |
| 0x0123505C `CPlayerMovementDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004595FF 0x004596D2 |
| 0x0123512C `CEngineThemeGroupDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x0045974E 0x00459767 |
| 0x01235194 `CEngineThemeDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00459783 0x00459A53 |
| 0x0123A69C `CWifeDef` | 25 | 1 slot, 1 unnamed | right | 0x004D3291 |
| 0x0123A714 `CDoorDef` | 25 | 1 slot, 1 unnamed | right | 0x004D330A |
| 0x0123A7AC `CKickableDef` | 25 | 1 slot, 1 unnamed | right | 0x004D33B0 |
| 0x0123A88C `CSpotLightDef` | 25 | 1 slot, 1 unnamed | right | 0x004D340C |
| 0x0123AA9C `CPerceivedThingDef` | 25 | 1 slot, 1 unnamed | right | 0x004D35CC |
| 0x0123AB1C `CStealthDef` | 25 | 1 slot, 1 unnamed | right | 0x004D3642 |
| 0x0123ACDC `CChestDef` | 25 | 1 slot, 1 unnamed | right | 0x004D3826 0x004D8072 |
| 0x0123AD7C `CExplodingObjectDef` | 25 | 1 slot, 1 unnamed | right | 0x004D38B7 |
| 0x0123AE14 `CLookDef` | 25 | 1 slot, 1 unnamed | right | 0x004D3926 |
| 0x0123BD14 `CHighlightItemDef` | 25 | 1 slot, 1 unnamed | right | 0x004D4578 |
| 0x0123BE54 `CHeroCentreDef` | 25 | 1 slot, 1 unnamed | right | 0x004D462A |
| 0x0123C0A4 `CShipDef` | 25 | 1 slot, 1 unnamed | right | 0x004D488B |
| 0x0123C75C `CGuardDef` | 25 | 1 slot, 1 unnamed | right | 0x004D4FFD |
| 0x0123C86C `CCrateStackDef` | 25 | 1 slot, 1 unnamed | right | 0x004D50A0 |
| 0x0123C8FC `COverheadDisplayDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5116 |
| 0x0123CCA4 `CThingDrainLifeShotDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5392 |
| 0x0123D4D4 `CTavernGameCoinGolfDef` | 25 | 1 slot, 1 unnamed | right | 0x004D59C8 |
| 0x0123D5E4 `CDecapitationDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5B03 |
| 0x0123D74C `CWallMountEffectsDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5C31 |
| 0x0123D7BC `CFishDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5C77 |
| 0x0123DA24 `CKrakenTentacleDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5DD5 |
| 0x0123DAA4 `CAICreatureWillPowerIndicatorDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5DFE |
| 0x0123DCA4 `CFishingRodDef` | 25 | 1 slot, 1 unnamed | right | 0x004D5F95 |
| 0x0123DEB4 `CSummonDef` | 25 | 1 slot, 1 unnamed | right | 0x004D618E |
| 0x0123E324 `CWillResponseDef` | 25 | 1 slot, 1 unnamed | right | 0x004D648D |
| 0x0123E3B4 `CBettingDef` | 25 | 1 slot, 1 unnamed | right | 0x004D64E6 |
| 0x0123E504 `COracleMinigameDef` | 25 | 1 slot, 1 unnamed | right | 0x004D65EF |
| 0x0123E5EC `CLightningOrbDef` | 25 | 1 slot, 1 unnamed | right | 0x004D665E |
| 0x0123E67C `CHasNameDef` | 25 | 1 slot, 1 unnamed | right | 0x004D669A |
| 0x0123E7EC `CCarryableDef` | 25 | 1 slot, 1 unnamed | right | 0x004D79F9 |
| 0x0124258C `CTavernGameCardBaseDef` | 25 | 1 slot | right | 0x004E1195 0x004E2DB2 0x004E2DCB |
| 0x01242984 `CFlammableDef` | 25 | 1 slot, 1 unnamed | right | 0x004E284B 0x004E2869 0x004E3DC3 |
| 0x01242C34 `CClockDef` | 25 | 1 slot, 1 unnamed | right | 0x004E380E 0x004E4477 0x004E4552 |
| 0x01242C9C `CMazeBattleDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004E382C 0x004E38B2 |
| 0x01242DD4 `CWaspQueenBattleDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004E398C 0x004E39B2 |
| 0x01242E3C `CJackOfBladesBattleDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004E39CE 0x004E3AAE |
| 0x01242EA4 `CScorpionKingBattleDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x004E3ACA 0x004E3B50 |
| 0x01242F0C `CTrollBattleDef` | 25 | 26 slots, 4 wrong | right | 0x004E3B6C |
| 0x01243054 `CTrapDef` | 25 | 1 slot, 1 unnamed | right | 0x004E3E2A 0x004E5CF2 0x004E5EEC |

2. **The constructor rows are thin rows on the unit of their `Alloc`** (Option S, owner ruling of 2026-11-24): such a row has no code of its own. Both PDBs mark the default constructor of each class as compiler-generated in the type records. Four constructors are no such rows, see below: 0x004D3826 (CChestDef), 0x004304E0 (NUISystem::CUIMiscThingsDef), 0x004D33B0 and 0x004D50A0. `Alloc` is `return new CLASS;`, so VC7.1 writes the constructor, the deleting destructor and the class table there, all three on the shared header. The bytes of the constructor in that object are equal to Fable.exe, with every call.

3. **Fourteen deleting destructors take their PDB names** (`??_G` with the class of the table) and are thin rows on the same units.

4. **One unit writes the constructor out.** 0x0045974E (`CEngineThemeGroupDef`) is a thin row on 0x004629D2, a landed row that this kit does not edit. That row has a class of its own with an empty inline constructor. The constructor is pick-any there, and the class table and the bytes are equal to Fable.exe. The compiler's own form comes when the class gets a shared header.

5. **0x004D33B0 (`CKickableDef`) and 0x004D50A0 (`CCrateStackDef`) write their function themselves and are no thin rows.** The unit of their `Alloc` is compiled for size, which aligns a function to one byte; both rows were landed with an alignment of 16 and keep it here. Fable.exe is no evidence for that 16: from behind 0x004D2EF0 to before 0x004FA550 it has 2,760 functions without a padding byte, 183 of them at a multiple of 16, where chance gives 172. So one byte is most probably right for these two as well. The check of the gate (leafeq.py) stops at a change from 16 to 1; account A has put that question to the owner. If the answer is yes, the two become thin rows of their `Alloc` units and the helpers go. Until then the rows build the compiler's own constructor from the same shared header for speed; the 18 bytes are the same. An inline function that is never called and leaves no code names the class table first, so that the deleting destructor in the object keeps the form of its home. It is marked as scaffolding.

6. **The deleting destructors 0x0045470E, 0x004E4552, 0x004E5EEC, 0x004317B0, 0x004D8072, 0x004E2869 and 0x004E2DCB are thin rows** on the unit that writes the class table (Option S, owner ruling of 2026-11-24): they have no code of their own.

7. **engine/CClockDef.h is new**: base, members and virtual functions from the class record of both PDBs, offsets from Fable.exe (`Sound` at +0x28, `HandType` at +0x34, 0x38 bytes). All seven landed functions of the class use it, in place of seven local models.

8. **0x004304E0 and 0x004317D0**: the copy of `_M_erase` of `map<CCharString, long>` that these units write and use had 59 bytes in place of the 53 of its home 0x0043020A. The switch `FABLE_RETAIL_STLP_CHAR_LONG_ERASE_OWNER_PASS26` of stlport/fable_map.h, which other rows use already, compiles it for size as retail did. The differing unused copies of `clear` (0x0043027A) and of the destructor 0x004302CD are gone with it.

9. **0x004D3826 `CChestDef`**: the member at +0x30 is a `CCharString` in Ego_r.pdb; the header had a stand-in of the same size. With its type the compiler writes the constructor and the deleting destructor of Fable.exe by itself; one function in an unnamed namespace, never called and marked "scaffolding, not retail", makes it do so.

10. **0x00432C40 `NUISystem::CUIMiscThingsDef::Alloc` is a thin row on the unit of 0x004304E0.** That unit defines the factory already, because its `new` is what makes VC7.1 write the constructor and the class table. With a file of its own the function would be defined twice. Name and bytes stay.

11. **The draft C_DEFTAB_10 is part of this kit.** Its 21 rows (0x004304E0, 0x004317B0, 0x004317D0, 0x00432C40, 0x004538CB, 0x0045470E, 0x00455CD1, 0x004D3826, 0x004D8072, 0x004E284B, 0x004E2869, 0x004E2DCB, 0x004E380E, 0x004E3828, 0x004E3E2A, 0x004E444B, 0x004E4450, 0x004E4477, 0x004E448D, 0x004E4552 and 0x004E5EEC) were to be a kit of their own; no kit of that name follows.

12. **Default constructors in the compiler's own form (R1, owner, 2026-12-06).** Asked about the default constructors of the `Alloc` factories of the definition classes, the owner answered: "For the constructors you asked about, do them the way retail does if possible" (docs/HANDOFF.md, "R1 ruled"; EXTRA_RULES.md). Each class below has an `Alloc` factory, and Ego_r.pdb and FableWin.pdb both flag its default constructor as compiler-generated (tpi_flags.py). So the rows of this kit write none of the 69 bodies; one, 0x0045974E, is still written out in a landed row outside the kit (item 4):

| Constructor | Class | Ego_r.pdb | FableWin.pdb |
|---|---|---|---|
| 0x004304E0 | CUIMiscThingsDef | compiler-generated | compiler-generated |
| 0x004340D0 | CEngineVideoOptionsDef | compiler-generated | compiler-generated |
| 0x0044C146 | CPhysicsDef | compiler-generated | compiler-generated |
| 0x0044C32D | CCreatureStatsDef | compiler-generated | compiler-generated |
| 0x0044C37E | CBonusItemDef | compiler-generated | compiler-generated |
| 0x0044C394 | CHeroTitleDef | compiler-generated | compiler-generated |
| 0x0044C5BD | CDragonActionSwoopDef | compiler-generated | compiler-generated |
| 0x0044C5D3 | CDragonActionNapalmDef | compiler-generated | compiler-generated |
| 0x0044C5FF | CAugmentationDef | compiler-generated | compiler-generated |
| 0x0044C62B | CJackDragonDef | compiler-generated | compiler-generated |
| 0x0044C641 | CBriarRoseDef | compiler-generated | compiler-generated |
| 0x0044C657 | CSnowTrollDef | compiler-generated | compiler-generated |
| 0x0044C683 | CSummonerDef | compiler-generated | compiler-generated |
| 0x0044F607 | CThingMultiArrowShotDef | compiler-generated | compiler-generated |
| 0x004538CB | CTargetingDef | compiler-generated | compiler-generated |
| 0x00454EFF | CThingSwitchDef | compiler-generated | compiler-generated |
| 0x00455572 | CInventoryCategoryDef | compiler-generated | compiler-generated |
| 0x004556B8 | CMessageEventDef | compiler-generated | compiler-generated |
| 0x00455CD1 | CMaterialDef | compiler-generated | compiler-generated |
| 0x00456802 | CCameraManagerSetDef | compiler-generated | compiler-generated |
| 0x0045686D | CHeroPostcardGeneratorDef | compiler-generated | compiler-generated |
| 0x00456DE3 | CCombatDialogueDef | compiler-generated | compiler-generated |
| 0x004579F7 | CSpecialAbilitiesGhostSwordDef | compiler-generated | compiler-generated |
| 0x00457EFD | CSpecialAbilitiesDrunkennessDef | compiler-generated | compiler-generated |
| 0x004588FB | CLightningDef | compiler-generated | compiler-generated |
| 0x0045933D | CCreatureAbilityDef | compiler-generated | compiler-generated |
| 0x0045956C | CPlayerDef | compiler-generated | compiler-generated |
| 0x004595FF | CPlayerMovementDef | compiler-generated | compiler-generated |
| 0x0045974E | CEngineThemeGroupDef | compiler-generated | compiler-generated |
| 0x00459783 | CEngineThemeDef | compiler-generated | compiler-generated |
| 0x004D3291 | CWifeDef | compiler-generated | compiler-generated |
| 0x004D330A | CDoorDef | compiler-generated | compiler-generated |
| 0x004D33B0 | CKickableDef | compiler-generated | compiler-generated |
| 0x004D340C | CSpotLightDef | compiler-generated | compiler-generated |
| 0x004D35CC | CPerceivedThingDef | compiler-generated | compiler-generated |
| 0x004D3642 | CStealthDef | compiler-generated | compiler-generated |
| 0x004D3826 | CChestDef | compiler-generated | compiler-generated |
| 0x004D38B7 | CExplodingObjectDef | compiler-generated | compiler-generated |
| 0x004D3926 | CLookDef | compiler-generated | compiler-generated |
| 0x004D4578 | CHighlightItemDef | compiler-generated | compiler-generated |
| 0x004D462A | CHeroCentreDef | compiler-generated | compiler-generated |
| 0x004D488B | CShipDef | compiler-generated | compiler-generated |
| 0x004D4FFD | CGuardDef | compiler-generated | compiler-generated |
| 0x004D50A0 | CCrateStackDef | compiler-generated | compiler-generated |
| 0x004D5116 | COverheadDisplayDef | compiler-generated | compiler-generated |
| 0x004D5392 | CThingDrainLifeShotDef | compiler-generated | compiler-generated |
| 0x004D59C8 | CTavernGameCoinGolfDef | compiler-generated | compiler-generated |
| 0x004D5B03 | CDecapitationDef | compiler-generated | compiler-generated |
| 0x004D5C31 | CWallMountEffectsDef | compiler-generated | compiler-generated |
| 0x004D5C77 | CFishDef | compiler-generated | compiler-generated |
| 0x004D5DD5 | CKrakenTentacleDef | compiler-generated | compiler-generated |
| 0x004D5DFE | CAICreatureWillPowerIndicatorDef | compiler-generated | compiler-generated |
| 0x004D5F95 | CFishingRodDef | compiler-generated | compiler-generated |
| 0x004D618E | CSummonDef | compiler-generated | compiler-generated |
| 0x004D648D | CWillResponseDef | compiler-generated | compiler-generated |
| 0x004D64E6 | CBettingDef | compiler-generated | compiler-generated |
| 0x004D65EF | COracleMinigameDef | compiler-generated | compiler-generated |
| 0x004D665E | CLightningOrbDef | compiler-generated | compiler-generated |
| 0x004D669A | CHasNameDef | compiler-generated | compiler-generated |
| 0x004D79F9 | CCarryableDef | compiler-generated | compiler-generated |
| 0x004E1195 | CTavernGameCardBaseDef | compiler-generated | compiler-generated |
| 0x004E284B | CFlammableDef | compiler-generated | compiler-generated |
| 0x004E380E | CClockDef | compiler-generated | compiler-generated |
| 0x004E382C | CMazeBattleDef | compiler-generated | compiler-generated |
| 0x004E398C | CWaspQueenBattleDef | compiler-generated | compiler-generated |
| 0x004E39CE | CJackOfBladesBattleDef | compiler-generated | compiler-generated |
| 0x004E3ACA | CScorpionKingBattleDef | compiler-generated | compiler-generated |
| 0x004E3B6C | CTrollBattleDef | compiler-generated | compiler-generated |
| 0x004E3E2A | CTrapDef | compiler-generated | compiler-generated |


13. **Five constructors were written out and strong at HEAD, although both PDBs flag them as compiler-generated:** 0x004538CB `CTargetingDef`, 0x00455CD1 `CMaterialDef`, 0x004E284B `CFlammableDef`, 0x004E3E2A `CTrapDef` and 0x004E1195 `CTavernGameCardBaseDef`. The class declares none now, the unit of `Alloc` (0x004546F5, 0x0045C2CA, 0x004E3DC3, 0x004E5CF2, 0x004E2DB2) writes it, and the constructor's row is a thin row of that unit. In Fable.exe all five `Alloc` functions jump to the constructor and none expands it; the compiled `Alloc` functions do the same. The five go from strong to pick-any (HOME_CHANGE.tsv, on the MAY list since 2026-12-26 02:36 UTC). 0x004E2DB2 also gets its PDB name `CTavernGameCardBaseDef::Alloc` and the shared header in place of a stand-in class; its landed caller 0x004EE23F binds that name already.

14. **0x00434220 comes along.** It is a landed thin row that includes the file of 0x004340D0, which changes here. The kit does not edit it; its own function and its table are compared again like those of every row.

15. **0x004E2DB2 takes its PDB name.** `CTavernGameCardBaseDef::Alloc` was landed as a free function `CTavernGameCardBaseDef_Alloc`. Ego_r.pdb and FableWin.pdb both hold `?Alloc@CTavernGameCardBaseDef@@SIPAVCDefClassBase@@XZ`, and the landed row 0x004EE23F refers to it by that name already.

16. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x004317B0 | 0x004304E0 |
| 0x00432C40 | 0x004304E0 |
| 0x004340D0 | 0x00434540 |
| 0x0044C146 | 0x0044F67C |
| 0x0044C32D | 0x0044F8EB |
| 0x0044C37E | 0x0044F9AF |
| 0x0044C394 | 0x0044F9F5 |
| 0x0044C5BD | 0x0044FE3B |
| 0x0044C5D3 | 0x0044FE81 |
| 0x0044C5FF | 0x0044FF0D |
| 0x0044C62B | 0x0044FF99 |
| 0x0044C641 | 0x0044FFDF |
| 0x0044C657 | 0x00450025 |
| 0x0044C683 | 0x004500B1 |
| 0x0044F607 | 0x00450B55 |
| 0x004538CB | 0x004546F5 |
| 0x0045470E | 0x004546F5 |
| 0x00454EFF | 0x0045948D |
| 0x00455572 | 0x0045BD8D |
| 0x0045569C | 0x0045BD8D |
| 0x004556B8 | 0x0045BDE9 |
| 0x0045585A | 0x0045BDE9 |
| 0x00455CD1 | 0x0045C2CA |
| 0x00456802 | 0x0045D5AA |
| 0x0045686D | 0x0045D613 |
| 0x00456DE3 | 0x0045E5F9 |
| 0x00456EED | 0x0045E5F9 |
| 0x004579F7 | 0x004601C1 |
| 0x00457A67 | 0x004601C1 |
| 0x00457EFD | 0x004605BC |
| 0x00457F57 | 0x004605BC |
| 0x004588FB | 0x00461F17 |
| 0x0045933D | 0x00462827 |
| 0x00459407 | 0x00462827 |
| 0x0045956C | 0x004628A7 |
| 0x004595E3 | 0x004628A7 |
| 0x004595FF | 0x00462945 |
| 0x004596D2 | 0x00462945 |
| 0x0045974E | 0x004629D2 |
| 0x00459767 | 0x004629D2 |
| 0x00459783 | 0x00462AE9 |
| 0x00459A53 | 0x00462AE9 |
| 0x004D3291 | 0x004D7BA1 |
| 0x004D330A | 0x004D7BE7 |
| 0x004D340C | 0x004D7CB9 |
| 0x004D35CC | 0x004D7EB6 |
| 0x004D3642 | 0x004D7EFC |
| 0x004D38B7 | 0x004D809E |
| 0x004D3926 | 0x004D80E4 |
| 0x004D4578 | 0x004D8671 |
| 0x004D462A | 0x004D86F0 |
| 0x004D488B | 0x004D8799 |
| 0x004D4FFD | 0x004D89EC |
| 0x004D5116 | 0x004D8AB0 |
| 0x004D5392 | 0x004D8D56 |
| 0x004D59C8 | 0x004D8F97 |
| 0x004D5B03 | 0x004D9047 |
| 0x004D5C31 | 0x004D90C6 |
| 0x004D5C77 | 0x004D910C |
| 0x004D5DD5 | 0x004D9224 |
| 0x004D5DFE | 0x004D926A |
| 0x004D5F95 | 0x004D9321 |
| 0x004D618E | 0x004D93E6 |
| 0x004D648D | 0x004D9629 |
| 0x004D64E6 | 0x004D96DD |
| 0x004D65EF | 0x004D97E9 |
| 0x004D665E | 0x004D9882 |
| 0x004D669A | 0x004D98C8 |
| 0x004D79F9 | 0x004DA767 |
| 0x004D8072 | 0x004D3826 |
| 0x004E1195 | 0x004E2DB2 |
| 0x004E284B | 0x004E3DC3 |
| 0x004E2869 | 0x004E3DC3 |
| 0x004E2DCB | 0x004E2DB2 |
| 0x004E380E | 0x004E4477 |
| 0x004E382C | 0x004E45CE |
| 0x004E38B2 | 0x004E45CE |
| 0x004E398C | 0x004E46A4 |
| 0x004E39B2 | 0x004E46A4 |
| 0x004E39CE | 0x004E4748 |
| 0x004E3AAE | 0x004E4748 |
| 0x004E3ACA | 0x004E47BF |
| 0x004E3B50 | 0x004E47BF |
| 0x004E3B6C | 0x004E4833 |
| 0x004E3E2A | 0x004E5CF2 |
| 0x004E4552 | 0x004E4477 |
| 0x004E5EEC | 0x004E5CF2 |

17. **13 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CClockDef.h | 5: 0x004E3828 0x004E444B 0x004E4450 0x004E4477 0x004E448D |
| fable_compiler.h, fable_string.h | 2: 0x004304E0 0x004317D0 |
| engine/ETargetingType.h | 1: 0x004546F5 |
| engine/CBlendedParticleEffectSet.h, stlport/fable_containers.h | 1: 0x0045C2CA |
| engine/CKickableDef.h, fable_string.h | 1: 0x004D33B0 |
| engine/CChestDef.h | 1: 0x004D3826 |
| engine/CCrateStackDef.h, fable_string.h | 1: 0x004D50A0 |
| engine/CCardDef.h, engine/CCardPositionsDef.h, engine/CTavernGameCardBaseDef.h, fable_string.h | 1: 0x004E2DB2 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB. The new names are written by the compiler for the class; the destructor of each class is virtual.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. None.

**Rows (102)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x004304E0 | (caller) | own name unchanged; new callee names: none | |
| 0x004317B0 | `CUIMiscThingsDef::ScalarDeletingDestructor(unsigned int)` | `NUISystem::CUIMiscThingsDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004317D0 | (caller) | own name unchanged; new callee names: none | |
| 0x00432C40 | (caller) | own name unchanged; new callee names: none | |
| 0x004340D0 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C146 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C32D | (caller) | own name unchanged; new callee names: none | |
| 0x0044C37E | (caller) | own name unchanged; new callee names: none | |
| 0x0044C394 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C5BD | (caller) | own name unchanged; new callee names: none | |
| 0x0044C5D3 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C5FF | (caller) | own name unchanged; new callee names: none | |
| 0x0044C62B | (caller) | own name unchanged; new callee names: none | |
| 0x0044C641 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C657 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C683 | (caller) | own name unchanged; new callee names: none | |
| 0x0044F607 | (caller) | own name unchanged; new callee names: none | |
| 0x004538CB | (caller) | own name unchanged; new callee names: none | |
| 0x004546F5 | (caller) | own name unchanged; new callee names: none | |
| 0x0045470E | `CTargetingDef::CTargetingDef_scalar_deleting_destructor(unsigned char)` | `CTargetingDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x00454EFF | (caller) | own name unchanged; new callee names: none | |
| 0x00455572 | (caller) | own name unchanged; new callee names: none | |
| 0x0045569C | `CInventoryCategoryDef_scalar_deleting_destructor(CInventoryCategoryDef *, int, unsigned int)` | `CInventoryCategoryDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004556B8 | (caller) | own name unchanged; new callee names: none | |
| 0x0045585A | `CLBP_Vtbl::CMessageEventDef_scalar_deleting_destructor(unsigned int)` | `CMessageEventDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00455CD1 | (caller) | own name unchanged; new callee names: none | |
| 0x00456802 | (caller) | own name unchanged; new callee names: none | |
| 0x0045686D | (caller) | own name unchanged; new callee names: none | |
| 0x00456DE3 | (caller) | own name unchanged; new callee names: none | |
| 0x00456EED | `CCombatDialogueDef_scalar_deleting_destructor(CCombatDialogueDef *, int, unsigned int)` | `CCombatDialogueDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004579F7 | (caller) | own name unchanged; new callee names: none | |
| 0x00457A67 | `CSpecialAbilitiesGhostSwordDef_scalar_deleting_destructor(CSpecialAbilitiesGhostSwordDef *, int, unsigned int)` | `CSpecialAbilitiesGhostSwordDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x00457EFD | (caller) | own name unchanged; new callee names: none | |
| 0x00457F57 | `CSpecialAbilitiesDrunkennessDef_scalar_deleting_destructor(CSpecialAbilitiesDrunkennessDef *, int, unsigned in` | `CSpecialAbilitiesDrunkennessDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004588FB | (caller) | own name unchanged; new callee names: none | |
| 0x0045933D | (caller) | own name unchanged; new callee names: none | |
| 0x00459407 | `CCreatureAbilityDef::ScalarDeletingDestructor(unsigned int)` | `CCreatureAbilityDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x0045956C | (caller) | own name unchanged; new callee names: none | |
| 0x004595E3 | `CPlayerDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CPlayerDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004595FF | (caller) | own name unchanged; new callee names: none | |
| 0x004596D2 | `CPlayerMovementDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CPlayerMovementDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x0045974E | (caller) | own name unchanged; new callee names: none | |
| 0x00459767 | `CEngineThemeGroupDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CEngineThemeGroupDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x00459783 | (caller) | own name unchanged; new callee names: none | |
| 0x00459A53 | `CEngineThemeDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CEngineThemeDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x0045C2CA | (caller) | own name unchanged; new callee names: none | |
| 0x004D3291 | (caller) | own name unchanged; new callee names: none | |
| 0x004D330A | (caller) | own name unchanged; new callee names: none | |
| 0x004D33B0 | (caller) | own name unchanged; new callee names: none | |
| 0x004D340C | (caller) | own name unchanged; new callee names: none | |
| 0x004D35CC | (caller) | own name unchanged; new callee names: none | |
| 0x004D3642 | (caller) | own name unchanged; new callee names: none | |
| 0x004D3826 | (caller) | own name unchanged; new callee names: none | |
| 0x004D38B7 | (caller) | own name unchanged; new callee names: none | |
| 0x004D3926 | (caller) | own name unchanged; new callee names: none | |
| 0x004D4578 | (caller) | own name unchanged; new callee names: none | |
| 0x004D462A | (caller) | own name unchanged; new callee names: none | |
| 0x004D488B | (caller) | own name unchanged; new callee names: none | |
| 0x004D4FFD | (caller) | own name unchanged; new callee names: none | |
| 0x004D50A0 | (caller) | own name unchanged; new callee names: none | |
| 0x004D5116 | (caller) | own name unchanged; new callee names: none | |
| 0x004D5392 | (caller) | own name unchanged; new callee names: none | |
| 0x004D59C8 | (caller) | own name unchanged; new callee names: none | |
| 0x004D5B03 | (caller) | own name unchanged; new callee names: none | |
| 0x004D5C31 | (caller) | own name unchanged; new callee names: none | |
| 0x004D5C77 | (caller) | own name unchanged; new callee names: none | |
| 0x004D5DD5 | (caller) | own name unchanged; new callee names: none | |
| 0x004D5DFE | (caller) | own name unchanged; new callee names: none | |
| 0x004D5F95 | (caller) | own name unchanged; new callee names: none | |
| 0x004D618E | (caller) | own name unchanged; new callee names: none | |
| 0x004D648D | (caller) | own name unchanged; new callee names: none | |
| 0x004D64E6 | (caller) | own name unchanged; new callee names: none | |
| 0x004D65EF | (caller) | own name unchanged; new callee names: none | |
| 0x004D665E | (caller) | own name unchanged; new callee names: none | |
| 0x004D669A | (caller) | own name unchanged; new callee names: none | |
| 0x004D79F9 | (caller) | own name unchanged; new callee names: none | |
| 0x004D8072 | (caller) | own name unchanged; new callee names: none | |
| 0x004E1195 | (caller) | own name unchanged; new callee names: none | |
| 0x004E284B | (caller) | own name unchanged; new callee names: 0x0044C0C0 | |
| 0x004E2869 | (caller) | own name unchanged; new callee names: none | |
| 0x004E2DB2 | `CTavernGameCardBaseDef_Alloc(void)` | `CTavernGameCardBaseDef::Alloc(void)` | Ego_r.pdb and FableWin.pdb |
| 0x004E2DCB | (caller) | own name unchanged; new callee names: none | |
| 0x004E380E | (caller) | own name unchanged; new callee names: none | |
| 0x004E3828 | (caller) | own name unchanged; new callee names: none | |
| 0x004E382C | (caller) | own name unchanged; new callee names: none | |
| 0x004E38B2 | `CMazeBattleDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CMazeBattleDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004E398C | (caller) | own name unchanged; new callee names: none | |
| 0x004E39B2 | `CWaspQueenBattleDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CWaspQueenBattleDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004E39CE | (caller) | own name unchanged; new callee names: none | |
| 0x004E3AAE | `CJackOfBladesBattleDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CJackOfBladesBattleDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004E3ACA | (caller) | own name unchanged; new callee names: none | |
| 0x004E3B50 | `CScorpionKingBattleDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CScorpionKingBattleDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004E3B6C | (caller) | own name unchanged; new callee names: none | |
| 0x004E3DC3 | (caller) | own name unchanged; new callee names: none | |
| 0x004E3E2A | (caller) | own name unchanged; new callee names: none | |
| 0x004E444B | (caller) | own name unchanged; new callee names: none | |
| 0x004E4450 | (caller) | own name unchanged; new callee names: none | |
| 0x004E4477 | (caller) | own name unchanged; new callee names: none | |
| 0x004E448D | (caller) | own name unchanged; new callee names: none | |
| 0x004E4552 | `CClockDef_scalar_deleting_destructor(CClockDef *, int, unsigned char)` | `CClockDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004E5CF2 | (caller) | own name unchanged; new callee names: none | |
| 0x004E5EEC | `CTrapDef_scalar_deleting_destructor(CTrapDef *, int, unsigned char)` | `CTrapDef::deleting destructor(unsigned int)` | Ego_r.pdb |

**Selection.** 24 homes, 0x004317B0, 0x004538CB, 0x0045470E, 0x0045569C, 0x0045585A, 0x00455CD1, 0x00456EED, 0x00457A67, 0x00457F57, 0x00459407, 0x004595E3, 0x004596D2, 0x00459767, 0x00459A53, 0x004E1195, 0x004E284B, 0x004E380E, 0x004E38B2, 0x004E39B2, 0x004E3AAE, 0x004E3B50, 0x004E3E2A, 0x004E4552, 0x004E5EEC, go from strong to pick-any. 18 are deleting destructors, which the compiler writes: 0x004317B0, 0x0045470E, 0x0045569C, 0x0045585A, 0x00456EED, 0x00457A67, 0x00457F57, 0x00459407, 0x004595E3, 0x004596D2, 0x00459767, 0x00459A53, 0x004E38B2, 0x004E39B2, 0x004E3AAE, 0x004E3B50, 0x004E4552, 0x004E5EEC. The other 6 are default constructors that both PDBs flag as compiler-generated, all on the MAY list and in `HOME_CHANGE.tsv` (items 12 and 13): 0x004538CB, 0x00455CD1, 0x004E1195, 0x004E284B, 0x004E380E, 0x004E3E2A. Every other copy that a landed object holds of one of the 24 is identical to the home (gate step 6b). No own function goes from pick-any to strong, so there is no `TO_STRONG.tsv`.

**Own functions.** All 102 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at 08ac47476a: pre-check PASS; step 4: 112 of 112 rows; step 4c: 394 references, 0 BAD, 2 stand-in names as at HEAD; step 4d: 103 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 102 OK, 1 BETTER. Behaviour tests, `logs/kit_tests.log`: 103 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

No line had to be corrected.

**Open, as at HEAD.** The definition classes whose `Copy`, `Transfer` or `GetSizeofClass` still has a made-up name, and those whose `Alloc` calls the constructor, follow in the next kits of this group. One row outside the kit still writes one of the tables above, 0x006765A0 (`CCreatureDef::CCreatureDef`, which builds a `CCreatureStatsDef` with a one-slot table 0x012321AC); rows that write the base tables 0x01230BA0, 0x01230BCC and 0x01230CBC with one slot come with the kits of their own classes. The assignments 0x0045D729 and 0x004E5C89 and the Transfer functions 0x0045D923 and 0x004E5D08 still have a local model of their class.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing

- Queue subject: `land: definition constructors and deleting destructors write whole class tables, 102 rows (C_DEFTAB_2F)`
- Body: `The constructors of these definition classes are the compiler's own. The unit of Alloc already expands each of them on the shared headers and writes the right class table, so the constructor row includes that unit now, in place of a small local class. Eight more classes (CTargetingDef, CMaterialDef, CTrapDef, CClockDef, CChestDef, CFlammableDef, CTavernGameCardBaseDef and NUISystem::CUIMiscThingsDef) stand on the shared headers with constructor and deleting destructor; CClockDef gets a shared header.`
