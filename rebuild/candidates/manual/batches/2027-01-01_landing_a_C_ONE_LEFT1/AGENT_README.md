# C_ONE_LEFT1: 31 addresses that kept a second or a made-up name get their one name

First part of the leftovers after C_ONE_12. 47 rows, all proven by the builder (47). Every own function keeps its bytes and its call targets. In 12 rows only symbol names change in the object. No new row, no asm, no volatile. Three shared headers get one switch each, off by default. One row gets compiler flags (0x0041CFB2, below).

**On top: a real fault that this kit cures, and what needs reading**

- **0x00AF5430 `CParticleSystem::ClearDecal` did something else than Fable.exe in a helper that it uses.** Its copy of `std::__copy<CArray<long>*>` copied the three words of each array (74 bytes): two arrays then owned the same memory. Fable.exe has 66 bytes at 0x00AF72D0 and calls `vector<long>::operator=` for each array. The copy has the 66 bytes now (`FABLE_RETAIL_STLP_VECTOR_ASSIGN`), like the sister function 0x00AF5090, which was cured before.
  - Other objects at this head with the old form: 0x00AFCC30 0x00AFE910 0x00B03CA0 0x00B1F200. Nothing in them calls it. LEFT.tsv has the four. 0x00AFE9B0 has the right form at this head already.
- **0x00AB4690 called the wrong destructor.** The deleting destructor of CVertexShaderInput called ~CBaseClass; Fable.exe calls `??1CVertexShaderInput@@UAE@XZ` 0x00A5EB70. It is a thin row over the constructor 0x00AB3B10 now, which is written on engine/CVertexShaderInput.h. The class table that the constructor stores, 0x0129EA08, has one slot, 0x00AB4690 (the next dword is a float).
  - Two more landed objects write `??_GCVertexShaderInput@@`: 0x00A98760 and 0x00A987B0, 80 bytes with the destructor expanded, called by nothing (LEFT.tsv).
- **Seven homes go from strong to pick-any (HOME_CHANGE.tsv, all on the MAY list of home_change.py).** Each has one body, shared by the home and the rows that have it in place in Fable.exe; home and copies are equal.

| Home | Function | In retail (line records) | Bytes | In place in |
|---|---|---|---|---|
| 0x00406880 | `CUserProfileManager::GetDisplayModes` | **ordinary function** in retail, user_profile_manager.cpp 3450-3452; strong again when the rows of its file are one unit | 7 | 0x004093E0 0x00409B70 0x0040A7F0 0x0040C790 |
| 0x00698B20 | `CGameCameraManager::PlayCameraSoundThroughObservedThing` | **ordinary function** in retail, game_camera_manager.cpp 158-160; strong again when the rows of its file are one unit | 36 | 0x00698B50 |
| 0x0070C0D0 | `CAnimateThing::GetMeshBank` | **ordinary function** in retail, animate_thing.cpp 72-76; strong again when the rows of its file are one unit | 12 | 0x0070D940 0x0070E520 (not in the kit) |
| 0x00B7F0F0 | `CEngineWaterRenderer::SetupBackgroundShaderConstantsAndFog` | inline, engine_water_renderer_inline.hpp 588-615 | 693 | 0x00B76BC0 |
| 0x00AF7B00 | `CParticle::ClearAll` | inline, particle.hpp 159-162 | 55 | 0x00AF5090 |
| 0x00AF7C10 | `CDecal::~CDecal` | inline, decal.hpp 30 | 63 | 0x00AF5770 |
| 0x00AF7C50 | `CDecal::ClearAll` | inline, decal.hpp 117-120 | 37 | 0x00AF5430 |

