# C_OPENTAB_2: the definition classes, CPlayer and their containers from the shared headers

Account C link-first kit, @@NALL@@ rows: 65 edited and two that join without a change (0x0044BE30 includes the file of 0x00488020, 0x006B2AD0 that of 0x006B2A70). The build got the two on its --model list. Part two of three; C_OPENTAB_1 is part one.

**Order.** stlport/fable_containers.h stands on the text of C_HEROCOMBAT_1, which has landed.

## What was wrong

- The rows declared their classes in the file, 248 class definitions in all (counted in the sources of HEAD, nested ones included). The class tables in the objects had only the slots that a row needed, or free functions stood in for the members.
- 30 rows had a name that is not the function's: see "Names".

## What changes

- **Shared classes.** No row declares a class of its own any more, except three scaffolding classes: `Two` in 0x0044BC10, `CNamed` and `CDrawn` in 0x006B2A70. All 24 class tables in the objects have the length of Fable.exe and the right function in every slot, the pure slots included (tabchk.py; the list is under "Tables").
- **Definition classes.** Ten `Alloc` factories (CInterestingToVillagersDef, CCarriedReadableDef, CFireheartMinigameDef, CBossDef, CVillageDef, CShopDef, CMultiStaticMeshDef, CSoundAtmospheresDef, CHeroMorphDef, CObjectAugmentationsDef) stand as the static member of the class. The constructor, the destructor and the deleting destructor of these classes are the compiler's own by the class records of both PDBs. They are not declared, and the factory's file makes VC7.1 write them; their rows are thin.
- **Two headers are new:** engine/CMultiStaticMeshDef.h and engine/CSoundAtmospheresDef.h. Base and class table come from the RTTI of Fable.exe, members and offsets from Ego_r.pdb, with the 12-byte vector of Fable.exe. The old files of the same names under engine/_quarantine/, and engine/_quarantine/CHeroMorphDef.h, stay where they are. No row and no other header includes them, so they can go; CHeroMorphDef stands in engine/CTCHeroMorph.h.
- **These headers get opt-ins,** all off by default:

| header | opt-in | what it adds |
|---|---|---|
| engine/CCardPositionsDef.h | ..._IMPLICIT_CTOR, ..._IMPLICIT_DTOR | the constructor and the destructor are not declared: the compiler makes them (both PDBs) |
| engine/CCardPositionsDef.h | ..._COPY_FORCEINLINE | the bodies of the copy constructor and of the assignment. They are the compiler's own in retail; the written bodies are scaffolding, not retail (0x004EBDF1, 0x004EBE96) |
| engine/CCarriedReadableDef.h | ..._TYPED | the two strings under their type CDefString, and `Alloc` |
| engine/CFireheartMinigameDef.h | ..._TYPED | the two strings under their type CCharString, and `Alloc` |
| engine/CIDrawEnvironment.h | ..._BASE | the base CBaseClassNonCopyable; the four functions that both PDBs introduce in CEnvironment are left out |
| engine/CInterestingToVillagersDef.h, CObjectAugmentationsDef.h, CShopDef.h, CVillageDef.h | ..._IMPLICIT_MEMBERS | constructor, destructor and assignment are not declared: the compiler makes them (both PDBs) |
| engine/CPlayer.h | FABLE_RETAIL_CPLAYER_LIFETIME | the destructor 0x00488020; RespawnInfo and PHeroLogBook under their types |
| engine/CTCHeroMorph.h | FABLE_RETAIL_CHEROMORPHDEF_ALLOC | `CHeroMorphDef::Alloc` 0x004E4219 |
| stlport/fable_containers.h | FABLE_RETAIL_STLP_FILL_FORCEINLINE, FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE | `fill` and `__copy_backward` with the same bodies, forced inline: 0x00472C2A, 0x004EDFDC and 0x00632FF0 have both loops in place, and VC7.1 calls them without the opt-in |

- **One file for a class.** 37 rows include the file that makes VC7.1 write their function:

