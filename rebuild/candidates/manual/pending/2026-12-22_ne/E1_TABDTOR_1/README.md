# E1_TABDTOR_1: class models whose class table and deleting destructor are retail's

Built at 70cc95cc39 with `respell_batch.py prep / build --headers` (edits: `logs/edits.patch`). No function byte changes. Two shared headers get one opt-in each: engine/CTCHeroCentre.h (FABLE_RETAIL_CTCHEROCENTRE_UNIT) and engine/CTCFlammable.h (FABLE_RETAIL_CTCFLAMMABLE_UNIT); nothing else in them changes.

**Problem.** These rows store a class table, so their object also holds that table and the class's deleting destructor. The local class models left out the destructor or most virtual functions. The deleting destructor then called the destructor of the base class (often ~CTCBase), and most slots of the table named the base's functions: a program linked from these objects would destroy the object without its own members.

**A. Fifty-four rows declare their class completely.** The virtual functions come from the class's record in FableWin.pdb (one PDB), the destructor stands where retail has one. The table below shows for each row what the deleting destructor called at HEAD, what it calls now and what retail calls.

**B. Twelve of them build CCombatActionBase actions** (nine Clone functions and the constructors 0x008E8C50, 0x00957210, 0x009572A0). They use engine/CCombatActionBase.h and engine/CCreatureActionBase.h with their existing opt-ins, the set of the landed 0x00956960 plus the switches for the class's own virtual functions, in place of local base classes. All slots of their tables carry retail's names now. At HEAD 0x008CC650 and 0x008CC6A0 also held a 5-byte copy of ~CCombatActionBase (0x0062E900, 123 bytes in retail); it is gone.

**C. Two implicit destructors, four rows with a new name.** ~CTCHeroCentre 0x0077EE70 (was `??1CTCHeroCentre@@QAE@XZ`), its deleting destructor 0x0077EE50 (was a free function), ~CTCFlammable 0x00781CE0 (was `??1CEngineInternalPrimitiveMeshBase_00781ce0@@QAE@XZ`) and its deleting destructor 0x00781CC0 (was a free function) are thin rows (Option S) on the constructors 0x0077D470 and 0x00780820. The four conditions of the 2026-12-19 rule:
1. PDB flag: `tpi_flags.py` marks ~CTCHeroCentre and ~CTCFlammable as compiler-generated in Ego_r.pdb and in FableWin.pdb.
2. Retail bytes: neither stores a vftable; each destroys the members and ends in ~CTCBase 0x00686830.
3. Match: the implicit forms are equal to retail, the deleting destructors too.
4. Name: both names stand in both PDBs; slot 0 of the vftables 0x0126AF94 and 0x0126B1A4 is 0x0077EE50 and 0x00781CC0, which call 0x0077EE70 and 0x00781CE0.
Nobody else in the landed sources used the four old names. The CTCHeroCentre opt-in declares the class's own enum EGUIMode (GUI_MODE_NONE 0, GUI_MODE_TRAINING 1), as in the PDBs.

**Class tables.** All 58 objects give GATE2 OK. Ten more rows of the same list (0x004D63FB, 0x004E5C2F, 0x0073AF00, 0x007B7BC0, 0x007EEBE0, 0x008B8190, 0x008EC850, 0x008F5740, 0x00925D90, 0x00925E40) are not in this kit: one to three slots of their tables hold landed functions whose own names are doubtful, and the gate takes no table that is only less wrong. They follow when those names are right.
The tables name 110 virtual functions by their PDB name that no landed row defines under that spelling yet. At HEAD those slots named the base class's function, which is another function.

**No used copy differs from its home** (owner decision 2026-12-23 21:41). Four rows also hold the deleting destructor of a pointer class, and at HEAD it had another form than its home: 0x008E8C50, 0x00957210, 0x009572A0 (home 0x004D6915, compiled for size; cured with the switch FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 that engine/CIntelligentPointer.h already has) and 0x004DE700 (home 0x0048A4F0, compiled for speed; two one-line specializations before the size pragma). All four copies are equal to their homes now.

