# C_NAMES2_1: fourteen functions get the names of their own classes, and the inline functions of the graphic frame are one file

Twenty rows and four shared headers. Fourteen functions change their name; nobody calls them in Fable.exe, and their old names belong to other addresses or to types that their objects do not use. Three rows change only so that their copies of these functions are right. One row gets the flag /Gr. All twenty tests run the row's own object.

## Read this first

- **EXPECTED_MOVES.tsv is written by hand.** After the third build the pre-check stopped at the tracker: the builder's file had 8 of the 10 moves, 4 of them with another status than the tracker gives (FINDINGS.tsv has the builder's 6 lines about it). I wrote the file with the ten moves that the tracker printed, and the pre-check ran again on the unchanged build and passed. Please compare the ten lines with the names below.
- **Three names stay open in the tracker after this kit:** 0x0042FC66, 0x00655230 and 0x00CD23DA go to `catalog_standin`. Their name agrees with the PDB, but the list of addresses still calls them `_global::CIVCountedPointer_Attach_<address>`, and naming_status.py takes a name with an address in it for a stand-in. Only that list is left to change.
- **The bytes do not decide these names.** Each function has a twin with the same bytes. The name comes from the class list of its original object and from its place in Fable.exe; each file says which.
- **0x0041C260 (`CGraphicInfoFrame::GetFrame`) is held back**, as you decided. It keeps its file and its name without `const`. The `const GetFrame` of the PDB is then a pick-any copy without a home in 0x0041C090, 0x0041AC20, 0x009FF8D0 and other landed rows. In the first two, compared by hand, it is equal to 0x0041C260. No check refuses this state. The file of 0x0041C260 also holds an unused copy of `operator=` with the old spelling, which has no home after this kit. It is equal to 0x0041C0E0.
- **Two names are descriptive:** 0x00B2EEC0 and 0x00C46ED0 (extra DESCRIPTIVE.tsv).
- **Five homes go from strong to pick-any with your MAY line:** 0x0041C0E0, 0x0041C150, 0x007F3DE0, 0x0090BA20, 0x009A0880.

## Names

| Address | Was | Is | Source |
|---|---|---|---|
| 0x0041C0E0 | `operator=`, result not const | `CGraphicFrame::operator=`, result const | FableWin.pdb |
| 0x0041C150 | `CGraphicFrame::UnInitialise` | `CGraphicFrame::ReleaseData` | FableWin.pdb, ui_sprite.obj |
| 0x0042FC66 | `CIVCountedPointer<CTriangleList>::Attach` | `CDefPointer<const CFrontEndDef>::Reset` | FableWin.pdb, new_frontend_game_component.obj |
| 0x00655230 | the same | `CDefPointer<const CMeleeCombatAbilityDef>::Reset` | FableWin.pdb, player_gui_draw_modules.obj |
| 0x00CD23DA | the same | `CDefPointer<const CScriptDef>::Reset` | FableWin.pdb, dene_scripting_tools.obj |
| 0x006A2BA0 | copy constructor | `CIntelligentPointer<CThing>` from a pointer that is not const | Ego_r.pdb, FableWin.pdb |
| 0x006D4D10 | copy constructor | the same of `CIntelligentPointer<CThingAICreature>` | Ego_r.pdb, FableWin.pdb |
| 0x007F3DE0 | `~CDualArrayRecord` (made up) | `NBBBMaths::CLinearSpline::~CLinearSpline` | FableWin.pdb, tc_lightning_orb.obj |
| 0x0090BA20 | `~CDualArrayRecord` (made up) | `LHNetworkLib::DatagrammPacket::~DatagrammPacket` | Ego_r.pdb, FableWin.pdb, LServerSocket.obj |
| 0x009A0880 | `CCharString::SetAsSubString` | `CCharString::SetString(const char*, long)` | FableWin.pdb, lib_char_string.obj |
| 0x00A2D050 | constructor of `std::set<CCharString>` | constructor of `CMeshBankStateBlock::CAnimationStateBlock` | FableWin.pdb, engine_resource_manager.obj |
| 0x00A4AB10 | `push_back` of the vector | `CArray<CLipSyncPhoneme>::push_back` | Ego_r.pdb, FableWin.pdb, lib_speech_analyser.obj |
| 0x00B2EEC0 | `UnInitialise_00b2eec0` | `std::_Destroy<CGraphicFrame>` | descriptive: STLport source, type from its place |
| 0x00C46ED0 | `C2DVector::ToC2DCoordI` | `C2DVector::ToC2DVectorI` | descriptive: libpk is in no PDB |