| file | thin rows |
|---|---|
| 0x00432180 CControlsDef::Alloc, a landed row, not in this kit | 0x004304A0 |
| 0x00472C2A `std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_fill_insert` | 0x004663AE |
| 0x004D4FCF `CInterestingToVillagersDef::CInterestingToVillagersDef()` | 0x004D89CA |
| 0x004D92B0 `CCarriedReadableDef::Alloc()` | 0x004D5ECA 0x004D92C6 |
| 0x004D94C8 CTCVolumeContainmentTrackerDef::Alloc, a landed row, not in this kit | 0x004D6320 |
| 0x004D982F `CFireheartMinigameDef::Alloc()` | 0x004D6638 0x004D9845 0x004D9861 |
| 0x004E0D4C `CBossDef::Alloc()` | 0x004DE8C2 0x004E0D62 0x004E0D7E |
| 0x004E213B `CVillageDef::Alloc()` | 0x004DFF04 0x004E2154 0x004E2170 |
| 0x004E26BC `CShopDef::Alloc()` | 0x004DD3C4 0x004DF92A 0x004E06C3 0x004E26D5 0x004E26F1 |
| 0x004E31FA `CMultiStaticMeshDef::Alloc()` | 0x004E1516 0x004E3210 |
| 0x004E32E3 `CSoundAtmospheresDef::Alloc()` | 0x004E1748 0x004E32F9 |
| 0x004E4219 `CHeroMorphDef::Alloc()` | 0x004E373B 0x004E422F 0x004E424B 0x004E78D4 0x004E793C |
| 0x004EC526 `CObjectAugmentationsDef::Alloc()` | 0x004DD2D7 0x004DD301 0x004DF8AD 0x004EB98F 0x004EBAB0 0x004EBBA3 0x004ECAE1 0x004ECAFD |

- **21 functions become pick-any** (HOME_CHANGE.tsv). The class records of Ego_r.pdb and FableWin.pdb mark all 21 as the compiler's own, so more than one object may hold them. "Nothing" means that no call, jump or stored address was found in Fable.exe.

| function | what refers to it |
|---|---|
| 0x0044BC10 `CPlayer::CPlayer()` | call 0x0044A1D0 in 0x0044A1A0 |
| 0x004663AE `CDialogueLayerDef::operator=` | calls 0x004662FE and 0x00466334 in 0x00466281, 0x00472C02 in 0x00472BDD, 0x00472CC0, 0x00472CD8 and 0x00472D39 in 0x00472C2A; jump at 0x0046656A |
| 0x004D5ECA `CCarriedReadableDef::CCarriedReadableDef()` | jump 0x004D92BE in 0x004D92B0 |
| 0x004D6320 `CTCVolumeContainmentTrackerDef::CTCVolumeContainmentTrackerDef()` | the four bytes of its address stand at 0x004C92DC, inside code; no call |
| 0x004D6638 `CFireheartMinigameDef::CFireheartMinigameDef()` | jump 0x004D983D in 0x004D982F |
| 0x004DE8C2 `CBossDef::CBossDef()` | jump 0x004E0D5A in 0x004E0D4C |
| 0x004DFF04 `CVillageDef::CVillageDef()` | jump 0x004E214C in 0x004E213B |
| 0x004E06C3 `CShopDef::CShopDef()` | jump 0x004E26CD in 0x004E26BC |
| 0x004E0D7E `CBossDef::~CBossDef()` | call 0x004E0D65 in 0x004E0D62 |
| 0x004E1516 `CMultiStaticMeshDef::CMultiStaticMeshDef()` | jump 0x004E3208 in 0x004E31FA |
| 0x004E1748 `CSoundAtmospheresDef::CSoundAtmospheresDef()` | jump 0x004E32F1 in 0x004E32E3 |
| 0x004E2170 `CVillageDef::~CVillageDef()` | call 0x004E2157 in 0x004E2154 |
| 0x004E26F1 `CShopDef::~CShopDef()` | call 0x004E26D8 in 0x004E26D5 |
| 0x004E373B `CHeroMorphDef::CHeroMorphDef()` | jump 0x004E4227 in 0x004E4219 |
| 0x004E424B `CHeroMorphDef::~CHeroMorphDef()` | call 0x004E4232 in 0x004E422F |
| 0x004E78D4 `CSkeletalMorphs::CSkeletalMorphs()` | call 0x004E78A0 in 0x004E788A |
| 0x004E793C `CParticleMorphs::CParticleMorphs()` | call 0x004E7908 in 0x004E78F2 |
| 0x004EBBA3 `CObjectAugmentationsDef::CObjectAugmentationsDef()` | jump 0x004EC537 in 0x004EC526 |
| 0x004ECAFD `CObjectAugmentationsDef::~CObjectAugmentationsDef()` | call 0x004ECAE4 in 0x004ECAE1 |
| 0x004F9D15 `CCardPositionsDef::CCardPositionsDef()` | call 0x004F9CBA in 0x004F9C07 |
| 0x006B2A70 `CIDrawEnvironment::CIDrawEnvironment()` | nothing |