## Per row
| row | class table | deleting destructor (slot 0) | it called at HEAD | it calls now | retail calls | bytes of the deleting destructor |
|---|---|---|---|---|---|---|
| 0x00457DA9 | CSpecialAbilitiesSummonSpellDef 0x01234674 | 0x00457DE7 | `CParentDefClassBase::~CParentDefClassBase` | `CSpecialAbilitiesSummonSpellDef::~CSpecialAbilitiesSummonSpellDef` | 0x00457E03 | equal |
| 0x004D483F | CTCSwitchableNavigation 0x0123C02C | 0x004D486F | `CTCBase::~CTCBase` | `CTCSwitchableNavigation::~CTCSwitchableNavigation` | 0x007876D0 | equal |
| 0x004DA8F7 | CTCTargeted 0x0123F024 | 0x004DBF3A | `CTCBase::~CTCBase` | `CTCTargeted::~CTCTargeted` | 0x004DBF56 | equal |
| 0x004DA939 | CTCActionUseBase 0x0123F09C | 0x004DBF76 | `CTCBase::~CTCBase` | `CTCActionUseBase::~CTCActionUseBase` | 0x004DA967 | equal |
| 0x004DAEE9 | CTCVillageMember 0x0124007C | 0x004DC63D | `CTCBase::~CTCBase` | `CTCVillageMember::~CTCVillageMember` | 0x004DC659 | equal |
| 0x004DB050 | CTCExpression 0x012401F4 | 0x004DC7AC | `CTCBase::~CTCBase` | `CTCExpression::~CTCExpression` | 0x004DC7C8 | equal |
| 0x004DB0CA | CTCInterestingToVillagers 0x012402F4 | 0x004DC8FA | `CTCBase::~CTCBase` | `CTCInterestingToVillagers::~CTCInterestingToVillagers` | 0x004DC916 | equal |
| 0x004DB207 | CTCDecapitation 0x01240534 | 0x004DCBB2 | `CTCBase::~CTCBase` | `CTCDecapitation::~CTCDecapitation` | 0x004DCBCE | equal |
| 0x004DB2B5 | CTCResurrectionItem 0x01240744 | 0x004DCCB6 | `CTCBase::~CTCBase` | `CTCResurrectionItem::~CTCResurrectionItem` | 0x004DCCD2 | equal |
| 0x004DB399 | CTCDRumble 0x012408BC | 0x004DCDE1 | `CTCBase::~CTCBase` | `CTCDRumble::~CTCDRumble` | 0x004DCDFD | equal |
| 0x004DB3DB | CTCDiceGame 0x0124093C | 0x004DB417 | `CTCBase::~CTCBase` | `CTCDiceGame::~CTCDiceGame` | 0x004D607C | equal |
| 0x004DB543 | CTCHasName 0x01240AA4 | 0x004DCF32 | `CTCBase::~CTCBase` | `CTCHasName::~CTCHasName` | 0x004DCF4E | equal |
| 0x004DE700 | CTCCreatureItemLevitationNymph 0x012415F4 | 0x004E09A1 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x004DE700 | ?$CIntelligentPointer@$$CBVCThing@@@ 0x01237F1C | 0x0048A4F0 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x004DE7FD | CTCParticleAttacher 0x0124176C | 0x004E0BDA | `CTCBase::~CTCBase` | `CTCParticleAttacher::~CTCParticleAttacher` | 0x004E0BF6 | equal |
| 0x004E0AAB | CTCGatherPointBase 0x012421E4 | 0x004E28D5 | `CTCBase::~CTCBase` | `CTCGatherPointBase::~CTCGatherPointBase` | 0x004E0AE8 | equal |
| 0x004E7513 | CTCBoastingPodium 0x0124346C | 0x004E755C | `CTCBase::~CTCBase` | `CTCBoastingPodium::~CTCBoastingPodium` | 0x004E7578 | equal |
| 0x004E75D9 | CTCHitLocations 0x012434E4 | 0x004E7E63 | `CTCBase::~CTCBase` | `CTCHitLocations::~CTCHitLocations` | 0x004E7E7F | equal |
| 0x006CF040 | CTCWife 0x0125ED5C | 0x006D4730 | `CTCBase::~CTCBase` | `CTCWife::~CTCWife` | 0x006CF1D0 | equal |
| 0x00735540 | CTCCombat 0x0126724C | 0x00739D20 | `CTCBase::~CTCBase` | `CTCCombat::~CTCCombat` | 0x00735340 | equal |
| 0x00746820 | CTCBed 0x01268964 | 0x00746CE0 | `CTCBase::~CTCBase` | `CTCBed::~CTCBed` | 0x00746D00 | equal |
| 0x00757640 | CTCWound 0x012698B4 | 0x00759550 | `CTCBase::~CTCBase` | `CTCWound::~CTCWound` | 0x00757680 | equal |
| 0x00771DB0 | CTCHeroPodium 0x0126A89C | 0x00771F10 | `CTCBase::~CTCBase` | `CTCHeroPodium::~CTCHeroPodium` | 0x00771F30 | equal |
| 0x0077D470 | CTCHeroCentre 0x0126AF94 | 0x0077EE50 | `CTCBase::~CTCBase` | `CTCHeroCentre::~CTCHeroCentre` | 0x0077EE70 | equal |
| 0x00780820 | CTCFlammable 0x0126B1A4 | 0x00781CC0 | `CTCBase::~CTCBase` | `CTCFlammable::~CTCFlammable` | 0x00781CE0 | equal |
| 0x00789BB0 | CTCHeroRangedAttacks 0x0126BAF4 | 0x0078AFA0 | `CTCBase::~CTCBase` | `CTCHeroRangedAttacks::~CTCHeroRangedAttacks` | 0x0078AFC0 | equal |
| 0x007A71B0 | CTCBattleCharge 0x0126CBFC | 0x007A9800 | `CTCBase::~CTCBase` | `CTCBattleCharge::~CTCBattleCharge` | 0x007A73F0 | equal |
| 0x007A71B0 | ?$CIntelligentPointer@VCThing@@@ 0x01238C6C | 0x004A9710 | `-` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x007ABB80 | CTCAIScratchpad 0x0126D07C | 0x007ADA80 | `CTCBase::~CTCBase` | `CTCAIScratchpad::~CTCAIScratchpad` | 0x007ADAA0 | equal |
| 0x007B8710 | CTCTavernTable 0x0126DBB4 | 0x007B9D10 | `CTCBase::~CTCBase` | `CTCTavernTable::~CTCTavernTable` | 0x007B9D30 | equal |
| 0x007E08E0 | CTCHeroSpecialMovement 0x0126FE3C | 0x007E0B00 | `CTCBase::~CTCBase` | `CTCHeroSpecialMovement::~CTCHeroSpecialMovement` | 0x007E0B20 | equal |
| 0x007E3020 | CTCCameraCollision 0x01270394 | 0x007E3350 | `CTCBase::~CTCBase` | `CTCCameraCollision::~CTCCameraCollision` | 0x007E3370 | equal |
| 0x007E3C70 | CTCWillResponse 0x01270534 | 0x007E48C0 | `CTCBase::~CTCBase` | `CTCWillResponse::~CTCWillResponse` | 0x007E48E0 | equal |
| 0x007E4A50 | CTCCreditsUI 0x012705AC | 0x007E4C50 | `CTCBase::~CTCBase` | `CTCCreditsUI::~CTCCreditsUI` | 0x007E4C70 | equal |
| 0x008435B0 | CCreatureAction_UseLamp 0x0127486C | 0x0084B300 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x008435B0 | ?$CIntelligentPointer@VCThing@@@ 0x01238C6C | 0x004A9710 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x00843610 | CCreatureAction_UseWallMount 0x0127498C | 0x0084B330 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x00843610 | ?$CIntelligentPointer@VCThing@@@ 0x01238C6C | 0x004A9710 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x008BE290 | CCreatureAction_CastWillForceSpell 0x0127B50C | 0x008BDD00 | `CCreatureActionBase::~CCreatureActionBase` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008BE790 | CCreatureAction_CastWillRaiseDeadSpell 0x0127D41C | 0x008BDFC0 | `CCreatureActionBase::~CCreatureActionBase` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008BE9C0 | CCreatureAction_CastWillFireballSpell 0x0127DF4C | 0x008BE0D0 | `CCreatureActionBase::~CCreatureActionBase` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008BEAB0 | CCreatureAction_TeleportOut 0x0127E344 | 0x008BE130 | `CCreatureActionBase::~CCreatureActionBase` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008C5DC0 | CCreatureAction_ScorpionCharge 0x01281024 | 0x008C5C90 | `CCreatureActionBase::~CCreatureActionBase` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008CC650 | CCreatureAction_UnsheatheWeapons 0x0127B1B4 | 0x008B8820 | `CBaseClass::~CBaseClass` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008CC650 | CCreatureAction_SummonerUnsheatheStrike 0x012834C4 | 0x008CC4C0 | `CBaseClass::~CBaseClass` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008CC6A0 | CCreatureAction_SheatheWeapons 0x01282CEC | 0x008CC3F0 | `CBaseClass::~CBaseClass` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008CC6A0 | CCreatureAction_SummonerSheatheWeapon 0x0128360C | 0x008CC4E0 | `CBaseClass::~CBaseClass` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008CFB70 | CCreatureAction_TentacleStrikeLoop 0x01284EF4 | 0x008CFAE0 | `CCreatureActionBase::~CCreatureActionBase` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |
| 0x008E8C50 | CCreatureAction_BriarRoseInvulnerableTeleport 0x01287A4C | 0x008E8D00 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x008E8C50 | ?$CIntelligentPointer@VCThingCreatureBase@@@ 0x0123E7D8 | 0x004D6915 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x00910C30 | CCreatureAction_DeclarePlayerACriminal 0x0128F624 | 0x00910C90 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x00910C30 | ?$CIntelligentPointer@VCThingPlayerCreature@@@ 0x01231C4C | 0x0044AA60 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x00922F50 | CCreatureAction_AddFoodToTable 0x012901B4 | 0x00923B90 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x00923BE0 | CCreatureAction_PutDownThingAtTable 0x01273C4C | 0x0084ABE0 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x00923BE0 | CCreatureAction_AddFoodToTable 0x012901B4 | 0x00923B90 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x00947BE0 | CCreatureAction_PutDownTankard 0x01292E9C | 0x0094B380 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x0094B6D0 | CCreatureAction_PutDownThingAtTable 0x01273C4C | 0x0084ABE0 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x0094B6D0 | CCreatureAction_PutDownTankard 0x01292E9C | 0x0094B380 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x00957210 | CCreatureAction_BriarRoseIntoInvulnerable 0x01294B8C | 0x00957340 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x00957210 | ?$CIntelligentPointer@VCThingCreatureBase@@@ 0x0123E7D8 | 0x004D6915 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x009572A0 | CCreatureAction_BriarRoseForcePush 0x01294CD4 | 0x00957370 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x009572A0 | ?$CIntelligentPointer@VCThingCreatureBase@@@ 0x0123E7D8 | 0x004D6915 | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | `CBaseIntelligentPointer::~CBaseIntelligentPointer` | 0x00A01C10 | equal |
| 0x00968100 | CCreatureAction_PutDownThingAtTable 0x01273C4C | 0x0084ABE0 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x00968100 | CCreatureAction_PutDownJug 0x012964DC | 0x00968070 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x0096C820 | CCreatureAction_StopEatingAtTable 0x01296DCC | 0x0096D4B0 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x0096D500 | CCreatureAction_PutDownThingAtTable 0x01273C4C | 0x0084ABE0 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x0096D500 | CCreatureAction_StopEatingAtTable 0x01296DCC | 0x0096D4B0 | `CBaseClass::~CBaseClass` | `CCreatureActionBase::~CCreatureActionBase` | 0x00693EF0 | equal |
| 0x00977690 | CCreatureAction_JackFloatUp 0x01297F54 | 0x009774C0 | `CCreatureActionBase::~CCreatureActionBase` | `CCombatActionBase::~CCombatActionBase` | 0x0062E900 | equal |

**Checks.** built and checked at 70cc95cc39 (E1_TYPED_1 and E1_MODESTAND_1 are in it). Strict leaf and headers 58 of 58; pre-check passed, 5 naming moves of 5 expected; kit tests 58 of 58 (the tests are unchanged; those of the four renamed rows test a model of the function, not the row's object); class tables 58 of 58 GATE2 OK; call targets 226 references, 0 bad, 2 through stand-in names; pick-any copies: 0 differ from their home, 0 unbooked that stop, 49 class-made deleting destructors booked at slot 0 of their table (NOHOME_BOOK.tsv); clashes 0; new names: no other landed object defines one; orphans 0; ship.sh dry run rc 0. Home change: the four rows of part C go from strong to pick-any (compiler-made functions). The full gate and the link were not run.

## Landing
- Queue subject: `land: class models with their own destructor and virtual functions, ~CTCHeroCentre and ~CTCFlammable (E1_TABDTOR_1)`
- Body: `Name-risk work, lists RS5 and RS2. The deleting destructors in these objects called the base class's destructor; they call the class's own now, as retail does. No function byte changes.`
