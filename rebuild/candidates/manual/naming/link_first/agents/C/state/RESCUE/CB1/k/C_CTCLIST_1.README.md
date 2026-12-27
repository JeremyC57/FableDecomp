# C_CTCLIST_1: components that own a list of things, with their class tables

Account C link-first kit, @@NALL@@ rows: 34 edited, one new (0x004E1B46) and @@NJOIN@@ that join without a change (0x004E141B and 0x004E183A include the file of an edited constructor).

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
- **The map of CTCCreatureGroup.** 0x004E4082, 0x004DD487 and 0x004DBB6D are the constructors of `map<unsigned __int64, CGroupMemberData>`, of its tree and of the base of the tree. 0x0057988C is the destructor of the tree of `map<CCharString, unsigned long>` (CTCInventoryExperience::TutorialSoundHandles).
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

## A copy that differs and is not used

0x008039A0 has copies of `~CDefPointer<CTargetingDef const>` (home 0x004D9947), `~CDefPointer<CDefClassBase>` (home 0x0048550C) and of the two `Release` functions (homes 0x004D6954 and 0x00485033) that are not equal to their homes. @@COPYUSE@@ Its sister row 0x00802D10 has the same copies at HEAD.

## Names

Every class name and member name stands in Ego_r.pdb and FableWin.pdb letter for letter. The constructor of the map 0x004E4082 and the constructor of the list 0x004E1B46 stand in FableWin.pdb alone, so they are one-PDB names (rule of 2026-11-30, "One pdb, use the name but note that it is one"). Six names are descriptive and stand in DESCRIPTIVE.tsv: the list bases, the tree and its base are functions of STLport, which no PDB lists.

## Tests

- 0x004B8920, 0x004DB72D, 0x004DBB6D, 0x004DD487, 0x004E4082, 0x00512870 and 0x0057988C had tests on local copies of the function. They run the row's own code now and check the same: an empty list or tree, one node that is its own neighbour, nothing written behind the object; for 0x0057988C that the tree is emptied once, while its header node still stands.
- 0x004E74F8 runs the row's own constructor and destructor: the list first, then the two carry slots, then the base, with the offsets of the members.
- 0x004E3401 links the row's own object, as before. The stand-in is the constructor of the list base now, because the row has the constructor of the list itself.
- 0x004E1B46 is new. It makes the same list from the shared headers, because the row's own file would bring the whole class table of CTCDExplosiveTrail.
- 0x004E1261, 0x004E2763, 0x004E74DC, 0x0075FC40 and 0x008039A0 change only names: those that this kit retires, or those of another class. All other tests are as at HEAD.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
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

- 0x004E407D and 0x004E4D7E have no name yet. Each is a 5-byte jump to 0x004E34EC without a caller: the destructors of the CArray and of the CVectorMap of this pair. The order of the functions tells which is which; they come with the kit of missing rows.

## Landing

- Queue subject: land: components that own a list of things, with their class tables, @@NALL@@ rows
- Body: @@NALL@@ rows, one of them new. The list, tree and map constructors have their STLport names, the components come from shared headers, the functions made by the compiler are left to it, and the class tables equal Fable.exe slot for slot.
