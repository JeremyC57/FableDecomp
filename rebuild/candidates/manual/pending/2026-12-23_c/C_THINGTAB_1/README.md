# C_THINGTAB_1: buildings, holy sites, markers and physical switches write their whole class tables, 14 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

14 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 5 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_THINGTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x005299A0 | `void * CThingBuilding::ScalarDeletingDestructor(unsigned int)` | `void * CThingBuilding::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00529AB0 | `void * CThingHolySite_scalar_deleting_destructor(CThingHolySite *, int, unsigned int)` | `void * CThingHolySite::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00529C20 | `void CThingMarker::ModifyHealth(int, int)` | `void CThingMarker::ModifyHealth(float, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00529C30 | `void * CThingMarker::ScalarDeletingDestructor(unsigned int)` | `void * CThingMarker::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00529CA0 | `void * CThingPhysicalSwitch_scalar_deleting_destructor(CThingPhysicalSwitch *, int, uns...` | `void * CThingPhysicalSwitch::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0082D1D0 | `bool CThingBuilding::GetHighlightInfo_slot34(SThingHighlightInfo *)` | `bool CThingBuilding::DrawGetThingDisplayInformation(CThingDrawInformation *) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00449910 | `CPlayer const & CPlayerManager::GetPlayer(long) const` | 0x0082D1D0 |
| 0x004C73B0 | `void CThing::operator delete(void *)` | 0x005299A0, 0x00529AB0, 0x00529C30, 0x00529CA0 |
| 0x00529AD0 | `CThingHolySite::~CThingHolySite(void)` | 0x00529AB0 |
| 0x00838A00 | `CThingGameObject::~CThingGameObject(void)` | 0x00529C30 |

**Not a plain rename.** The class tables of `CThingGameObject` (0x01244F7C), `CThingBuilding` (0x0124509C), `CThingHolySite` (0x012452DC), `CThingMarker` (0x01245524) and `CThingPhysicalSwitch` (0x01245644) have 71 slots in Fable.exe. The objects of these rows wrote one to five. Four deleting destructors and two functions in the tables had made-up names or parameters. A call through a missing slot would read the bytes behind the table. The kit has 14 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 11 rows |
| 0x01244F7C | `CThingGameObject` | 71 | 1 to 5 | 1, 2, 3 | 71 | 0 | 12 rows |
| 0x0124509C | `CThingBuilding` | 71 | 4 | 3 | 71 | 0 | 0x005299A0 0x0052AC10 |
| 0x012452DC | `CThingHolySite` | 71 | 1 | 1 | 71 | 0 | 0x00529AB0 0x00529AD0 0x0052AC90 |
| 0x01245524 | `CThingMarker` | 71 | 5 | 3 | 71 | 0 | 0x00529C20 0x00529C30 0x0052AD00 0x0083D460 |
| 0x01245644 | `CThingPhysicalSwitch` | 71 | 1, 4 | 1, 3 | 71 | 0 | 0x00529CA0 0x0052AD50 0x0083D6D0 |

**Renamed homes.** 6 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x005299A0 | `?ScalarDeletingDestructor@CThingBuilding@@QAEPAXI@Z` | `??_GCThingBuilding@@UAEPAXI@Z` |
| 0x00529AB0 | `?CThingHolySite_scalar_deleting_destructor@@YIPAXPAVCThingHolySite@@HI@Z` | `??_GCThingHolySite@@UAEPAXI@Z` |
| 0x00529C20 | `?ModifyHealth@CThingMarker@@QAEXHH@Z` | `?ModifyHealth@CThingMarker@@UAEXM_N@Z` |
| 0x00529C30 | `?ScalarDeletingDestructor@CThingMarker@@QAEPAXI@Z` | `??_GCThingMarker@@UAEPAXI@Z` |
| 0x00529CA0 | `?CThingPhysicalSwitch_scalar_deleting_destructor@@YIPAXPAVCThingPhysicalSwitch@@HI@Z` | `??_GCThingPhysicalSwitch@@UAEPAXI@Z` |
| 0x0082D1D0 | `?GetHighlightInfo_slot34@CThingBuilding@@QAE_NPAUSThingHighlightInfo@@@Z` | `?DrawGetThingDisplayInformation@CThingBuilding@@UBE_NPAVCThingDrawInformation@@@Z` |

