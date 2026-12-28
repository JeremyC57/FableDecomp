# C_WEATHER_1: the weather renderer and the peek functions of the map, two source files instead of 17, 19 rows

Account C link-first kit, from A's list of double definitions. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **562 bytes.** RenderRain 0x00B54890 and RenderSnow 0x00B54E30 called a copy of ClipBoxToLandscape that differs from 0x00B52DD0 in 562 bytes. What cured it: one text for each of MapHasDataAtPoint, PeekThemeId, PeekThemeBlend, PeekLandscapeHeight and GetMap(x, y), after FableWin.pdb (engine_world_map_inline.hpp 110 to 262), and the six weather functions in one file. In that file three of the header functions are forced inline; the Inline-budget line in 0x00B51F60 has the reason and the trials.
- **A used copy of `vector<C3DVector>::_M_insert_overflow` was wrong too**, 257 bytes for 270 at 0x0066E370, in RenderRain and in RenderSnow, at HEAD as well. Two switches that stlport/fable_containers.h has already give it the bytes of the home: 270 of 270. So the two lines of rebuild/oracles/link_order_first.tsv that put 0x0066E370 before 0x00B54890 and before 0x00B54E30 (10033 and 10034 at 47d946697b) are no longer needed; the kit does not touch that file.
- **Five lines of A's table of double definitions end**: 225 (PeekThemeBlend), 226 (PeekThemeId), 356 (ClipBoxToLandscape), 424 (PeekLandscapeHeight) and 1050 (CGraphicFrameData::Release).
- **Four homes become pick-any** (HOME_CHANGE.tsv; all four are on the MAY list): 0x00B43720, 0x00B43870 and 0x00B439C0, inline in engine_world_map_inline.hpp, and 0x0041C090, inline in lib_graphic_frame.hpp, line 37. **One becomes strong** (TO_STRONG.tsv): PeekMapNormal 0x00B3F5E0 is a function of engine_world_map.cpp, lines 352 to 376. No row outside the kit writes a copy of it.
- **0x0041C090 comes from the kit B_OWN_4** of the hand-over of 2026-12-23. The other seven rows of that kit stay as they are.
- **GetBank is private.** The objects of RenderRain and RenderSnow have it as public at HEAD (`QBE`); FableWin.pdb and Ego_d.pdb have `?GetBank@CGraphicInfo@@ABEPAVCGraphicDataBank@@XZ`. A switch in engine/CGraphicInfo.h sets the access for the weather file. No other row reads it.
- **17 of the 18 old tests never linked the object of their row.** One did, 0x00B40260. Five compiled a copy of the text of the row or of the header (0x00B412A0, 0x00B41770, 0x00B43720, 0x00B43870, 0x00B439C0). Twelve ran a model of the function. The test of 0x0041C090, the nineteenth row, was a model as well.
- **The flags.** engine_world_map.cpp is built with one number, /d2inlT1283, on all its eleven rows; 1282 fails at 0x00B40260. The table has the smallest number of each row alone:

| Row | At HEAD | Alone with the new text | In the file |
|---|---|---|---|
| 0x00B40260 PeekHasWaterFast | 1267 | 1283 | 1283 |
| 0x00B40BD0 PeekWaterDepth | 576 | 583 | 1283 |
| 0x00B412A0 PeekHasWater | 1267 | 583 | 1283 |
| 0x00B41A80 PeekWaterHeight | 576 | 513 | 1283 |
| 0x00B3F5E0 PeekMapNormal, 0x00B3FC40 PeekInterpolatedMapNormal | 444 | 449 | 1283 |
| 0x00B41770 PeekInterpolatedWaterHeight | 400 | 304 | 1283 |
| 0x00B43720 PeekThemeId, 0x00B43870 PeekThemeBlend, 0x00B439C0 PeekLandscapeHeight | 301 | 93 | 1283 |
| 0x00B41C30 PeekInterpolatedWaterDepth | none | not looked for | 1283 |
| 0x00B40670 PeekWaterType | 403 | 403 | a file of its own, 403 |
| 0x00B52DD0 ClipBoxToLandscape | 507 | none | none |

## 1. What changes

29 rows: the 19 of the title and ten that come along (0x00BE6880, 0x00BE7D70, 0x00BEAB40, 0x00BF3860, 0x00BF4570, 0x00BF6130, 0x00BF6160, 0x00BF6930, 0x00BF6D50, 0x00BF8810). The text of these ten changes by the headers only and their files are not in the kit; their objects are the same as at HEAD. 0 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 0 new; see below.