- **0x004EB98F calls `clear()` under the full name of the tree.** The destructor of the tree in map<EObjectAugmentationType, CObjectAugmentationParticleSet> calls 0x004E8212 by the name that 0x004E8212 has in self_symbols.tsv, `?clear@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@…`. That comes from the class itself: the row is a thin row of 0x004EC526.
- **0x004D6320** stands at a multiple of 16 in Fable.exe and is compiled for size here, so its section goes from alignment 16 to 1. rebuild/oracles/size_stretch.tsv has its line.
- **Scaffolding.** The functions that make VC7.1 write a constructor, a deleting destructor or a copy with the right setting are never called and are marked "Fidelity: scaffolding, not retail": `MakeTwo` in 0x0044BC10, `CNamed` and `CDrawn` in 0x006B2A70, `DeleteCopy` in 0x004EBE96, `MakeOne` in 0x004F9D15, `FirstUse` and `ElementUse` in 0x00472C2A and 0x004EDFDC.
- **On top: the scaffolding `CNamed` and `CDrawn` in 0x006B2A70, which 0x006B2AD0 includes.** Fable.exe's deleting destructor 0x006B2AD0 calls `~CBaseClassNonCopyable` 0x0099A300 itself, at 0x006B2AD3. With `CDrawn` alone our copy called a separate `~CIDrawEnvironment`, which Fable.exe does not have, and --headers stopped the first build there. `CNamed` makes VC7.1 compile the deleting destructor for speed and expand the destructor in it; the call goes to 0x0099A300 now. `CDrawn` is marked `__declspec(novtable)`: it writes no class table of its own, which Fable.exe does not have either.
- **0x004E157C `CCarriedReadableDef::Copy`** writes the two copies out. The sister rows have `*this = *other`; for that line VC7.1 calls the compiler's operator= here, and Fable.exe has the copies in place.

## Names

- **30 names change.** At HEAD most of them were free functions or members of made-up classes:

| rows | now |
|---|---|
| 0x004D89B4 0x004D92B0 0x004D982F 0x004EC526 | the static member `Alloc` of the class |
| 0x004D89CA 0x004D92C6 0x004D9845 0x004E0D62 0x004E26D5 0x004E3210 0x004E32F9 0x004E422F 0x004EBE96 0x004ECAE1 | the deleting destructor of the class |
| 0x004D4FE6 0x004E0701 0x004EBBEC | the virtual member `GetSizeofClass` |
| 0x004DE916 | `CInterestingToVillagersDef::Transfer(CPersistContext&)`, virtual |
| 0x004E157C | `CCarriedReadableDef::Copy(const CDefClassBase*)`, virtual |
| 0x004E26F1 | `CShopDef::~CShopDef` |
| 0x00440D60 0x004EBE1A | the destructor and the copy constructor of `std::vector<C2DVector>` |
| 0x004DF8AD 0x004DF92A 0x004EBAB0 | the default constructors of three `std::map` types |
| 0x004DD2D7 0x004DD301 0x004DD3C4 0x004EB98F | the constructors of their trees, and the destructor of one |
| 0x004EBDF1 | `std::_Construct<CCardPositionsDef, CCardPositionsDef>` |

- **The deleting destructors in the class tables.** The homes of all ten are rows of this kit, and all ten get the right name (HOME_NAME lines of vtgate2.py).
- **Search.** Every name was searched in the raw bytes of the three PDB files. 50 of the 65 edited rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Seven stand in FableWin.pdb and Ego_d.pdb: 0x004D6320, 0x004DF8AD, 0x004DF92A, 0x004E78D4, 0x004E793C, 0x004EBAB0 and 0x006B2A70. 0x004EBDF1 stands in Ego_d.pdb only. The other seven are instances of STLport templates (0x00472C2A 0x004DD2D7 0x004DD301 0x004DD3C4 0x004EB98F 0x004EDFDC 0x00632FF0); the PDB builds use another STL. Four of them get a line in DESCRIPTIVE.tsv, because their spelling changes: 0x004DD2D7, 0x004DD301, 0x004DD3C4 and 0x004EB98F. The head of each row names the files that have its name.
- **0x004EBDF1 is called by its old name** in 0x004EBCA9, 0x004EBEDB and 0x004FA087, which are not in this kit. See "Open work".

## Tables

The class tables in the objects of the edited rows. "Slots" is the length in Fable.exe and in the object. The table goes with the class name through its RTTI.