- **The three ordinary functions have to be visible in their callers.** Without the body VC7.1 emits a call where Fable.exe has the code in place: 0x004093E0, 0x00409B70 and 0x0040C790 keep their sizes (841, 1105, 1284) with a call in them, 0x0040A7F0 has 2024 bytes instead of 1941; 0x00698B50 has 221 instead of 218; 0x0070D940 has 2395 as before with calls in it (618 bytes differ), 0x0070E520 has 281 instead of 290.
  - 0x00698B20 is a thin row over 0x00698B50. As two files, the function of the same name in the unnamed namespace (0x00698A30) had two names, and the two copies differed.
  - **engine/CGameCameraManager_PlayCameraSound.h is not used by this kit and by no other row.** Its body stands in the row of 0x00698B50. The header can be deleted.
- **0x00B7F0F0 and the two static locals.** One function, one pair of statics, so 0x00B76BC0 (RenderBackground, which has it in place) and 0x00B7F0F0 read the same two addresses. Ego_r.pdb names them: `colour` is 0x01437888 (CRGBFloatColour, set from the three floats of the background colour), `light_dot` is 0x01437898 (C4DVector, the constant behind it); `??_B..@56` 0x014378A8 is their guard word. HEAD had `lowEndColour` and `lowEndConstant`, once per function.
  - 0x00B76BC0 has 1965 bytes with FABLE_FORCEINLINE on the function and 1289 with plain `inline`.
- **Map constants.** 0x01272580 `PRISON_MINIMAP_CHANGE_Z` and 0x01272584 `HEADSMANS_HILL_MINIMAP_CHANGE_Y` are file statics of mini_map_display.obj in all three PDBs; they are file-scope `static const float` in the unit of 0x0082BE60 and 0x00829D20. They have no descriptive line. **The tracker cannot place them:** it finds `_PRISON_MINIMAP_CHANGE_Z` in none of its name sets (they hold public names only) and moves both from agree_descriptive to agree_unverified.
- **Constants that no PDB names** are plain numbers in the source now: 360 (0x01238020), 1/360 (0x01238E00), 2 pi (0x0128F608), pi (0x0128F604), -pi (0x012B1EB8), 51 (0x01253D40). The compiler's constant has the value of the dword at each address. The made-up names `g_DegreesPerTurn`, `g_TurnsPerDegree`, `g_TwoPi`, `g_mapEdgeZ`, `kPi`, `kTwoPi`, `kMinusPi` go.
  - 0x00B314E0 needs the three products apart: in one expression VC7.1 folds the constants (511 bytes, Fable.exe 535). The helper `DegreesToRadians` in the row does that. It exists expanded only and its name is ours (in no PDB).
- **0x0041CFB2 `GetTextBySymbol` takes the flags `/O2 /Oy /W3 /O1 /Oy-`** (CATALOG_EDITS.tsv), the same as 0x0041DB84, whose file it includes now: GetTextBySymbol is a static function of that file and ShowErrorMessage its only caller. Equal with these flags at the first build. For the builder the line stood in a local commit that held nothing else; build, strict step and 3d ran on it. Tests and pre-check ran on the real head.
- **0x00AF5430 and 0x00AF5090 as units.** 0x00AF5770 and 0x00AF56E0 had a stand-in body (22 and 19 bytes) under the names ClearDecal and ClearParticle. They are thin rows over the real functions now, and no object of the kit or of the full set outside it has such a stand-in. Four switches that the headers had already make the remaining copies equal to their homes: in 0x00AF5430 `_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE`, `_CENGINEPRIMITIVEHANDLE_DTOR`, `_CDECAL_GETPARENTHANDLE_FORCEINLINE` and `_CDECAL_CLEARPARENTHANDLE_ERASE`, in 0x00AF5090 `_CPARTICLE_CLEARPARENTHANDLE_ERASE`.
  - The list iterator in the two names is STLport's (`_List_iterator<..,_Nonconst_traits<..>>`), as in the landed callers. The PDB builds use another library, so their letters differ.
