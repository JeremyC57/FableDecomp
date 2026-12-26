SW='with switches of the shared headers'
SOURCE='orders 2 and 3 of the list of faulty class tables, group DEF; among them the classes whose constructors C_MAPCTOR_1 respelled, and three classes left over from the other kits of the group'
HEADERS='engine/CClockDef.h is new. engine/CChestDef.h gets one opt-in switch, `FABLE_RETAIL_CCHESTDEF_MEMBER_TYPES`, off by default. Five headers get one opt-in switch each, `FABLE_RETAIL_<CLASS>_IMPLICIT_CTOR`, off by default, under which the class declares no default constructor: engine/CTargetingDef.h, CMaterialDef.h, CFlammableDef.h, CTrapDef.h and CTavernGameCardBaseDef.h (there also without the declared copy constructor, which would keep the compiler from writing a default one; both PDBs flag it as compiler-generated too). The other rows use switches that are there.'
TITLE='the constructors of definition classes write their whole class tables, NROWS landed rows'
PROBLEM='The constructors of these definition classes were landed with small local classes that have one virtual function. Each such row wrote a class table with one slot in place of the 25 of Fable.exe, and its object can be the one from which the linker takes the table. Eight more definition classes had a table with one slot, with three wrong slots or with an unnamed deleting destructor, for the same reason or because the deleting destructor was landed under a made-up name.'
DIRECTION='No old name is in a PDB. The new names are written by the compiler for the class; the destructor of each class is virtual.'
SIGS='None.'
OPEN='The definition classes whose `Copy`, `Transfer` or `GetSizeofClass` still has a made-up name, and those whose `Alloc` calls the constructor, follow in the next kits of this group. The assignments 0x0045D729 and 0x004E5C89 and the Transfer functions 0x0045D923 and 0x004E5D08 still have a local model of their class.'
SUBJECT='definition constructors and deleting destructors write whole class tables, NROWS rows'
BODY="The constructors of these definition classes are the compiler's own. The unit of Alloc already expands each of them on the shared headers and writes the right class table, so the constructor row includes that unit now, in place of a small local class. Eight more classes (CTargetingDef, CMaterialDef, CTrapDef, CClockDef, CChestDef, CFlammableDef, CTavernGameCardBaseDef and NUISystem::CUIMiscThingsDef) stand on the shared headers with constructor and deleting destructor; CClockDef gets a shared header."
ITEMS=['''**Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'''**The constructor rows are thin rows on the unit of their `Alloc`** (Option S, owner ruling of 2026-11-24): it has no code of its own. Both PDBs mark the default constructor of each class as compiler-generated in the type records. The constructors of CChestDef and NUISystem::CUIMiscThingsDef, 0x004D33B0 and 0x004D50A0 are no such rows (see below); the header of the `Alloc` row states it (rule R1, owner, 2026-12-06), but for 0x0045974E and 0x004E3B6C, see below. `Alloc` is `return new CLASS;`, so VC7.1 writes the constructor, the deleting destructor and the class table there, all three on the shared header. The bytes of the constructor in that object are equal to Fable.exe, with every call.''',
'''**Fourteen deleting destructors take their PDB names** (`??_G` with the class of the table) and are thin rows on the same units.''',
'''**Two units do not state that record.** For 0x004E3B6C (`CTrollBattleDef`) the shared header declares no constructor, so VC7.1 writes it. For 0x0045974E (`CEngineThemeGroupDef`) the unit of 0x004629D2 has a class of its own with an inline constructor that is empty; the class table and the bytes are equal to Fable.exe.''',
'''**0x004D33B0 (`CKickableDef`) and 0x004D50A0 (`CCrateStackDef`) write their function themselves and are no thin rows.** The unit of their `Alloc` is compiled for size, which aligns a function to one byte; both constructors stand on a 16-byte boundary in Fable.exe and were landed with that alignment. The rows build the compiler's own constructor from the same shared header for speed; the 18 bytes are the same. An inline function that is never called and leaves no code names the class table first, so that the deleting destructor in the object keeps the form of its home. It is marked as scaffolding.''',
'''**The deleting destructors 0x0045470E, 0x004E4552, 0x004E5EEC, 0x004317B0, 0x004D8072, 0x004E2869 and 0x004E2DCB are thin rows** on the unit that writes the class table (Option S, owner ruling of 2026-11-24): they have no code of their own.''',
'''**engine/CClockDef.h is new**: base, members and virtual functions from the class record of both PDBs, offsets from Fable.exe (`Sound` at +0x28, `HandType` at +0x34, 0x38 bytes). All seven landed functions of the class use it, in place of seven local models.''',
'''**0x004304E0 and 0x004317D0**: the copy of `_M_erase` of `map<CCharString, long>` that these units write and use had 59 bytes in place of the 53 of its home 0x0043020A. The switch `FABLE_RETAIL_STLP_CHAR_LONG_ERASE_OWNER_PASS26` of stlport/fable_map.h, which other rows use already, compiles it for size as retail did. The differing unused copies of `clear` (0x0043027A) and of the destructor 0x004302CD are gone with it.''',
'''**0x004D3826 `CChestDef`**: the member at +0x30 is a `CCharString` in Ego_r.pdb; the header had a stand-in of the same size. With its type the compiler writes the constructor and the deleting destructor of Fable.exe by itself; one function in an unnamed namespace, never called and marked "scaffolding, not retail", makes it do so.''',
'''**0x00432C40 `NUISystem::CUIMiscThingsDef::Alloc` is a thin row on the unit of 0x004304E0.** That unit defines the factory already, because its `new` is what makes VC7.1 write the constructor and the class table. With a file of its own the function would be defined twice. Name and bytes stay.''',
]