| table | class | slots | rows |
|---|---|---|---|
| 0x01230BA0 | CDefPointeeBase | 10 | all rows of the kit that hold a class table, except 0x0044BC10 0x00488020 0x004EBDF1 0x004EBE96 0x004F9D15 0x006B2A70 |
| 0x01230BCC | CDefClassBase | 25 | 0x004304A0 0x0046644C |
| 0x01230CBC | CParentDefClassBase | 25 | 0x004304A0 |
| 0x01230E84 | CControlsDef | 25 | 0x004304A0 |
| 0x01231C4C | CIntelligentPointer<CThingPlayerCreature> | 1 | 0x0044BC10 |
| 0x01231CC4 | CPlayer | 2 | 0x0044BC10 0x00488020 |
| 0x01231D54 | CSubDefClassBase | 25 | 0x004663AE 0x00472C2A 0x004EDFDC |
| 0x0123543C | NSpeechGainManager::CDialogueLayerDef | 25 | 0x004663AE 0x00472C2A |
| 0x012354A4 | CResource | 10 | 0x0046644C |
| 0x012354D0 | CIVCountedPointeeBase | 2 | 0x0046644C |
| 0x0123C6D4 | CInterestingToVillagersDef | 25 | 0x004D4FCF 0x004D89CA |
| 0x0123DB94 | CCarriedReadableDef | 25 | 0x004D5ECA 0x004D92B0 0x004D92C6 |
| 0x0123E0C4 | CTCVolumeContainmentTrackerDef | 25 | 0x004D6320 |
| 0x0123E584 | CFireheartMinigameDef | 25 | 0x004D6638 0x004D982F 0x004D9845 0x004D9861 |
| 0x0124185C | CBossDef | 25 | 0x004DE8C2 0x004E0D4C 0x004E0D62 0x004E0D7E |
| 0x01241DDC | CVillageDef | 25 | 0x004DFF04 0x004E213B 0x004E2154 0x004E2170 |
| 0x01241F9C | CShopDef | 25 | 0x004DD3C4 0x004DF92A 0x004E06C3 0x004E26BC 0x004E26D5 0x004E26F1 |
| 0x0124265C | CMultiStaticMeshDef | 25 | 0x004E1516 0x004E31FA 0x004E3210 |
| 0x012427A4 | CSoundAtmospheresDef | 25 | 0x004E1748 0x004E32E3 0x004E32F9 |
| 0x01242BCC | CHeroMorphDef | 25 | 0x004E373B 0x004E4219 0x004E422F 0x004E424B 0x004E78D4 0x004E793C |
| 0x012438A4 | CMultiStaticMeshEntryDef | 25 | 0x004EDFDC |
| 0x01243974 | CObjectAugmentationsDef | 25 | 0x004DD2D7 0x004DD301 0x004DF8AD 0x004EB98F 0x004EBAB0 0x004EBBA3 0x004EC526 0x004ECAE1 0x004ECAFD |
| 0x012439DC | CCardPositionsDef | 25 | 0x004EBDF1 0x004EBE96 0x004F9D15 |
| 0x0125D4E4 | CIDrawEnvironment | 2 | 0x006B2A70 |

## Tests

- All tests are as at HEAD; the kit has no test file. Some of them have a model of the function themselves (0x004663AE, 0x004E78D4 and 0x004E793C among them) and so check a model, not the row's code.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers (--headers).** @@INCL@@
- **Call targets (step 4c).** @@CALLS@@
- **Things (ROWDATA).** @@ROWDATA@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIG@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Open work

- **0x004EBCA9, 0x004EBEDB and 0x004FA087** call 0x004EBDF1 as `_Construct` with one template argument. STLport 4.6 has two. The binding stays valid; the three get the right name when they are rows of a kit.
- **0x004F9DF8, 0x0067CC50 and 0x0067CDD0** are drafted on the shared headers and equal Fable.exe, but stay out. Their objects would hold unused copies that differ from the home: the deleting destructor of CCardPositionsDef (home 0x004EBE96, which calls the vector's destructor) for the first, `CDefClassBase::operator=` 0x00431F10 and the vector's destructor 0x00472033 for the two others. A declaration-only form of `fill` and of the overflow is the next thing to try.
- C_OPENTAB_3 takes the rest of the thing components (CTC classes) and more list bases.

## Landing

- Queue subject: land: the definition classes, CPlayer and their containers from the shared headers, @@NALL@@ rows
- Body: @@NALL@@ rows. 248 local class definitions are gone. Ten definition factories make their class table, constructor and destructors from the shared class; CPlayer's constructor and destructor stand on engine/CPlayer.h. 30 functions get their right names, and 21 that the compiler makes in retail become pick-any.