- **`GPSimulationManager` (0x01436E68):** the four rows of the kit were the last with `g_pEngineSimulationManager`. The builder keeps a table line for 0x00B80F90 and 0x00B80FE0; both are thin rows over 0x00B80AD0, and compiled at this head they use the PDB name. Their census entry is older than that change of the included file. logs/tabL1.py turns the line into a delete.
- **0x0089A6E0 `GetFurthestWithScriptName` takes CScriptThing from engine/CScriptThing.h** (FABLE_RETAIL_NSCRIPT, _IMPLICIT_COPY) and std::vector from stlport/fable_containers.h, with no inline control. HEAD had local classes for both and a force-inlined destructor. All 79 slots of the class table 0x01238C8C that the object writes carry the names of the header.
- **`LookFov` (0x0138CBA8) keeps a second name in one row outside the kit,** 0x0092AE70 `LookAtLeaderBoard`, the third function of the file with this static. LEFT.tsv.

**Table lines written by script (logs/tabL1.py):** 11 delete lines for bindings whose only holder was the HEAD object of a row of this kit (logs/stalebind.txt): `?g_pEngineSimulationManager@@3PAVCEngineSimulationManager...` 0x01436E68, `??4CArenaCreatureDefVector@@QAEAAU0@ABU0@@Z` 0x00F25F90, `?ShowErrorMessage@CManager@NUISystem@@QAEXJ@Z` 0x0041DB84, `??4CCountedPointer@@QAEAAU0@ABU0@@Z` 0x00704580, `_kMinusPi` 0x012B1EB8, `_kPi` 0x0128F604, `??$__uninitialized_copy@PBVCBlockInfo@CVertexGroupBlockOp...` 0x00ADA7E0, `?push_back@CThingPointerList@@QAEXABV?$CIntelligentPointe...` 0x004BA4E0, `?PeekPSimDefinition@CThingBuilding@@QBE?AV?$CDefPointer@U...` 0x0082D2D0, `?clear@?$CRetailList@V?$CIVCountedPointer@VCEnginePrimiti...` 0x00B836E0, `??1CScriptThingVector@@QAE@XZ` 0x008AC970.

**Five lines of RESIDUAL_OK.tsv are mine, not the builder's (logs/resid.py).** The builder answers the text search of step 3b for its own delete lines; the lines above came after it. The search hits 14 landed rows and 11 tests by `Class::member`. All 14 rows were compiled from this head, and no object holds one of the deleted spellings: 0x0041DB84, 0x012B1EB8, 0x0128F604, 0x004BA4E0 (tests only), 0x0082D2D0.

**Rows that left the part** (all in LEFT.tsv with the reason): 0x006B6560 and the name of 0x006B6180, 0x00CD27B4, 0x00CD2C1E, 0x0044A070, 0x007A3BC0.

**Shared headers, additions only, all off by default:** the builder read 323 includers; the text after preprocessing differs in 6 rows, all of them in the kit. No row lies deeper than the builder's three include levels (318 rows at any depth, 318 within three; logs/HEADERS_DEEP.txt).

- engine/CGameCameraManager.h `FABLE_RETAIL_CGAMECAMERAMANAGER_OBSERVEDTHINGSOUND`
- engine/CParticleSystem.h `FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLDECALS`
- engine/CDecal.h `FABLE_RETAIL_CDECAL_INLINE_DTOR`

**New inline controls, each between `#ifdef _MSC_VER` and `#endif` or through fable_compiler.h, with the sizes measured with and without**

| Row | Control | With / without |
|---|---|---|
| 0x005BB4E6 | `optimize("s")` at the head of the file | own function 180 / 197; `__uninitialized_copy` 31 / 38 |
| 0x0082BE60 (and its thin row 0x00829D20) | `optimize("s")` at the end of the file | own function unchanged; unused copy of `map<CCharString,long>::find` 20 / 21, home 0x0042BEF2 |
| 0x00698B50 | FABLE_FORCEINLINE on PlayCameraSoundThroughObservedThing | 218 / 221 |
| 0x00B76BC0 | FABLE_FORCEINLINE on SetupBackgroundShaderConstantsAndFog | 1965 / 1289 |

