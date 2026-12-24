# E2_HOME_5: 3 landed functions become pick-any homes

Account A kit (editor ED2). Rows of the research list RS4 (`name_risk/research/RS4`), groups HOME, HOME_SAME and HOME_EQUAL. 11 rows, 3 of them homes; no header, flag or test changes.
Built with `respell_batch.py prep / build --model` at 46f81daa4d; every check below ran on that commit.

## 1. What changes, and why

**Problem.** Each of these functions is landed as a strong definition, while other landed objects hold pick-any copies of it. The link then reports a double definition. In retail every object that used the function had a pick-any copy.

**Edit.** The definition becomes `inline`, and a small helper in an anonymous namespace refers to it, so that the object still emits it. This is the confirmed rule 3 form (a), "inline + address-of scaffolding helper", as in E2_HOME_1. The helper is never called.

**Home changes: 0x00434870, 0x00485400, 0x00579C35**

Why each may be pick-any (the table names it per row):
- 1: compiler-generated in Ego_r.pdb and FableWin.pdb (type record flag)
- 1: taken from different objects by two builds
- 1: one object only, and it is not the class's own

All three are stated in HOME_CHANGE.tsv.

**Copies.** Step 6b compares every pick-any copy of these names in the other landed objects with the home: 22 are equal, 0 differ. 0 homes have differing copies; 3 have equal ones only; 0 have no copy at all.

| Home | Function | Why | Equal copies | Differing copies (used) |
|---|---|---|---|---|
| 0x00434870 | `?Update@CFadeInFadeOutBase@@QAEXM@Z` | two builds took it from different objects: subtitle_renderer.obj (Ego_d, FableWin), display_engine.obj (Ego_r) | 3 | 0 (0) |
| 0x00485400 | `??0CMemoryDataInputStream@@QAE@XZ` | one object, not the class's own: tc_in_game_menu.obj (Ego_r, FableWin) | 10 | 0 (0) |
| 0x00579C35 | `??0SExpSpendUndo@@QAE@ABU0@@Z` | compiler-generated | 9 | 0 (0) |

**Used copies cured.** These eight landed rows held used copies of the three homes that differ from Fable.exe (owner decision of 2026-12-23 21:41). Their own functions stay the same. No header is changed; both opt-ins exist already.

VC7.1 compiles an inline function of a class with the `#pragma optimize` setting that stands where the function is defined, and a template function with the setting that stands at the end of the file.

| Row | Copy of | Change in the row |
|---|---|---|
| 0x0048E78E | 0x00434870 | the row's size pragma stands behind the headers; the sprite header alone keeps it for 0x00493AC2 (opt-in `FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_BOX_OWNER_SPEED_PASS26`) |
| 0x0047F58B, 0x00597228 | 0x00485400 | `engine/CMemoryDataInputStream.h` is read with the speed setting, then the row's size setting goes on |
| 0x00579CDE, 0x00579E1B, 0x00579E4E | 0x00579C35 | size setting at the end of the file, for the templates; opt-in `FABLE_RETAIL_COMPONENT_LIST_COPY_RANGE_PASS33`, so that the range insert 0x00579786 is only declared |
| 0x00579FD8, 0x0057A060 | 0x00579C35 | the same, and the row's own pragmas stand behind the headers |

Against Fable.exe, in all landed functions of the object: 0x0048E78E had 5 copies that were not as at their home, now 0; the three pair rows had 7 each, now 0; the two tree rows 11 each, now 0. 0x0047F58B and 0x00597228 had 17 each, now 16.

**Names.** 2 of the homes called a made-up name although the callee is landed under its PDB name. They now stand on the shared headers and call the landed names; a pick-any home that stands first in the link must not bring such a name along.

| Row | Old callee name | Landed name |
|---|---|---|
| 0x00485400 | `??0CBase_00993b20@@QAE@XZ` | `??0CDataInputStream@@QAE@XZ` |
| 0x00579C35 | `??0CLongList@@QAE@ABU0@@Z` | `??0?$list@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z` |

## 2. Checks

- Strict leaf: 11 of 11 (the 11 rows and 0 that include one of them). Own functions: bytes as in HEAD's objects, references too except the 2 callee names above; the selection changes.
- Behaviour tests: 11 rows, 0 not PASS. No test was changed.
- Pre-check: KIT_E2_HOME_5_PRECHECK_PASS, 2 tracker moves: 0x00579A1C split_fixable to agree_pdb, 0x00993B20 split_fixable to agree_pdb.
- Call targets: 360 references, 0 bad, 0 stand-in. Pick-any copies (gate step 5): PASS. Orphaned names: 0.
- Class tables: 3 objects compared with HEAD's, 0 refused. Wrong entries that stood there at HEAD are still there; they are not part of this kit.
- As at HEAD: the object of 0x0048E78E also holds a pick-any copy of `??0CEnginePrimitive2DSprite@@QAE@_KABVC2DVector@@W4EEngine2DLayer@@KKW4EEnginePrimitiveBlendMode@@W4EEngineInt`, whose home 0x00493AC2 is strong.
- As at HEAD: the object of 0x0048E78E also holds a second strong definition of `?GetTextWidthFromText@CSubtitleRenderer@@ABEMABVCWideString@@ABVCFontBank@@@Z`, whose home 0x0048E062 is strong.
- As at HEAD: the object of 0x0048E78E also holds a second strong definition of `?IsCutsceneSkippable@CSubtitleRenderer@@QBE_NXZ`, whose home 0x0048DE44 is strong.
- As at HEAD: the object of 0x0048E78E also holds a second strong definition of `?IsTextReadyForClickPast@CSubtitleRenderer@@QBE_NXZ`, whose home 0x0048E072 is strong.

## 3. Not done, and left open

- The full gate and a whole link were not run by me.
- 0x0047F58B and 0x00597228 still hold 16 landed functions each that are not as at their homes, 12 of them in USED_COPIES.tsv (`CPersistContext::Transfer` and vector members). Changing the setting at the end of the file changes the own function there.
- Pairs of `rebuild/oracles/link_order_first.tsv` with the copy rows 0x0048E78E, 0x00579CDE, 0x00579E1B, 0x00579E4E, 0x00579FD8 and 0x0057A060 should be settled now (measured against Fable.exe); I did not touch that list.

## Landing
- Queue subject: `land: 3 functions become pick-any homes, copies in 8 rows cured (E2_HOME_5)`
- Body: `Name-risk work, research list RS4. In retail these functions were written by the compiler, were templates, or stood inline in a header, but their landed rows defined them strongly beside the copies in other objects. Own functions keep their bytes. 2 homes also call the landed names instead of made-up ones. All copies in other landed objects are equal.`
