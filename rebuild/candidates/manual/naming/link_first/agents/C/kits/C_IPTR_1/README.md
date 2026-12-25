# C_IPTR_1: Rows that wrote their own CIntelligentPointer take the shared one, first part: rows with a wrong class table

Account C link-first kit, from A's list of wrong class tables (group IPTR). No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

77 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 0 edited, 2 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_IPTR_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006C7C30 | `void CPersistContext_TransferableComponent<CIntelligentPointer<CThing>>::TransferOut(CP...` | `void CPersistContext_TransferableComponent<CIntelligentPointer<CThing>>::TransferOut(CPersistContext &, CCharString &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006C9B30 | `void CPersistContext_TransferableComponent<CIntelligentPointer<CThing>>::TransferIn(CPe...` | `void CPersistContext_TransferableComponent<CIntelligentPointer<CThing>>::TransferIn(CPersistContext &, CStringParser &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007A74A0 | `void CTCBattleCharge::CleanUpEffects(void)` | `void CTCBattleCharge::CleanUpEffects(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007CA670 | `void CTCHeroReceiveItems::PrepareToShowItems(C3DVector const &)` | `void CTCHeroReceiveItems::PrepareToShowItems(C3DVector const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00922FC0 | `bool CAIStateGroup_ServeFood::WalkTo(C3DVector, C3DVector, C3DVector)` | `bool CAIStateGroup_ServeFood::WalkTo(C3DVector, CRightHandedSet)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00944470 | `CAIFilter_ShouldStillBeWorkingInWarehouse::CAIFilter_ShouldStillBeWorkingInWarehouse(CI...` | `CAIFilter_ShouldStillBeWorkingInWarehouse::CAIFilter_ShouldStillBeWorkingInWarehouse(CIntelligentPointer<CVillageTaskCarryCrate>, CIntelligentPointer<CThingAICreature>...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004BA4E0 | `void std::list<CIntelligentPointer<CThing>>::push_back(CIntelligentPointer<CThing> const &)` | 0x006D50C0 |
| 0x00659EFC | `void CTCVillage::RemoveThingFromTask(CIntelligentPointer<CVillageTaskBase>, CThing const &)` | 0x00940240 |
| 0x006604EB | `void std::list<CIntelligentPointer<CThingAICreature>>::push_back(CIntelligentPointer<CThingAICreature> const &)` | 0x006D50C0 |
| 0x01231C4C | `const CIntelligentPointer<CThingPlayerCreature>::`vftable'` | 0x00929B10, 0x00931010, 0x00933310 |
| 0x01237F1C | `const CIntelligentPointer<CThing const>::`vftable'` | 0x00852750 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x006D50C0 |
| 0x0123E7E0 | `const CIntelligentPointer<CThingAICreature>::`vftable'` | 0x006D50C0, 0x0090CA60, 0x00944470 |
| 0x0125A858 | `const CIntelligentPointer<CThingObject>::`vftable'` | 0x009236C0, 0x0093AE80, 0x00966930 |
| 0x0125A8A4 | `const CIntelligentPointer<CVillageTaskBase>::`vftable'` | 0x00940240 |
| 0x0127B4D8 | `const CIntelligentPointer<CThingGameObject>::`vftable'` | 0x009183A0 |
| 0x0128B0A0 | `const CIntelligentPointer<CVillageTaskPickCrops>::`vftable'` | 0x00940240 |
| 0x0128B0B0 | `const CIntelligentPointer<CVillageTaskCarryCrate>::`vftable'` | 0x00944470 |

**Not a plain rename.** These rows wrote a class of their own in place of CIntelligentPointer<T>, or a template of the same name for another item type. Fable.exe's class table of CIntelligentPointer<T> has one function, the deleting destructor. The rows' objects held it with a function too many (a made-up one in front, for most rows), under a name that Fable.exe does not have, or with a deleting destructor that is not Fable.exe's. The rows include engine/CIntelligentPointer.h now, with the item type that the class table in Fable.exe has (RTTI name of the table that the row's own function stores).

**Tables, before and after.** 16 tables, each read in Fable.exe up to the next word that is no code address.

| Table | Class | Slots in Fable.exe | Rows whose object has it right now and had not at HEAD | Name or state at HEAD |
|---|---|---|---|---|
| 0x0122D644 | `CPersistContext_TransferableComponentGenericType` | 2 | 0x006C9A10 | wrong or short |
| 0x01231C4C | `?$CIntelligentPointer@VCThingPlayerCreature@@` | 1 | 0x00487C20 0x00487CF0 0x0048A210 0x00929B10 0x00931010 0x00933310 | wrong or short, `CIntelligentPointerHero`, `CIntelligentPointerPlayer`, `CIntelligentPointerPlayerCreature` |
| 0x01237F1C | `?$CIntelligentPointer@$$CBVCThing@@` | 1 | 0x00691FE0 0x00748570 0x0082C370 0x00852750 0x00860950 0x0091E750 0x009357F0 0x00937DA0 0x00959A60 0x0095E260 0x0095E900 | wrong or short, `CIntelligentPointer_CThingConst` |
| 0x01238C6C | `?$CIntelligentPointer@VCThing@@` | 1 | 0x005EDC00 0x006A32B0 0x006C0F70 0x006D50C0 0x006E4900 0x007229D0 0x00799000 0x00799790 0x007A00E0 0x007A6F00 0x007A7BF0 0x007A9B70 0x007B01C0 0x007B66C0 0x007B6790 0x007C6AA0 0x007CA9E0 0x007CCB00 0x007EE270 0x007F11D0 0x008073D0 0x0080DE90 0x0080E2F0 0x0080FAD0 0x008EFF40 0x009498B0 0x0094CB40 | wrong or short, not under this address |
| 0x0123E7D8 | `?$CIntelligentPointer@VCThingCreatureBase@@` | 1 | 0x006AC140 0x006F15E0 0x007C6940 0x007DF4B0 0x008AF780 0x008AFC40 0x0095A2C0 0x00970AB0 | wrong or short |
| 0x0123E7E0 | `?$CIntelligentPointer@VCThingAICreature@@` | 1 | 0x006C5460 0x006D50C0 0x0090CA60 0x00944470 0x009490D0 0x009498B0 0x0094A840 | wrong or short, `CIntelligentPointerAICreature`, `CIntelligentPointerGossip`, not under this address |
| 0x01244344 | `?$CIntelligentPointer@VCThingBuilding@@` | 1 | 0x00948060 0x009498B0 | wrong or short |
| 0x0125A858 | `?$CIntelligentPointer@VCThingObject@@` | 1 | 0x007BA1D0 0x007BA8C0 0x007CA670 0x007CA9E0 0x007CAB30 0x009236C0 0x0093AE80 0x00948060 0x009490D0 0x009498B0 0x0094CB40 0x00966930 | wrong or short, `CIntelligentPointerObject`, `CIntelligentPointerThingObject` |
| 0x0125A894 | `?$CIntelligentPointer@$$CBVCThingTrackNode@@` | 1 | 0x00860950 | wrong or short |
| 0x0125A8A4 | `?$CIntelligentPointer@VCVillageTaskBase@@` | 1 | 0x00940240 | `CIntelligentPointerTask` |
| 0x0125E9D0 | `?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@` | 2 | 0x006C9A10 | wrong or short |
| 0x01264BAC | `?$CIntelligentPointer@$$CBVCThingAICreature@@` | 1 | 0x008126B0 | wrong or short |
| 0x0127B4D8 | `?$CIntelligentPointer@VCThingGameObject@@` | 1 | 0x009183A0 | `CIntelligentPointerGameObject` |
| 0x0128B0A0 | `?$CIntelligentPointer@VCVillageTaskPickCrops@@` | 1 | 0x00940240 | not under this address |
| 0x0128B0B0 | `?$CIntelligentPointer@VCVillageTaskCarryCrate@@` | 1 | 0x00944470 | `CIntelligentPointerCrate` |
| 0x0128FFD4 | `CIsRunnableModuleCarryingProjectileWeapon@NCreatureAI` | 2 | 0x0091EB60 0x0095E260 0x00979D80 | wrong or short |

**Local classes replaced by the shared header.**

| Row | Local classes at HEAD that are gone |
|---|---|
| 0x00487C20 | CBaseIntelligentPointer CIntelligentPointer |
| 0x00487CF0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0048A210 | CBaseIntelligentPointer CIntelligentPointer |
| 0x005EDC00 | CBaseIntelligentPointer CIntelligentPointer |
| 0x00691FE0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x006A32B0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x006AC140 | CBaseIntelligentPointer CIntelligentPointer CThing CThingPlayerCreature |
| 0x006C0F70 | CBaseIntelligentPointer CCharString CIntelligentPointer |
| 0x006C5460 | CBaseIntelligentPointer CIntelligentPointer |
| 0x006C7C30 | CBaseIntelligentPointer CIntelligentPointer CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType |
| 0x006C9A10 | CBaseIntelligentPointer CIntelligentPointer CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType |
| 0x006C9B30 | CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType |
| 0x006D50C0 | CAICreaturePointerList CBaseIntelligentPointer CIntelligentPointer CIntelligentPointerAICreature CThingPointerList |
| 0x006DF7C0 | CCreatureAction_ShowTrophy |
| 0x006E4900 | CBaseIntelligentPointer CIntelligentPointer |
| 0x006F15E0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007229D0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x00748570 | CBaseIntelligentPointer CIntelligentPointer |
| 0x00799000 | CBaseIntelligentPointer CIntelligentPointer |
| 0x00799790 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007A00E0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007A6F00 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007A7BF0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007A9B70 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007B01C0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007B66C0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007B6790 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007BA1D0 | CBaseIntelligentPointer CIntelligentPointer CThingObject |
| 0x007BA8C0 | CBaseIntelligentPointer CIntelligentPointer CThingObject |
| 0x007C6940 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007C6AA0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007CA670 | CBaseIntelligentPointer CIntelligentPointer CTCBase |
| 0x007CA9E0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007CAB30 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007CCB00 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007DF4B0 | CBaseIntelligentPointer CCharString CIntelligentPointer |
| 0x007EE270 | CBaseIntelligentPointer CIntelligentPointer |
| 0x007F11D0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x008073D0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0080DE90 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0080E2F0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0080FAD0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x008126B0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0082C370 | CBaseIntelligentPointer CIntelligentPointer |
| 0x00852750 | CIntelligentPointer_CThing CIntelligentPointer_CThingConst |
| 0x00860950 | CBaseIntelligentPointer CIntelligentPointer |
| 0x008AF780 | CBaseIntelligentPointer CIntelligentPointer CThingCreatureBase CThingPlayerCreature |
| 0x008AFC40 | CBaseIntelligentPointer CIntelligentPointer CThingCreatureBase CThingPlayerCreature |
| 0x008EFF40 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0090CA60 | CIntelligentPointerGossip CIntelligentPointerThing CThing |
| 0x009183A0 | CIntelligentPointerGameObject CIntelligentPointerThing |
| 0x0091E750 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0091EB60 | CIsRunnableModule CIsRunnableModuleCarryingProjectileWeapon |
| 0x009236C0 | CIntelligentPointerThingObject |
| 0x00929B10 | CIntelligentPointerPlayerCreature |
| 0x00931010 | CIntelligentPointerPlayer |
| 0x00933310 | CIntelligentPointerHero |
| 0x009357F0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x00937DA0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0093AE80 | CIntelligentPointerThing CIntelligentPointerThingObject |
| 0x00940240 | CIntelligentPointerTask CIntelligentPointerThing |
| 0x00944470 | CIntelligentPointerCrate CIntelligentPointerThing |
| 0x00948060 | CBaseIntelligentPointer CIntelligentPointer CThingCreatureBase |
| 0x009490D0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x009498B0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0094A840 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0094CB40 | CBaseIntelligentPointer CIntelligentPointer |
| 0x00959A60 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0095A2C0 | CBaseIntelligentPointer CIntelligentPointer |
| 0x0095E260 | CBaseIntelligentPointer CIntelligentPointer CIsRunnableModule CIsRunnableModuleCarryingProjectileWeapon CThing pair |
| 0x0095E900 | CBaseIntelligentPointer CIntelligentPointer |
| 0x00966930 | CIntelligentPointerObject |
| 0x00970AB0 | CBaseIntelligentPointer CIntelligentPointer CThing pair |
| 0x00979D80 | CIsRunnableModule CIsRunnableModuleCarryingProjectileWeapon |

**Renamed homes.** All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00944470 | `??0CAIFilter_ShouldStillBeWorkingInWarehouse@@QAE@UCIntelligentPointerCrate@@UCIntelligentPointerThing@@PAVCTCVillage@@@Z` | `??0CAIFilter_ShouldStillBeWorkingInWarehouse@@QAE@V?$CIntelligentPointer@VCVillageTaskCarryCrate@@@@V?$CIntelligentPointer@VCThingAICreature@@@@PBVCTCVillage@@@Z` |
| 0x007CA670 | `?PrepareToShowItems@CTCHeroReceiveItems@@QAEXABVC3DVector@@@Z` | `?PrepareToShowItems@CTCHeroReceiveItems@@AAEXABVC3DVector@@@Z` |
| 0x006C7C30 | `?TransferOut@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@UAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` |
| 0x006C9B30 | `?TransferIn@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@UAEXAAVCPersistContext@@AAVCStringParser@@@Z` | `?TransferIn@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` |
| 0x00922FC0 | `?WalkTo@CAIStateGroup_ServeFood@@QAE_NVC3DVector@@00@Z` | `?WalkTo@CAIStateGroup_ServeFood@@IAE_NVC3DVector@@VCRightHandedSet@@@Z` |
| 0x007A74A0 | `?CleanUpEffects@CTCBattleCharge@@QAEXXZ` | `?CleanUpEffects@CTCBattleCharge@@AAEXXZ` |

Four rows join for these names: 0x006C7C30 and 0x006C9B30 are the two functions of the table 0x0125E9D0 that 0x006C9A10 writes, 0x00922FC0 is called by 0x009236C0, 0x007A74A0 by 0x007A7BF0. The parameters of CAIStateGroup_ServeFood::WalkTo (0x00922FC0) are a C3DVector and a CRightHandedSet by value in both PDBs; the row had three vectors, and the last one is the `Forward` member of the set.

**The deleting destructor of 0x006DF7C0.** Its file made CCreatureAction_ShowTrophy's deleting destructor through a class and a copy of its own, which left two used copies that differ from Fable.exe (the deleting destructor of CBaseIntelligentPointer, home 0x00A01C50, and the copy constructor of CCreatureAction_ShowTrophy, home 0x006DFB90). It includes the file of the constructor 0x006DF730 now, whose object writes the class table 0x0125F7B4 and makes this function; it has no code of its own any more.

**VT_GONE.tsv.** 0x006DF7C0 does not write the tables of CBaseIntelligentPointer and CCreatureActionBase any more; the landed rows 0x00A01C50 and 0x00693EF0 write them whole. 0x009236C0 writes the table of CIntelligentPointer<CThingObject> under its real name in place of a made-up one.

**Homes that go from strong to pick-any** (HOME_CHANGE.tsv, both on A's list). 0x007229D0 is the copy constructor of CTCSmokeGenerator::CGenerationPos. Both PDBs mark it as made by the compiler, Fable.exe never calls it, and __uninitialized_copy 0x00722B70 of the same file has it expanded. The row wrote it by hand, with its own copies of CBaseIntelligentPointer and CIntelligentPointer. Now the compiler makes it from the shared pointer class.

0x006691C0, CThingCreatureBase::ClearAttackedByCreature, joins the kit for this only: its body stands in the class now (a switch that engine/CThingCreatureBase.h already has), and an unused function in its file makes the compiler write it out of line (`Fidelity: scaffolding, not retail`). Row 0x006AC140, CThingPlayerCreature::ResetThingReactions, had the same steps written out on a class of its own. Fable.exe expands the function there (0x006AC184), FableWin.exe calls it there by name (0x01DF7D1A), and the two functions are in two source files: thing_creature_base.obj and thing_player_creature.obj in both PDBs.

**A used copy cured on the way.** 0x0080E2F0 (std::remove_if in the source file of CTCDExplosion) writes its own copy of __find_if, home 0x0080E060. At HEAD that copy has 224 bytes, because the predicate's operator() was only declared. It has now the body of the landed home inside the class, and the two `auto_inline` pragmas around the template are gone. The copy has the 291 bytes of Fable.exe. The compiler also writes the operator() out of line; nothing refers to that copy.

**New header.** engine/CIntelligentPointer_SizeDeletingDtor.h (2 rows: 0x00860950 0x00940240). Fable.exe has the deleting destructor of some CIntelligentPointer<T> as size-mode code (28 bytes), while the function of the row is speed-mode code. The header gives the compiler-written function that mode for one item type, in the way that three switches of engine/CIntelligentPointer.h already do for other types. It is scaffolding, and its first lines say so.

**New header.** engine/NCreatureAI_CIsRunnableModuleBase.h (0x0091EB60, 0x0095E260, 0x00979D80): CIsRunnableModuleBase and CIsRunnableModuleCarryingProjectileWeapon after the class records of Ego_r.pdb and FableWin.pdb. The three rows had a class of their own with one virtual function under a made-up name (IsRunnable), so their table 0x0128FFD4 had one slot. In Fable.exe it has two: IsSatisfied 0x00982890 and SetAsRun 0x0091E920, both landed under these names. The base is `__declspec(novtable)`, as the local classes were: in Fable.exe its expanded constructor stores no class table. 0x0091EB60 and 0x00979D80 joined the kit for this table only. One more place in Fable.exe stores the table: 0x0091E942, in the function at 0x0091E930 (25 bytes). It is the constructor of CIsRunnableModuleCarryingProjectileWeapon, written out of line in the object of CAIStateGroup_CreatureRangedCombat2 and called by nothing. It is not landed and is no row of this kit. The compiler writes the same 25 bytes, with this table, into the object of 0x0091EB60 now.

**Tests.** No test changes. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00487C20, 0x00487CF0, 0x0048A210, 0x005EDC00, 0x00691FE0, 0x006A32B0, 0x006AC140, 0x006C0F70, 0x006C5460, 0x006C9A10, 0x006D50C0, 0x006DF7C0, 0x006E4900, 0x006F15E0, 0x007229D0, 0x00748570, 0x00799000, 0x00799790, 0x007A00E0, 0x007A6F00, 0x007A7BF0, 0x007A9B70, 0x007B01C0, 0x007B66C0, 0x007B6790, 0x007BA1D0, 0x007BA8C0, 0x007C6940, 0x007C6AA0, 0x007CA670, 0x007CA9E0, 0x007CAB30, 0x007CCB00, 0x007DF4B0, 0x007EE270, 0x007F11D0, 0x008073D0, 0x0080DE90, 0x0080E2F0, 0x0080FAD0, 0x008126B0, 0x0082C370, 0x00852750, 0x00860950, 0x008AF780, 0x008AFC40, 0x008EFF40, 0x0090CA60, 0x009183A0, 0x0091E750, 0x0091EB60, 0x009236C0, 0x00929B10, 0x00931010, 0x00933310, 0x009357F0, 0x00937DA0, 0x0093AE80, 0x00940240, 0x00944470, 0x00948060, 0x009490D0, 0x009498B0, 0x0094A840, 0x0094CB40, 0x00959A60, 0x0095A2C0, 0x0095E260, 0x0095E900, 0x00966930, 0x00970AB0, 0x00979D80.
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x006AC140: `?GetAllLeafThings@CThingSearchTools@@QAEXABVCThingFilter_None@@AAUCThingList@@@Z` (home 0x006AE830, 115 bytes)
  - 0x0090CA60: `?FindMostRecentMessage_0090dee0@CMessageEventManager@@QAEPAVCMessageEvent@@ABV?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@UCMessageEventF` (home 0x0090DEE0, 19 bytes)
  - 0x0091E750: `??$GetEvent@VCEventChildHurtGoToMother@NEntityEvents@@VCIsEventOfType@2@@CTCEntityEvents@@QBE_NPAPAVCEventChildHurtGoToMother@NEntityEvents@` (home 0x00915760, 34 bytes)

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004BA4E0: 0x004B1590, 0x004B4AA0, 0x004B4C50, 0x007EA0E0; 0x01231C4C: 0x00487B80, 0x00902233, 0x0094EF90, 0x009612F0, 0x009614A0; 0x01237F1C: 32 rows; 0x01238C6C: 93 rows; 0x0123E7E0: 13 rows; 0x0125A858: 0x007B85F0, 0x007EB2D0, 0x007EB420, 0x008D5480, 0x009406E0, 0x00967A20; 0x0127B4D8: 0x008BE820; 0x0128B0A0: 0x00940180.
- The rows of the same group whose tables are right (only the local class is not) are in C_IPTR_2.
- Eight homes of the kit, whose names do not change here, are called by another name in landed rows outside it, as at HEAD: 0x00487C20 (by 0x00487EF0), 0x00487CF0 (by 0x00487EF0, 0x0089F4A0 and 0x0048A070), 0x006A32B0 (0x006A3D30), 0x006F15E0 (0x006F2B30), 0x007CA9E0 (0x0074EE90), 0x0080E2F0 (0x0080D750), 0x0090CA60 (0x0090E590) and 0x009498B0 (0x0094CA80). The homes 0x00487C20, 0x00487CF0 and 0x007CA9E0 have old names there; both PDBs have the class CPlayer for the first two and vector<pair<long, CCharString> > for the parameter of the third. They wait for a name kit.
- 0x0065EE66, 0x00666090, 0x00835C20 and 0x0090151A hold wrong tables of their own classes and are in the kits of those.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 77.
- Behaviour tests (`logs/kit_tests.log`): 77 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 77 rows pass, 0 stop.
- Call targets (step 4c): C_IPTR_1: 1346 references, 0 BAD, 0 BAD VALUE, 20 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_IPTR_1: 77 rows read, 56 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 77 row objects, 0 clashes; 26 new self names, 22 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_IPTR_1 renamed homes 27 call sites 39 groups to look at 3 (read by hand: 0x00487EF0 calls 0x00487C20 by its PDB name and the home keeps its old one, see section 3; 0x0080D750 calls 0x0080E2F0 with the other file hash of the unnamed namespace, as at HEAD; the call of 0x008EFF40 at 0x008F0275 is in a function behind 0x008F01B0 that has no row).
- Local classes (`local_models.py`): 77 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 773 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x006691C0, 0x007229D0, go from strong to pick-any: 2 with the reason in HOME_CHANGE.tsv (0x006691C0, 0x007229D0).
- Full gate, all steps, on this stage: GATES_PASS on 3de5bed995 (`logs/land_check.log`).

## Landing

- Queue subject: land: 16 class tables of CIntelligentPointer under their real names, 77 rows
- Body: These rows had a pointer class of their own, so their objects held the class table of CIntelligentPointer<T> under a name that Fable.exe does not have. They take the shared class with the right item type now. No function changes.