ITEMS.append("""**The draft C_DEFTAB_10 is part of this kit.** Its 21 rows (0x004304E0, 0x004317B0, 0x004317D0, 0x00432C40, 0x004538CB, 0x0045470E, 0x00455CD1, 0x004D3826, 0x004D8072, 0x004E284B, 0x004E2869, 0x004E2DCB, 0x004E380E, 0x004E3828, 0x004E3E2A, 0x004E444B, 0x004E4450, 0x004E4477, 0x004E448D, 0x004E4552 and 0x004E5EEC) were to be a kit of their own; no kit of that name follows.""")

ITEMS.append("""**Default constructors in the compiler's own form (R1, owner, 2026-12-06).** Asked about the default constructors of the `Alloc` factories of the definition classes, the owner answered: "For the constructors you asked about, do them the way retail does if possible" (docs/HANDOFF.md, "R1 ruled"; EXTRA_RULES.md). Each class below has an `Alloc` factory, and Ego_r.pdb and FableWin.pdb both flag its default constructor as compiler-generated (tpi_flags.py). So none of the 69 has a written body in the kit:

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
""")
ITEMS.append("""**Five constructors were written out and strong at HEAD, although both PDBs flag them as compiler-generated:** 0x004538CB `CTargetingDef`, 0x00455CD1 `CMaterialDef`, 0x004E284B `CFlammableDef`, 0x004E3E2A `CTrapDef` and 0x004E1195 `CTavernGameCardBaseDef`. The class declares none now, the unit of `Alloc` (0x004546F5, 0x0045C2CA, 0x004E3DC3, 0x004E5CF2, 0x004E2DB2) writes it, and the constructor's row is a thin row of that unit. In Fable.exe all five `Alloc` functions jump to the constructor and none expands it; the compiled `Alloc` functions do the same. The five go from strong to pick-any (HOME_CHANGE.tsv, on the MAY list since 2026-12-26 02:36 UTC). 0x004E2DB2 also gets its PDB name `CTavernGameCardBaseDef::Alloc` and the shared header in place of a stand-in class; its landed caller 0x004EE23F binds that name already.""")

ITEMS.append("""**0x00434220 comes along.** It is a landed thin row that includes the file of 0x004340D0, which changes here. The kit does not edit it; its own function and its table are compared again like those of every row.""")

ITEMS.append("""**0x004E2DB2 takes its PDB name.** `CTavernGameCardBaseDef::Alloc` was landed as a free function `CTavernGameCardBaseDef_Alloc`. Ego_r.pdb and FableWin.pdb both hold `?Alloc@CTavernGameCardBaseDef@@SIPAVCDefClassBase@@XZ`, and the landed row 0x004EE23F refers to it by that name already.""")