**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00B3F5E0 /O2 /Oy /W3 /d2inlT444 -> /O2 /Oy /W3 /d2inlT1283, 0x00B3FC40 /O2 /Oy /W3 /d2inlT444 -> /O2 /Oy /W3 /d2inlT1283, 0x00B40260 /O2 /Oy /W3 /d2inlT1267 -> /O2 /Oy /W3 /d2inlT1283, 0x00B40BD0 /O2 /Oy /W3 /d2inlT576 -> /O2 /Oy /W3 /d2inlT1283, 0x00B412A0 /O2 /Oy /W3 /d2inlT1267 -> /O2 /Oy /W3 /d2inlT1283, 0x00B41770 /O2 /Oy /W3 /d2inlT400 -> /O2 /Oy /W3 /d2inlT1283, 0x00B41A80 /O2 /Oy /W3 /d2inlT576 -> /O2 /Oy /W3 /d2inlT1283, 0x00B41C30 - -> /O2 /Oy /W3 /d2inlT1283, 0x00B43720 /O2 /Oy /W3 /d2inlT301 -> /O2 /Oy /W3 /d2inlT1283, 0x00B43870 /O2 /Oy /W3 /d2inlT301 -> /O2 /Oy /W3 /d2inlT1283, 0x00B439C0 /O2 /Oy /W3 /d2inlT301 -> /O2 /Oy /W3 /d2inlT1283, 0x00B52DD0 /O2 /Oy /W3 /d2inlT507 -> /O2 /Oy /W3.

**Not a plain rename.** ClipBoxToLandscape was compiled in three objects, strong each time, PeekLandscapeHeight in two; PeekThemeId and PeekThemeBlend were strong at home and pick-any elsewhere, with other bytes. In RenderRain and RenderSnow the copy of ClipBoxToLandscape differed from Fable.exe in 562 bytes, and it was the copy that they called. The kit has 29 rows.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0041C090 | CGraphicFrameData | none |
| 0x00B41C30 | CEngineMap | none |
| 0x00B52160 | CShaderRenderManager | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CEngineMap.h | FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE | CEngineMap.h, CEngineWorldMap.h: MapHasDataAtPoint, PeekLandscapeHeight and GetMap(x, y) as forced inline functions, for the weather file only | 0x00B51F60 |
| engine/CEngineWorldMap.h | FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE | CEngineMap.h, CEngineWorldMap.h: MapHasDataAtPoint, PeekLandscapeHeight and GetMap(x, y) as forced inline functions, for the weather file only | 0x00B51F60 |
| engine/CGraphicInfo.h | FABLE_RETAIL_CGRAPHICINFO_GETBANK_PRIVATE | CGraphicInfo.h: GetBank private, as FableWin.pdb and Ego_d.pdb have it; the access only | 0x00B51F60 |

**engine_weather_renderer.cpp**, in the file of 0x00B51F60: ClipBoxToCamera, ClipBoxToLandscape 0x00B52DD0, ClipBoxToWeatherMaskSphere 0x00B52090, SetCommonParticleShaderConstants 0x00B52160, RenderRain 0x00B54890 and RenderSnow 0x00B54E30, in the order of the lines of FableWin.pdb. The five other rows include that file. CGraphicDataBank::PeekGraphicInfoFrame is marked FABLE_FORCEINLINE there: with plain `inline` RenderSnow has 1,837 bytes instead of 1,901, and nothing else in the object changes. Five rows (0x00B3FC40, 0x00B41770, 0x00B41A80, 0x00B439C0, 0x00B52DD0) run the shared assembler helpers for the rounding; each has its own `// Retail-asm:` line with address and instruction. RenderRain 0x00B54890 and RenderSnow 0x00B54E30 have no such line any more and count as plain C++: their own code in Fable.exe has no `fistp`, and at HEAD the line was there only because their files held a second text of ClipBoxToLandscape. It began, in both files: `// Retail-asm: same-TU callee body only (this row's own leaf has no asm): ClipBoxToLandscape 0x00B52DD0 expands the shared helpers GFFloatToLongFloor (...), GFFloatToLongCeil (...) and GFFloatToLongNear (...)`. CGraphicDataBank::PeekGraphicInfoFrame is marked FABLE_FORCEINLINE there: with plain `inline` RenderSnow has 1,837 bytes instead of 1,901, and nothing else in the object changes. Five rows (0x00B3FC40, 0x00B41770, 0x00B41A80, 0x00B439C0, 0x00B52DD0) run the shared assembler helpers for the rounding; each has its own `// Retail-asm:` line with address and instruction. RenderRain 0x00B54890 and RenderSnow 0x00B54E30 have no such line any more and count as plain C++: their own code in Fable.exe has no `fistp`, and at HEAD the line was there only because their files held a second text of ClipBoxToLandscape. It began, in both files: `// Retail-asm: same-TU callee body only (this row's own leaf has no asm): ClipBoxToLandscape 0x00B52DD0 expands the shared helpers GFFloatToLongFloor (...), GFFloatToLongCeil (...) and GFFloatToLongNear (...)`. The three functions that call each other have to stand together: without the body of ClipBoxToLandscape in the file RenderRain and RenderSnow differ in 27 bytes each.