**Deleting destructors.** 4 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x005299A0 0x00529AB0 0x00529C30 0x00529CA0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x005299A0 | CThingBuilding CThingGameObject | none |
| 0x00529AD0 | CThingGameObject CThingHolySite | none |
| 0x00529C20 | CThingMarker | none |
| 0x00529C30 | CThingMarker | none |
| 0x00529CA0 | CThingPhysicalSwitch | none |
| 0x0052AC10 | CThingBuilding CThingGameObject CThingPhysical | none |
| 0x0052AC90 | CClass CDefPointer CThing CThingGameObject CThingHolySite CThingPhysical | none |
| 0x0052AD50 | CThingGameObject CThingPhysical CThingPhysicalSwitch | none |
| 0x0082D1D0 | CDefPointeeBase CDefPointer CInitBaseClass CPlayer CPlayerDef CPlayerManager CRGBColour CThing CThingBuilding CThingPhysical SThingHighlightInfo | none |
| 0x00838A00 | CClass CThing CThingGameObject CThingManager CThingPhysical | none |
| 0x0083D6D0 | CCharString CThingGameObject CThingPhysicalSwitch | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CThingBuilding.h | FABLE_RETAIL_CTHINGBUILDING_CTOR | the constructor in the class | 0x0052AC10 0x0082D1D0 |
| engine/CThingBuilding.h | FABLE_RETAIL_CTHINGBUILDING_OVERRIDES | the overrides of the class table 0x0124509C | 0x0052AC10 0x0082D1D0 |
| engine/CThingHolySite.h | FABLE_RETAIL_CTHINGHOLYSITE_CTOR | the constructor in the class | 0x0052AC90 |
| engine/CThingHolySite.h | FABLE_RETAIL_CTHINGHOLYSITE_OVERRIDES | the override of slot 36 of the class table 0x012452DC | 0x0052AC90 |
| engine/CThingManager.h | FABLE_RETAIL_CTHINGMANAGER_REMOVEFROMGAMEOBJECTLIST | declares `RemoveFromGameObjectList` (both PDBs) | 0x00838A00 |
| engine/CThingMarker.h | FABLE_RETAIL_CTHINGMARKER_OVERRIDES | the overrides of the class table 0x01245524, `ModifyHealth` with its empty body | 0x0052AD00 0x0083D460 |
| engine/CThingPhysicalSwitch.h | FABLE_RETAIL_CTHINGPHYSICALSWITCH_CTOR | the constructor in the class | 0x0052AD50 |
| engine/CThingPhysicalSwitch.h | FABLE_RETAIL_CTHINGPHYSICALSWITCH_OVERRIDES | the overrides of the class table 0x01245644 and the written destructor | 0x0052AD50 0x0083D6D0 |

**Six rows change from local classes to the shared headers (not a plain rename).** 0x0052AC10, 0x0052AC90 and 0x0052AD50, the `Alloc` functions of `CThingBuilding`, `CThingHolySite` and `CThingPhysicalSwitch`, had their own copies of `CThing`, `CThingPhysical`, `CThingGameObject` and the class. 0x00838A00 `~CThingGameObject` and 0x0083D6D0 `~CThingPhysicalSwitch` had their own bases, and 0x0082D1D0 its own colour, player and definition classes. All use engine/CThing.h and the header of the class now. 0x0052AD00 and 0x0083D460 (`CThingMarker`) stood on the shared headers already and only set more switches.

**The constructors stand in the class.** `CThingBuilding()`, `CThingHolySite()` and `CThingPhysicalSwitch()` are written functions in both PDBs, public, and FableWin.pdb has them in thing_manager.obj beside `Alloc`, not in the source file of the class. Fable.exe has no copy of them; `Alloc` expands them.

