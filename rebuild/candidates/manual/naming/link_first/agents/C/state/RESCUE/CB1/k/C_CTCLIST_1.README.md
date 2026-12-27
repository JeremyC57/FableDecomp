# C_CTCLIST_1: components that own a list of things, with their class tables

Account C link-first kit, @@NALL@@ rows: 34 edited, one new (0x004E1B46) and three that join without a change (0x004E141B, 0x004E183A and 0x004E4029 include the file of an edited constructor). The build got these three on its --model list: their own text and names stay, but the classes behind them change, so each object is proved with its unchanged name (leafeq.py), not by a rename.

## What was wrong

- Seven constructors of components (CTCTargetingAI, CTCThingOwner, CTCParticleAttachmentTracker, CTCKraken, CTCAISummon, CTCCarrying, CTCVillage) build a `list<CIntelligentPointer<CThing> >`. Each had a local class for the list and for its allocator. The constructor of the list base stood under two stand-in names, one for each of its two instances.
- The functions of a map in CTCCreatureGroup had the names of texture code: 0x004E4082 was `CDisplayManager_CopyBackBufferToTexture`, 0x004DD487 `TextureFormat_Handler_14`, 0x004DBB6D `Alloc_48ByteStruct`.
- Four destructors belong to other classes than their rows said: 0x004E2763 (`CEngineInternalPrimitiveMeshBase_004e2763`), 0x004E3EE1, 0x004E74F8 (`_Dest_val_CSymbolInfo___`) and 0x0075FC40.
- Six deleting destructors were written by hand as functions of their own.

## What changes

- **Shared classes.** Five headers get opt-ins, all off by default, declarations only, no member moves:

| header | opt-in | what it adds |
|---|---|---|
| engine/CTCThingOwner.h | FABLE_RETAIL_VT_CTCTHINGOWNER | the constructor and the overrides of the class table 0x012412A4 |
| engine/CTCParticleAttachmentTracker.h | FABLE_RETAIL_VT_CTCPARTICLEATTACHMENTTRACKER | the same for 0x01241AB4 |
| engine/CTCCarrying.h | FABLE_RETAIL_VT_CTCCARRYING | the same for 0x012433F4 |
| engine/CTCTargetingSpirit.h | FABLE_RETAIL_VT_CTCTARGETINGSPIRIT | the same for 0x012419A4 |
| engine/CTCTargetingPlayer.h | FABLE_RETAIL_VT_CTCTARGETINGPLAYER | the same for 0x0124280C |
| engine/CTCTargetingPlayer.h | FABLE_RETAIL_CTCTARGETINGPLAYER_GETTARGETEDPOS | `GetTargetedPos`, slot 37 (0x00802420) |

  The size assertion of engine/CTCTargetingSpirit.h moves down by seven lines. It keeps its old line number (FABLE_STATIC_ASSERT_AT), so the text of the rows that include it does not change.
- **The list base.** 0x004B8920 is the constructor of `_List_base<CIntelligentPointer<CThing> >`, 0x00512870 the one for `CIntelligentPointer<CThingAICreature>` (CTCVillage), 0x004DB72D the one for `pair<CIntelligentPointer<CThing>, long>`. The constructors of the components call them.
- **The map of CTCCreatureGroup.** 0x004E4082, 0x004DD487 and 0x004DBB6D are the constructors of `map<unsigned __int64, CGroupMemberData>`, of its tree and of the base of the tree.
- **New row.** 0x004E1B46, 18 bytes: the constructor of `list<pair<CIntelligentPointer<CThing>, long> >`. Its one caller is CTCDExplosiveTrail::CTCDExplosiveTrail 0x004E3401, for the member ComponentTraps; it calls 0x004DB72D. HEAD had the name of the list's constructor at 0x004DB72D, the constructor of the base (TABLE_CHANGES.tsv).
- **CTCTargetingPlayer.** Slot 38 of its table, `vfunc_38`, is `IsTargetedThingInRange(unsigned long) const` (0x008039A0). Slot 37 (0x00802420) is a virtual `const` function now. 0x004D7A76 is the constructor `NPlayerTargeting::CTargetPoint::CTargetPoint()`. HEAD's name was `CTargetPoint::CTargetPoint()`, without the namespace. The function is pick-any now and the row is thin on its one caller 0x004E2250. Two source files of the game need its body: in Ego_r.pdb and FableWin.pdb the function and its caller stand in tc_register.obj, while CTCTargetingPlayer::UpdateTargetList 0x00804020, which has the body expanded twice (0x008043AB and 0x008044FB), stands in tc_targeting_player.obj. So the body stands in the class in the shared header engine/NPlayerTargeting.h. Both PDBs mark the constructor as written; the address is on the MAY list (home_change.py) as an inline function of a shared header.
- **Thin rows.** The compiler writes the deleting destructors and the four destructors below beside the class table, so these rows include the file of the constructor and have no code of their own.
- **0x004E7578** (CTCBoastingPodium::~CTCBoastingPodium) calls the destructor of `vector<pair<long, CIntelligentPointer<CThing> > >` at 0x004E34EC. Its text named that address `~CVectorMap`. Only the name of this call changes.

## Functions that the compiler made

The class records of Ego_r.pdb and FableWin.pdb mark these destructors compiler-generated. They are not declared, VC7.1 makes the whole body, and every one equals Fable.exe. They were strong and are pick-any now; each stands on the MAY list (home_change.py).

| address | function | record in Ego_r.pdb / FableWin.pdb |
|---|---|---|
| 0x004E2763 | CTCDHeroSuit::~CTCDHeroSuit | 0x2DBDD / 0x30614 |
| 0x004E3EE1 | CTCDExplosion::~CTCDExplosion | 0x315C4 / 0x34276 |
| 0x004E74F8 | CTCCarrying::~CTCCarrying | 0x22A29 / 0x249A7 |
| 0x0075FC40 | CTCCameraPointScriptedSpline::~CTCCameraPointScriptedSpline | 0x2D294 / 0x2FC75 |