`__declspec(noinline)` on `CIsHouseLargerThan::operator()` in 0x005154C0, 0x00517500 and 0x0051ACF0 is from HEAD; the objects are the same without it.

## Basis of the names that no PDB holds letter by letter

| Address | Name | Basis |
|---|---|---|
| 0x00A8D8C0 | `std::__copy<CCountedPointer<CScopedMemoryHandle>*>` | STLport's template; its callers 0x00A8DB80 and 0x00A8DD10 are the constructor and the destructor of vector<CCountedPointer<CScopedMemoryHandle> > |
| 0x005BB4E6 | `vector<EClothingSuitPart>::_M_insert_overflow` | STLport's member; the caller, push_back 0x005BBA94, belongs to this vector |
| 0x005BA146 | `std::__uninitialized_copy<EClothingSuitPart*>` | named in descriptive_names.tsv already |
| 0x00ADA7E0 | `std::__uninitialized_copy<CBlockInfo*>` | the name that 0x00ADBD50 binds already; `reserve` copies its own, not constant, range |
| 0x00B836E0 | `_List_base<CIVCountedPointer<CEnginePrimitiveSimulationInfo> >::clear` | the name that 0x00B81CF0 binds already |
| 0x00AF5090, 0x00AF5430 | ClearParticle, ClearDecal | in the PDBs with the iterator of another library |
| 0x0138CBA8 | `LookFov` | static float in all three PDBs |

All other names of the kit stand letter by letter in at least two of the three .pdb files.

## Tests

47 rows pass (logs/kit_tests.log). 29 tests are new or changed; in 4 of them only names change (0x005BEB57 0x0092A8A0 0x00AF5090 0x00B812F0).

