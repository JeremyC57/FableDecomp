# C_NAMES2_1: fourteen functions get the names of their own classes, and the inline functions of the graphic frame are one file

Twenty rows and four shared headers. Fourteen functions change their name; nobody calls them in Fable.exe, and their old names belong to other addresses or to types that their objects do not use. Three rows change only so that their copies of these functions are right. One row gets the flag /Gr. All twenty tests run the row's own object.

## Read this first

- **The bytes do not decide these names.** Each function has a twin with the same bytes. The name comes from the class list of its original object and from its place in Fable.exe; each file says which.
- **0x0041C260 (`CGraphicInfoFrame::GetFrame`) is held back**, as you decided. It keeps its file and its name without `const`. The `const GetFrame` of the PDB is then a pick-any copy without a home in 0x0041C090, 0x0041AC20, 0x009FF8D0 and other landed rows. In the first two, compared by hand, it is equal to 0x0041C260. The file of 0x0041C260 also holds an unused copy of `operator=` with the old spelling, which has no home after this kit. It is equal to 0x0041C0E0.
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

logs/copies.txt: @OBJ@ objects compiled and every copy under a new name compared with its home. These were not right:

- **0x0042EBB6** and **0x00CBEEB0** had copies of `Reset` of 42 and 46 bytes; the homes have 32. With the switch for the `Reset` that only stores the pointer (and, in 0x00CBEEB0, the `Release` of the pointee) the copies are equal.
- **0x0041AC20** `CSprite::GetDataFromDef` had local classes, so its copies had other names. It is on the shared headers now.
- **0x00B2D330** has a shorter copy of `GetFrame`. That is the reason why 0x0041C260 waits for C_NAMES2_4. logs/getframe_00b2d330.txt has what was tried.

Three copies of my own first texts were wrong too and are cured: the deleting destructor in 0x006D4D10, `_M_insert_overflow` in 0x00A4AB10, `~CCountedPointer<CGraphicDataBank>` in 0x0041AC20. After that pk_all.py finds no differing copy in any of the twenty objects (logs/prebuild.txt).

## Headers

- engine/CGraphicFrame.h, engine/CGraphicInfoFrame.h: comments only, where they named the wrong addresses.
- engine/C2DVector.h: switch `FABLE_RETAIL_C2DVECTOR_TOC2DVECTORI`, the declaration of `ToC2DVectorI`. Off by default, set by 0x00C46ED0 only.
- libpk/CRegionVisitors.h: switch `FABLE_RETAIL_C2DVECTORI_XY`, the constructor from two numbers. Off by default, set by 0x00C46ED0 only.

Proof (logs/header_reach.txt): 28,959 landed rows reach one of the four through includes. Preprocessed with the headers of the head and the new ones, 0 differ. With a class planted in all four, 3,653 differ. Of the other 25,306 only three seem to have a chain of includes without a condition: 0x006E11F0, 0x006E13E0 and 0x006E14E0. Their first header sets its own include guard under a switch, and the preprocessor opens none of the four there.

## For the reviewer

- rebuild/oracles/link_order_first.tsv: the line `0041c150 00b2d1b0 ?UnInitialise@CGraphicFrame@@QAEXXZ` goes with this kit.
- For the later list: 0x0090AA40, 0x0090AF80 and 0x0090B160 still have a local `DatagrammPacket`.

## Tests

All twenty are new or changed and run the object; none links without it (logs/selflink.txt). Two compare with a model of the function over all combinations of its inputs: 0x009FF8D0 over 55,296 and 0x0041AC20 over 5,184.

logs/variants.txt: @N@ planted mistakes, one instruction at a time, @F@ rejected. The other @P@ do not change what the function does, or stand in code that cannot run: @WHY@

## Checks

```
@CHECKS@
```

@AFTER@
- Stage hash @HASH@, the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: fourteen functions have the names of their own classes, and the inline functions of the graphic frame are one file`
- Body: `The functions have no caller and the bytes of others, and had the names of those. Their names now come from the objects of the PDBs and the place in Fable.exe. Three more rows change so that their copies of these functions are equal; GetFrame 0x0041C260 waits for a later kit. Twenty tests run the rows' own objects.`