**The destructors.** `~CThingGameObject` and `~CThingPhysicalSwitch` are written in both PDBs and are declared. `~CThingBuilding`, `~CThingMarker` and `~CThingHolySite` are marked as compiler-generated in both, and the headers do not declare them. 0x00529AD0 `~CThingHolySite` is therefore a thin row of 0x0052AC90.

**0x00529C20 `CThingMarker::ModifyHealth(float, bool)`** had two `int` parameters. Both PDBs have the function in thing_manager.obj beside the deleting destructor of the class, not in thing_marker.obj, so its body stands in the class. Both PDBs mark the function as written. In FableWin.pdb its debug body is longer (213 bytes); that the body is empty in the release build is read from Fable.exe (`ret 8`). It is a thin row of 0x0052AD00.

**0x0082D1D0 is slot 34 of the building table, `CThingBuilding::DrawGetThingDisplayInformation(CThingDrawInformation*) const`.** Its row called it `GetHighlightInfo_slot34` with a made-up record. The slot is read from the table in Fable.exe; Ego_r.pdb's class record has the function at +0x90, two slots later. Both PDBs have the name, and the record is `CThingDrawInformation`: `RelativeSize`, `BarPercentage`, `Colour` and `BarOn`.

**The deleting destructor beside a destructor.** The files of 0x00838A00 and 0x0083D6D0 also write the class table and so the deleting destructor. `#pragma auto_inline(off)` round the destructor keeps that copy a call of the destructor, as 0x005298C0 and 0x00529CA0 are in Fable.exe. In 0x00838A00 the destructor of `CIntelligentPointer<CThing>` is written out as an inline specialization, so that the pragma does not turn the expanded member destructor into a call.

**Later.** The tables of the creatures (0x0125AC0C, 0x0127293C, 0x012457FC and 0x01272B04) follow in a kit of their own.

**Tests.** The test of 0x00529CA0 changes: it declared the made-up free function. It links the object of the row now, takes the deleting destructor out of slot 0 of the class table and checks the same as before: the destructor runs once, the delete only when bit 0 is set, and the address comes back. Every row's test was run with the new text and passes.

**Comments.** The rows that change have new head comments; notes on the local class copies are gone.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0052AC10, 0x0052AC90, 0x0052AD00, 0x0052AD50, 0x00838A00, 0x0083D460, 0x0083D6D0.
- Slot names against the homes: all 1717 slots of the 8 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 14 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00449910: 0x00449D20, 0x006A9D10, 0x0083C690; 0x004C73B0: 0x0052ABF0, 0x0066A6F0, 0x008359C0, 0x00836680.
Nothing of this kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 14.
- Behaviour tests (`logs/kit_tests.log`): 14 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 14 rows pass, 0 stop.
- Call targets (step 4c): C_THINGTAB_1: 58 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_THINGTAB_1: 14 rows read, 2 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 14 row objects, 0 clashes; 10 new self names, 3 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_THINGTAB_1 renamed homes 10 call sites 18 groups to look at 0
- Local classes (`local_models.py`): 14 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 184 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 5 homes, 0x005299A0, 0x00529AB0, 0x00529C20, 0x00529C30, 0x00529CA0, go from strong to pick-any: 4 deleting destructors, 1 with the reason in HOME_CHANGE.tsv (0x00529C20).
- Full gate, all steps, on this stage: GATES_PASS on 6d932f4639 (`logs/land_check.log`).

## Landing

- Queue subject: land: buildings, holy sites, markers and physical switches write their whole class tables, 14 rows
- Body: The factories of four thing classes, the destructors of CThingGameObject and CThingPhysicalSwitch and CThingMarker::Create had local copies of the thing classes, so their objects wrote class tables of one to five slots where Fable.exe has 71. They stand on the shared headers now, and every slot has the name of the PDBs.