- 27 rows are tested on their own object (26 of the 29, and 0x00B76BC0 with HEAD's test).
- 3 tests include the source of the row, because the function is static or calls one of an unnamed namespace: 0x0041CFB2 0x00698B20 0x00698B50.
- **Wrong variants: 58 variants over 24 rows, each compiles, runs and fails** (logs/WRONG_VARIANTS.txt). None for the functions the compiler writes (0x00AB4690 0x00B83D20 0x00F39D10) and for 0x0070C0D0, 0x00B812F0 and 0x00F25CA0.
- **OPEN WORK: 17 rows are in MODEL_TESTS.tsv.** Their tests hold a copy of the function of their own and are not evidence for the row. In 11 of them only names change; 0x0089A6E0, 0x00AD92E0 and 0x00AD9F10 keep their function; 0x00AF7B00, 0x00AF7C10 and 0x00AF7C50 are thin rows now.

## Copies

- No copy in a new object differs from a home that the tables name (logs/landed.txt is empty).
- 592 unused copies in 31 rows have no landed home (logs/COPY_NOHOME.tsv). No object calls one of them. In the full object set of 4390cc42b0 (52,441 objects, logs/COPY_FULL.tsv) 378 equal every other copy, 139 equal a landed form while others differ, 63 have no other copy, 7 differ from every other copy. The other five are local to their object and were not compared: four helpers in unnamed namespaces that make an inline home exist, and a static helper that 0x00B76BC0 has at HEAD.
- The forms no landed object has are two: `_Destroy<CVertexShaderInput::CStreamInfo>` in 0x00AB3B10 (32 bytes, landed 12) and `__copy_ptrs<CEnginePrimitiveHandle*>` in the five thin rows over 0x00AF5090 and 0x00AF5430 (28 bytes, landed 47).

## Moves

EXPECTED_MOVES.tsv is changed by script (logs/expmoves.py). 33 lines: 18 to agree_pdb, 7 to agree_std, 6 to agree_descriptive, 2 to agree_unverified. The pre-check measures exactly these 33. The lines beyond the builder's 15 are mine. I had guessed agree_std for 0x00AF5430 and 0x00B836E0; an earlier pre-check measured agree_descriptive (both have a descriptive line), and I corrected them. The two that go to agree_unverified are the map constants (above).

## Checks

Head `2b5e726155` (FullDecomp). Stage hash (sha1 over path and sha1 of FILES.tsv): `1c5c4b33732152cd7b5f10da992974ef743cabae`, 78 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
KIT_TESTS C_ONE_LEFT1 47 rows, 0 not PASS
OWNLINK C_ONE_LEFT1: 47 owner objects: new rc=145 LNK2005/LNK1169 lines=31; HEAD rc=145 LNK2005/LNK1169 lines=20; gained 11
strong-definition pre-check: 47 row objects, 236 self hits compiled, 0 clashes, 17 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_ONE_LEFT1: 645 references, 0 BAD, 0 BAD VALUE, 2 stand-in, 0 names without home or binding, 1 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 16 objects, 0 bad
PKGATE C_ONE_LEFT1 PASS
vthead C_ONE_LEFT1: 16 objects, 0 refused
56778 rows read; orphans: 9
KIT_C_ONE_LEFT1_PRECHECK_PASS
```

Strict step (logs/strict_leaf.log, on the local flag commit, 51 rows with the rows that include them): `strict leaf + headers: 51 / 51 MATCH or RELOCATION_MATCH with PASS`. 31 rows had local classes at HEAD already (HDR_AS_HEAD.txt); for them the header rule only warns.

The gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `OWNLINK C_ONE_LEFT1: 47 owner objects: new rc=145 LNK2005/LNK1169 lines=11; HEAD rc=145 LNK2005/LNK1169 lines=20; gained 0`. The 7b line of finish.log links one object per row.

6b, read with the texts of this kit in the tree (logs/newself_scan.log):

```
strong-definition pre-check: 47 row objects, 236 self hits compiled, 0 clashes, 17 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
selection-change check (tools02g): 8 symbols an owner now emits pick-any instead of NODUPLICATES, read with the new selves
new-self check (S2_CST-2): 15 new selves (0 homes define no copy, 0 anonymous-namespace), 704 candidate objects read (25 landed compiled, 0 not compilable), 30 define the self: 30 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
```

CALLTARGETS does not read one row, 0x00AF5430: HEAD has no self_symbols line for it, and the tool then looks for the spelling of the generated status/NAMES.tsv. Run again for this row alone with its right name, the same tool reads 7 references, 0 BAD (logs/calltargets_00af5430.txt). The two stand-ins are this same old spelling (0x00AF5770) and `??_E` for `??_G` (0x00B83D20).

`orphans: 9` in finish.log comes from a cache of older objects (orph.py), not from the gate's rule. The gate's own orphan_check.py gives rc 0 (logs/orphan_check.txt). The seven rows it names were compiled from this head and hold none of the old names.

Link order: `order_link.py --thin` reads 0 pairs in the wrong order with the texts of the kit in the tree; the lines of the new thin rows are still to be taken out of link_order.txt after the landing (`--thin --write`).

## Not checked

- The full gate was not run.
- The census was not run on the kit's texts, only on HEAD's texts of these rows.
- No test on the own object of the rows in MODEL_TESTS.tsv. The game was not run.
- The full object set is from 4390cc42b0, older than this head.

## Landing

- Queue subject: `land: 31 addresses that kept a second or a made-up name get their one name, and ClearDecal copies its arrays as Fable.exe does`
- Body: `The display modes, the camera sound, the mesh bank, the water constants, the map constants and the particle functions take the names the PDBs record, and the rows of one file share one body. ClearDecal used a copy helper that shared memory between two arrays; it calls the assignment now, as Fable.exe does. No own function changes a byte.`