**engine_world_map.cpp**, in the file of 0x00B3F5E0: eight functions in the order of the lines, PeekMapNormal, PeekInterpolatedMapNormal 0x00B3FC40, PeekHasWater 0x00B412A0, PeekHasWaterFast 0x00B40260, PeekInterpolatedWaterHeight 0x00B41770, PeekWaterHeight 0x00B41A80, PeekInterpolatedWaterDepth 0x00B41C30 and PeekWaterDepth 0x00B40BD0. The compiler writes the copies of PeekThemeId, PeekThemeBlend and PeekLandscapeHeight there by itself, equal to Fable.exe. Parameters and locals have the names of FableWin.pdb.

**Four variants leave the headers**: FABLE_RETAIL_CENGINEWORLDMAP_GETMAP_ORIGINAL_PASS26, FABLE_RETAIL_CENGINEMAP_PEEKTHEMEID_ORIGINAL_PASS27, FABLE_RETAIL_CENGINEMAP_MAPHASDATA_IFRETURN and FABLE_RETAIL_CENGINEMAP_GPENGINEWORLDMAP. Every row and every test that set one of them is in the kit. The global at 0x01436E8C has its PDB name, `NEngineInternal::GPEngineWorldMap`, in the header now; the made-up `g_pEngineWorldMap` is gone from it. The tests outside the kit that use that name define it themselves.

**What the headers change outside the kit.** hdreqd.py preprocessed every row and test that reaches one of the three headers with the headers of HEAD and with the new ones. It read 572 rows. The text changes in 24: 14 rows of the kit and ten outside, 0x00BE6880, 0x00BE7D70, 0x00BEAB40, 0x00BF3860, 0x00BF4570, 0x00BF6130, 0x00BF6160, 0x00BF6930, 0x00BF6D50 and 0x00BF8810. The five BF rows from 0x00BF6130 on reach engine/CEngineMap.h through engine/CLandscapeBackgroundTreeNode.h. All ten were compiled with both sets of headers: their objects are the same, section by section. Three tests outside the kit change their text as well (0x00BE7D70, 0x00BF4570, 0x00BF8810); they were built and run with the new headers, and pass.

**0x00B41C30 loses its local class** CEngineMap and its local copies; it is the eleventh function of the map file.

**0x0041C090** is written from the member of engine/CGraphicFrame.h, 78 of 78 bytes, without a local class. An explicit instance of `std::_Destroy<CGraphicFrame>` only makes the compiler write it. The copies of `Release` that landed rows write were compared with it: 38 rows have one, and all 38 are the same.

**Names in the headers.** `level`, `xp`, `yp`, `mapx`, `mapy` and `distance_to_look` are the parameter names of FableWin.pdb. The enumerators WEATHER_BOX_VISIBLE and WEATHER_BOX_CLIPPED are descriptive, as at HEAD: no PDB has the enumerators of EWeatherBoxVisible.

**Tests.** All 19 rows get a new test that links the object of the row; every case of the old tests that still makes sense is carried over. What the row calls is a stub that writes down its arguments and the order. For ClipBoxToLandscape there are boxes inside one map, across a map edge, across a corner and off the maps. 111 controls were run, each with one error in the function, and the tests failed on every one of them. The first run missed five of them; all five were gaps in the new tests, which were then closed: a theme 0 that has a water type (0x00B40670), a water depth of 0.001 and less (0x00B41770, 0x00B41C30), and the ground exactly at the top of the box and a corner without map data (0x00B52DD0).