## The unit of the graphic frame

0x0041C090 `CGraphicFrameData::Release` is the file; 0x0041C0E0, 0x0041C150 and 0x0041C700 `~CGraphicFrame` are thin rows of it. All of them, and 0x0041C260, are in the list of ui_sprite.obj in FableWin.pdb, whose class `NUISystem::CSprite` stands around them in Fable.exe (0x0041A850 to 0x0041C760).

`ReleaseData` and `~CGraphicFrame` have the same bytes, so their order decides (logs/order.txt). With the members declared as in the PDB, VC7.1 writes `Release`, `operator=`, `ReleaseData`, `GetFrame`, `~CGraphicFrame`. That is the order of the five addresses, and the order in the object of the unit.

0x009A0880 is a thin row of 0x0099EC70, whose text does not change. `SetString` stands in lib_char_string.cpp, but inline: in Fable.exe it is in the block of the inline functions of that object, behind all ordinary ones. logs/inline_block.txt shows a model of the file with it ordinary and inline.

## Rows that change only for their copies

logs/copies.txt: 823 objects compiled and every copy under a new name compared with its home. These were not right:

- **0x0042EBB6** and **0x00CBEEB0** had copies of `Reset` of 42 and 46 bytes; the homes have 32. With the switch for the `Reset` that only stores the pointer (and, in 0x00CBEEB0, the `Release` of the pointee) the copies are equal.
- **0x0041AC20** `CSprite::GetDataFromDef` had local classes, so its copies had other names. It is on the shared headers now.
- **0x00B2D330** has a shorter copy of `GetFrame`. That is the reason why 0x0041C260 waits for C_NAMES2_4. logs/getframe_00b2d330.txt has what was tried.

Not changed by this kit, and the same at the head: 0x00B2D1B0 and 0x00B2F5D0 hold an unused copy of `CGraphicFrame::UnInitialise` that differs from its home 0x00A00B90, and 0x00B2D330 and 0x00B2EFB0 an unused `_Destroy<CGraphicFrame>` with cdecl, which is another name than that of 0x00B2EEC0.

Three copies of my own first texts were wrong too and are cured: the deleting destructor in 0x006D4D10, `_M_insert_overflow` in 0x00A4AB10, `~CCountedPointer<CGraphicDataBank>` in 0x0041AC20. After that pk_all.py finds no differing copy in any of the twenty objects (logs/prebuild.txt).

## Headers

- engine/CGraphicFrame.h, engine/CGraphicInfoFrame.h: comments only, where they named the wrong addresses.
- engine/C2DVector.h: switch `FABLE_RETAIL_C2DVECTOR_TOC2DVECTORI`, the declaration of `ToC2DVectorI`. Off by default, set by 0x00C46ED0 only.
- libpk/CRegionVisitors.h: switch `FABLE_RETAIL_C2DVECTORI_XY`, the constructor from two numbers. Off by default, set by 0x00C46ED0 only.

Proof (logs/header_reach.txt): 28,959 landed rows reach one of the four through includes. Preprocessed with the headers of the head 14de9d4f11 and the new ones, 0 differ. The head of this kit, e3ae1e5dac, has one other header changed since then, libpk/PKCBufferedReader.h; the four of this kit are the same. The third build, at e3ae1e5dac, compared the 23,348 rows that read a changed file: one differs, 0x00C46ED0, a row of this kit. With a class planted in all four, 3,653 differ. Of the other 25,306 only three seem to have a chain of includes without a condition: 0x006E11F0, 0x006E13E0 and 0x006E14E0. Their first header sets its own include guard under a switch, and the preprocessor opens none of the four there.

## For the reviewer