## Copies of other functions in the objects

- **Cured with the size setting.** 0x004DEFA7 (CTCKraken), 0x004E2250 (CTCTargetingPlayer) and 0x008039A0 write the two members `Release` and `~CDefPointer` of `CDefPointer<...>` as specializations compiled for size, with the body of engine/CDefPointer.h, and set the option back at the end of the file. VC7.1 compiles the members of a class template with the setting at the end of the file. So the deleting destructor of `CIntelligentPointer<CThing>`, which the class tables of the first two files use, equals its home 0x004A9710 (at HEAD 0x004D7A76 had a differing one), and the copies of the CDefPointer members equal theirs (0x004D6B08 0x004D9AAF, 0x004D6954 0x004D9947, 0x00485033 0x0048550C). The text is marked as scaffolding, not retail.
- **One row is in the kit only for its copies.** 0x004D7A76 is a pick-any home now, and one landed file outside the kit held an unused copy of it that differs. 0x00804020 (CTCTargetingPlayer::UpdateTargetList) switches on `FABLE_RETAIL_TARGET_SIZE_OWNERS_PASS33`, which engine/NPlayerTargeting.h already had: CTargetPoint's constructor is compiled for size there, and the copies of 0x004D7A76, 0x004DBE58, 0x004DFBC6 and 0x004E1AAF equal their homes. The own function, 5587 bytes, equals Fable.exe as before, and its name does not change.
- **One copy differs and is not used.** 0x008039A0 has a copy of `CThing::PeekTC<const CTCCarrying>` (home 0x0059422B). Nothing in the object calls it: the row expands it, as Fable.exe does. The home calls the bitset test 0x00410DE0, the copy has it expanded. The owner's rule of 2026-12-23 allows a differing copy that is not used; it stands in DIFFCOPY_OK.txt. Home and copy did the same in all 60 runs of the emulator, and all 10 planted mistakes were found (logs/control). The cures that were tried stand at the end of this file.

## Names

Every name was searched in the raw bytes of the three PDB files. The names of the classes' own functions stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb letter for letter. The constructor of the map 0x004E4082 stands in FableWin.pdb and Ego_d.pdb. These two also have the constructor of the list 0x004E1B46, there without an argument (`list()`); STLport 4.6 writes it with the allocator as a default argument, so the name here has the argument. Five names are descriptive and stand in DESCRIPTIVE.tsv: the list bases, the tree and its base are functions of STLport, which no PDB lists.

## Tests

- 0x004B8920, 0x004DB72D, 0x004DBB6D, 0x004DD487, 0x004E4082 and 0x00512870 had tests on local copies of the function. They run the row's own code now and check the same: an empty list or tree, one node that is its own neighbour, nothing written behind the object.
- 0x004E74F8 runs the row's own constructor and destructor: the list first, then the two carry slots, then the base, with the offsets of the members.
- 0x004E3401 links the row's own object, as before. The stand-in is the constructor of the list base now, because the row has the constructor of the list itself.
- 0x004E1B46 is new. It makes the same list from the shared headers, because the row's own file would bring the whole class table of CTCDExplosiveTrail.
- 0x004E1261, 0x004E2763, 0x004E74DC, 0x0075FC40 and 0x008039A0 change only names: those that this kit retires, or those of another class. All other tests are as at HEAD.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Called functions with another name at home (calltgt.py, all rows, built objects).** 0 new. Four lines are as at HEAD, all in 0x00804020: two are the open work below; the bytes of the other two (`for_each` 0x008065C0 and the constructor of CGetBestTargetInDirection 0x008059F0) are equal, and their references were compared with Fable.exe: the first calls 0x00805A90, the predicate of the same class, the second reads 0x0129BA3C twice and calls 0x00A14440, as in Fable.exe.
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers (--headers).** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Open work

- 0x0057988C, the destructor of the tree of `map<CCharString, unsigned long>` (CTCInventoryExperience::TutorialSoundHandles), still has the name `~list_T_0057988c`. It was in this kit and left it: ~CBankFile 0x009CE180 has an unused copy of it, and that row needs three more bank rows and 0x00A62860. They come as a kit of their own.
- 0x004E407D and 0x004E4D7E have no name yet. Each is a 5-byte jump to 0x004E34EC without a caller: the destructors of the CArray and of the CVectorMap of this pair. The order of the functions tells which is which; they come with the kit of missing rows.
- 0x0066126B, the deleting destructor in the first slot of the table of CTCVillage, still has the name `CTCVillage_ScalarDeletingDestructor` in the landed files. The row is not in this kit; it stands in the list of deleting destructors to be named.

- 0x00804020 still uses four copies that differ from their homes, all as at HEAD: 0x006A7270, 0x008060C0, 0x00806CF0 and 0x008092D0. Two more, also as at HEAD, are found only by calltgt.py, because their homes have other names in the tables: `remove_copy_if` with the predicates of 0x0080A850 and of 0x00807B70 (the copies expand or call the predicates where the home does the opposite). The row is compiled with /d2inlT68, and both the row and its copies depend on that setting. Its unused copies of 0x00434740 and 0x0059422B differ too, as at HEAD.

## Landing

- Queue subject: land: components that own a list of things, with their class tables, @@NALL@@ rows
- Body: @@NALL@@ rows, one of them new. The list, tree and map constructors have their STLport names, the components come from shared headers, the functions made by the compiler are left to it, and the class tables equal Fable.exe slot for slot.