**Comments.** The head comments of all 19 rows are written anew; those that told the story of the separate files are gone.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 0 slots of the 0 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- More than one function under one name (owner rule): each of the five names has one form in the PDBs and one address in Fable.exe. The calls of RenderRain and RenderSnow go to 0x00B52DD0, and every call of PeekLandscapeHeight in Fable.exe (eleven) goes to 0x00B439C0.
- Step labels of this build against those of the finished build of C_FILLINSERT_1: 30 of 30, same order.
- foreignsel.py: no strong definition of a foreign name in the objects of the 19 rows. Of the ten that come along 0x00BE6880 has one, SetTargetVertexNormal of 0x00BE66F0, as at HEAD. norefs.py: no such sentence. unwpar.sh: no row is renamed.

## 3. Open work

- **0x00B40670, PeekWaterType, stays in a file of its own.** By its lines (482 to 523) it belongs into the map file. It needs the index operator of CArray in the form that FABLE_RETAIL_CARRAY_RELEASE_INDEX_PASS29 gives, and that form breaks 0x00B40260, 0x00B40BD0 and 0x00B412A0. Tried in the map file: nine index operators, namely the four other switches of engine/CArray.h (FABLE_RETAIL_CARRAY, _ORIGINAL_INDEX_VECTOR_CHAIN_PASS22, _ORIGINAL_INDEX_BASE_PASS22, _ORIGINAL_COMPLETE_DECLARATIONS_PASS22) and `_M_start[(int)i]`, `begin()[(int)i]`, the same behind a range check that is never run, `*(_M_start + (int)i)` and a call of the operator that is not const; and five texts of the function (the conditions nested, as `else if`, with `!`, joined by `&&`, and with a cast). None gives the row.
- RenderRainBox, RenderSnowBox and the other functions of engine_weather_renderer.cpp and engine_world_map.cpp keep files of their own.
- **0x00BE6880**, one of the ten rows that come along, writes a strong copy of SetTargetVertexNormal 0x00BE66F0, as at HEAD; the bytes are equal. It is line 2284 of A's table of double definitions (DOUBLE_DEFS_2026-12-23.tsv) and not part of this kit.
- 0x0041C150 (CGraphicFrame::UnInitialise) and 0x0041C700 (ReleaseData) are still strong and are inline functions too; they belong to B_OWN_4.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 29.
- Behaviour tests (`logs/kit_tests.log`): 29 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 29 rows pass, 0 stop.
- Call targets (step 4c): C_WEATHER_1: 582 references, 0 BAD, 0 BAD VALUE, 6 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_WEATHER_1: 29 rows read, 87 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 29 row objects, 0 clashes; 17 new self names, 59 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_WEATHER_1 renamed homes 19 call sites 53 groups to look at 1. The one: a call of PeekLandscapeHeight at 0x00B567E4 has no caller row to pair with. It is in 0x00B566B0, which no row covers and Fable.exe never refers to (UNREFERENCED_INCOMPLETE_02.tsv).
- Local classes (`local_models.py`): 19 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 174 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 4 homes, 0x0041C090, 0x00B43720, 0x00B43870, 0x00B439C0, go from strong to pick-any: 4 with the reason in HOME_CHANGE.tsv (0x0041C090, 0x00B43720, 0x00B43870, 0x00B439C0). 1 homes, 0x00B3F5E0, go from pick-any to strong: 1 with the reason in TO_STRONG.tsv (0x00B3F5E0).
- Full gate, all steps, on this stage: GATES_PASS on 7c2d7d2e16 (`logs/land_check.log`).

## Landing

- Queue subject: land: ClipBoxToLandscape and five more weather functions stand in one file, eleven peek functions of CEngineMap in another, each header function has one text (19 rows)
- Body: Seventeen rows of engine_weather_renderer.cpp and engine_world_map.cpp were built from files of their own, with copies of each other's functions; four names had more than one definition, two of them strong. They stand in two files now, one for each source file of the original, in the order of its lines. The inline functions of the map have one text each, after FableWin.pdb, and the four variants of them leave engine/CEngineMap.h and engine/CEngineWorldMap.h. CEngineMap::PeekInterpolatedWaterDepth 0x00B41C30 loses its local class. CGraphicFrameData::Release 0x0041C090 stands on engine/CGraphicFrame.h and becomes pick-any, as the inline function that it is. All 19 rows get a new test that links the object of the row.