- rebuild/oracles/link_order_first.tsv: the line `0041c150 00b2d1b0 ?UnInitialise@CGraphicFrame@@QAEXXZ` goes with this kit.
- For the later list: 0x0090AA40, 0x0090AF80 and 0x0090B160 still have a local `DatagrammPacket`.

## Tests

All twenty are new or changed and run the object; none links without it (logs/selflink.txt). Two compare with a model of the function over all combinations of its inputs: 0x009FF8D0 over 55,296 and 0x0041AC20 over 15,552.

logs/variants.txt: 907 planted mistakes, one instruction at a time, 853 rejected. The other 54:

- 18 give the same result. 0x0041AC20, 5: four additions whose sum nobody reads, and a store of zero over zero. 0x009FF8D0, 1: such an addition. 0x009A0880, 3: a null check that the callee repeats, and a `this` that the callee does not read. 0x00A4AB10, 2: arguments that the callee does not read. 0x0042FC66, 0x00655230, 0x00CD23DA, 0x00CBEEB0, 0x00A2D050, one each, and 0x0042EBB6, 2: a store that the next one overwrites, or one of two equal stores.
- 18 stand in code that the function cannot reach with a callee that leaves its fields alone. 0x0041AC20, 9, and 0x009FF8D0, 8: the release of old frame data, which was found null before, and a null check behind a bounds check. 0x00A4AB10, 1: a null check on an address that is never null.
- **18 are not seen by the tests.** 0x0041AC20, 16: eleven places of the two divisions that count the frames (very long lists, and an index outside the list, where retail reads through a null address next); two checks for a null info handle and one register in its release; the null check behind operator new; and the one below. 0x009FF8D0, 2: the null check behind operator new, and the one below. The one below: with `[esi+0xc]` in place of `[esi+8]` the function would count down a field in the header of the graphic, at +0x1A3 and +0x2CD. The tests do not compare that field. One more comparison in each of the two tests would see it.

## Checks

```
build: 20 rows proven, 14 renames, 20 leafeq, 14 self respells, 14 table lines, 8 predicted moves (tracker check: 6 mismatches, 0 agree->open (FINDINGS.tsv)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 20 row objects, 64 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
new-self check (S2_CST-2): 14 new selves (0 homes define no copy, 0 anonymous-namespace), 338 candidate objects read (78 landed compiled, 0 not compilable), 75 define the self: 75 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
OWNLINK C_NAMES2_1: 20 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=3; gained 0
CALLTARGETS C_NAMES2_1: 92 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 2 objects, 0 bad
strict leaf + headers: 20 / 20 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_NAMES2_1 20 rows, 0 not PASS
PKGATE C_NAMES2_1 PASS
alignment: 20 rows, 0 differ
KIT_C_NAMES2_1_PRECHECK_PASS
```

- home_change.py --report, both directions: 20 rows measured, 14 unchanged, 6 from strong to pick-any (the five with a MAY line, and 0x00B2EEC0, a function template, which needs none), none from pick-any to strong. logs/home_change.txt.
- The kit was built three times; these are the files of the third build.
  - First build: 0x006D4D10 was left out. My cure for its deleting destructor, size code for the whole file, also took the alignment of 16 from the constructor. Now it is the switch that other rows use for the same destructor.
  - Second build: the pre-check stopped at step 3b. Seven landed rows had no census entry, so the builder could not write two lines of RESIDUAL_OK.tsv. I measured the entries with the census script and built again.
  - Third build: the pre-check stopped at the tracker; see the first point above.
- pk_all.py, strongdef_check.py and aligncheck.py by hand before the build: no copy differs, 0 clashes, 0 alignments differ. logs/prebuild.txt.
- HDR_GATE of the pre-check has 34 notes, all about local structures in the test files; no note is about a row.
- Stage hash e15beb04b4e452d8d876e63e52f8a68faf2e5c55 (43 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: fourteen functions have the names of their own classes, and the inline functions of the graphic frame are one file`
- Body: `The functions have no caller and the bytes of others, and had the names of those. Their names now come from the objects of the PDBs and the place in Fable.exe. Three more rows change so that their copies of these functions are equal; GetFrame 0x0041C260 waits for a later kit. Twenty tests run the rows' own objects.`
