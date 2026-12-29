# C_NSTL_1: 31 quest scripts use the shared vector, map and movie classes

Account C kit (second builder machine). 31 changed rows, no header, no new row, no new compiler flag. Built with `respell_batch.py prep / build` at 53040946ed, gated at 5439169436.

**On top: what needs reading**

- **Tests: 2 rows keep a landed test that does not link the row's object** (`MODEL_TESTS.tsv`): 0x00D0F640 and 0x00D45060. In these two the copies of shared templates change, and one call of the map's destructor 0x00CDBFB0 has the name `~map` in place of `~_Rb_tree`; the functions themselves, their text and their flags do not change. The two tests compile and pass; they are open work, not evidence. The other 29 rows have new tests that link their own object.
- **0x00CD344A: no copy of it stays, so there is nothing to decide.** It is `_M_erase` of the cast map. At HEAD the objects of 0x00D0F640 and 0x00D45060 hold a copy of 70 bytes; Fable.exe has 123 bytes at 0x00CD344A. In this kit no object holds a copy. 0x00E12F20, 0x00E1CD40, 0x00F01480, 0x00F02210 and 0x00F0BB10 call the function, and Fable.exe calls 0x00CD344A at the same places (`logs/retail.tsv` compares every call target).
- **Used copies that differ from their home: 29, and all of them stand at HEAD too, where there are 38.** None is new. 19 are the deleting destructor of `CScriptGameResourceObjectMovieBase`, 46 bytes for 87. The others are listed in section 3.
- **0x00DF2D30 calls the flag at +0x50 of the quest by its real name now, `LighthouseStarted`.** HEAD has a made-up struct `CQuestScript_Retail` with `FireHeartTaken`. Ego_r.pdb has `LighthouseStarted` at +0x64 of `CQ_SummoningTheShipScript`, and the script classes are 0x14 bytes smaller in Fable.exe.
- **Three more made-up names give way to those of the shared headers and the PDBs:** in 0x00E2A320 `OracleAwakened` is `MissionSucceeded` and `Cast` is `cs_chars` (Ego_r.pdb, `CQS_ScytheInfoScript`), and in 0x00E05360 `TRADER_COMMENT_1` is `TRADER_COMMENT_MULTIPLE` (engine/CQ_TraderEscortScript.h). 0x00E05360 and 0x00E2A320 write the script units' macro `for` in their own text; the shared switch for it comes with C_WCURE_16.
- **Five rows get a new `inline_depth` region: 0x00D02B80, 0x00D37530, 0x00DC3FC0, 0x00E1B1F0 and 0x00E7E640,** each round one call in the helper `DestroyMembers` that ends the movie object. At HEAD this helper cast the pointer to the made-up class `CMovieImpPointer`, whose destructor was only declared. With the shared pointer VC7.1 sees the body of the destructor and expands it; Fable.exe calls 0x006E7AB0. Without the region all five functions differ. With the destructor only declared for the file all five are equal, but the copies of the destructor and the deleting destructor of the movie class differ from 0x006E7B80 and 0x006E7BD0. Each row has its `// Inline-budget:` line. All tries stand in `logs/tries.tsv`.
- **0x00D02B80 and 0x00E7E640 hold a function `DestroyOne` in an unnamed namespace that nobody calls, as at HEAD.** It is an emission helper: a direct call of the movie object's destructor in the unit makes VC7.1 write the copies of 0x006E7B80 and 0x006E7BD0 with the bytes of Fable.exe.
- **The loop form of the script units was tried in the four rows that have an endless loop and an `inline_depth` region or a helper for a destructor call:** `for (;; Game->NewScriptFrame())` under the macro `for`, with a second check behind the loop. 0x00E05360 took it and needs no `inline_depth` any more (HEAD has two regions). 0x00E2A320 took it and has two regions in place of three. 0x00D02B80 and 0x00D0F640 still differ with it and keep their text. The other four rows of the point above have no endless loop. 0x00D45060 has this loop at HEAD already and keeps its compiler flag.
- **Clean portable C++.** No assembler, no `volatile`. 0x00D0F640 keeps its one region.

## 1. What changes, and why

**Problem.** The rows had classes of their own for things that the shared headers have: a vector `CScriptThingVector` or a vector with a function `Destroy`, a cast map `CCutsceneCastMap`, a pointer `CMovieImpPointer` or `CResourcePImp`. Their calls had the names of these classes, so a link would not have joined them with the functions that they call.

**Change.**

| Function in Fable.exe | Name of the call at HEAD | Name now | Rows |
|---|---|---|---|
| 0x006E7AB0 | `~CMovieImpPointer`, `~CResourcePImp` | `CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer` | 23 rows: all but 0x00D0F640, 0x00D45060 and the first six of the next line |
| 0x008AC970 | `vector::Destroy`, `~CScriptThingVector`, `::vector<CScriptThing>::~vector` | `std::vector<CScriptThing>::~vector` | 0x00D19AF0, 0x00D1C9E0, 0x00D1CAC0, 0x00DEF3B0, 0x00E05360, 0x00E2FC50, 0x00EE1E40 |
| 0x00CD3D2E, 0x00CD344A | `CCutsceneCastMap::operator[]`, `Erase`, `_M_erase` | `std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>`: `operator[]`, and `_M_erase` of its tree | 0x00E12F20, 0x00E1CD40, 0x00F01480, 0x00F02210, 0x00F0BB10 |
| 0x00CDBFB0 | `~CCutsceneCastMap`, `~_Rb_tree` | `~map` of the same map | 0x00D0F640, 0x00D45060, 0x00E12F20, 0x00E1CD40 |
| 0x00CBED00 | `AreAllThingsInVectorDead(const CScriptThingVector&)` | the same with `std::vector<CScriptThing>` | 0x00DEF3B0 |

- **The four threads 0x00D19AF0, 0x00D1C9E0, 0x00D1CAC0 and 0x00E2FC50 need no trick any more.** Three of them wrote the end of the vector twice, once by hand with a forced inline function, once as a call; the fourth put its tests into `do ... while (0)`. With the shared vector as a plain local variable the compiler does by itself what Fable.exe does: it expands the destructor at the return inside the loop and calls 0x008AC970 at the end.
- **29 rows also use the shared script, thing and movie classes in place of their own.** Casts of the cast map to itself in five rows go away with that.
- **The made-up class `CHeldMovie` goes away in 0x00E1CD40 and 0x00E9AEB0.** A plain local movie object gives the same functions.
- **Names of the enumerators stand in place of bare numbers** in 23 rows, from the shared headers `EScriptAIPriority.h`, `EHeroAbility.h`, `ETextGroupSelectionMethod.h`, `ETutorialCategory.h`, `EScriptEntityMoveType.h`, `EMusicSetType.h` and `ECutsceneBehaviour.h`. One bare number stays: `(EScriptAIPriority)4` in 0x00D0F640, whose text does not change.
- 0x00D0F640 and 0x00D45060 only declare the destructor of the cast map and `_M_erase`; the wrong copies of both go away. 0x00D45060 also only declares `operator=` 0x008ABD10 of `CScriptGameResourceObjectScriptedThingBase`; its copies of that function, and of `operator=`, `ReleaseData` and `ShareData` of the counted pointer, go away with it.
- Comments that named classes which the rows no longer have are mended.
- No function changes a byte.

## 2. Evidence

- **All 31 functions are equal to Fable.exe**, compared with Fable.exe alone: all bytes, the target of every relocation, strings, exception tables and unwind blocks (`logs/retail.tsv`, on the objects of the build). A second tool gives the same result (`logs/exe.txt`). Compiled again with the headers of the gate's base 5439169436, where `fable_string.h` has changed since the build, the 31 functions are equal to Fable.exe too.
- Names: 0x006E7AB0, 0x008AC970, 0x00CD344A, 0x00CD3D2E, 0x00CDBFB0 and 0x00CBED00 have landed rows with these names. No own name of a row changes. No new name comes in.
- Checks before the gate, with the kit applied at 53040946ed: pre-check PASS; step 4: 31 of 31 rows; step 4c: 1,748 references, 0 BAD; step 4d: 31 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 31 rows, 0 not PASS. **How the new tests work:** every call that leaves the function goes to a stand-in, which writes the name and the arguments into a log; the log has to be the expected one. Each case then runs again once for every question whether the thread ends, with "yes" as the answer. None of the 29 tests links without the object of its row. Everything that is made has to be ended exactly once: strings, objects, maps, lists, references, memory. The expected logs were taken from runs of the rows' objects and read against the source.
- `logs/ctl.log`: 232 deliberate errors, 224 caught (up to eight places a row, spread over the function: a condition turned round, a displacement or a constant changed). The other eight change nothing that a run can show. Five stand in the release of a handle that is always empty at that place (0x00D50C60 +289, 0x00EE76F0 +77, 0x00F01480 +259, 0x00F02210 +1DE, 0x00F0BB10 +5FE). In 0x00D55E90 +CD one more flag bit is tested, which is never set there. In 0x00E1CD40 +225 the value stands there already. In 0x00DEF3B0 +187 the radius 5 changes in its last binary digit, and the log prints six digits.
- Class tables, gate step 6: 10 OK, 21 BETTER.

## 3. Not checked, and open work

- **Local classes that stay although an engine header has the name.** Where the header does not declare the nested class or the function, it was only read; the others were compiled with it:

| Row | Class | Why it stays |
|---|---|---|
| 0x00D50C60 | `CQ_GuildTrainingDepartureScript` | the header does not declare the nested `CTheRealGuildmaster` |
| 0x00D55E90 | `CQ_GuildTrainingMeleeScript` | the header leaves the nested `CMeleeThunder` open, whose `Alloc` the row needs; does not compile |
| 0x00E1B1F0 | `CQ_WizardBattleScript` | the header does not declare the nested `CHKC_VillagerScreamer` |
| 0x00E7E640 | `CV_FishingCompetitionScript` | the header does not declare the nested `CFishCompCompetitor` |
| 0x00EE76F0 | `CV_TrophyDealerScript` | the header declares `CTrophyDealerInCave` only with a switch that brings the text of another function; does not compile |
| 0x00F02210 | `CQ_CinemaTestScript` | the header does not declare `ArenaIntroduction`; does not compile |
| 0x00F0BB10 | `CQ_AmbushTradersScript` | the header does not declare `Intro`; does not compile |

- `CGate1GuardInner` in 0x00D02B80 and `CSP_ScreamerTrigger` in 0x00DEF3B0 are written in the rows: the owner's header names them and leaves them open.
- **0x00D02B80, 0x00D37530, 0x00DC3FC0, 0x00E1B1F0 and 0x00E7E640 keep the movie object in raw storage and end it by hand,** as at HEAD. This is open work. A plain local movie object was tried in ten forms (`logs/tries.tsv`): with the pointer's destructor in sight all five functions differ; with it only declared 0x00D37530, 0x00DC3FC0 and 0x00E7E640 are equal and 0x00D02B80 and 0x00E1B1F0 differ, and in all five the object's deleting destructor of the movie class has 46 bytes, not the 87 of Fable.exe.
- **The 29 used copies that differ, all as at HEAD:**

| Home | Function | Bytes in the copy | Rows |
|---|---|---|---|
| 0x006E7BD0 | deleting destructor of `CScriptGameResourceObjectMovieBase` | 46 | 19: 0x00D0F640, 0x00D496F0, 0x00D49A20, 0x00D50C60, 0x00D55E90, 0x00DBF2D0, 0x00DD1AF0, 0x00DF0750, 0x00DF0B70, 0x00DF2D30, 0x00E12F20, 0x00E1CD40, 0x00E2A320, 0x00E9AEB0, 0x00EE1E40, 0x00EE76F0, 0x00F01480, 0x00F02210, 0x00F0BB10 |
| 0x006E7B80 | its destructor | 25 | 4: 0x00D50C60, 0x00DD1AF0, 0x00E2A320, 0x00EE1E40 |
| 0x00CDF160 | deleting destructor of `CIsThingAlive` | 30 | 3: 0x00E2A320, 0x00EE1E40, 0x00EE76F0 |
| 0x004AB170 | deleting destructor of `CScriptThing` | 30 | 2: 0x00D45060, 0x00DEF3B0 |
| 0x007E7520 | deleting destructor of `CScriptGameResourceObjectScriptedThingBase` | 30 | 1: 0x00D0F640 |
- The deleting destructor with 46 bytes is the open question of the whole order (decision 23); this kit does not touch it.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 49 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. 29 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 20.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 4: 0x00D02B80 0x00DC3FC0 0x00E05360 0x00E1B1F0 | none |
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 19: 0x00D0F640 0x00D496F0 0x00D49A20 0x00D50C60 0x00D55E90 0x00DBF2D0 0x00DD1AF0 0x00DF0750 0x00DF0B70 0x00DF2D30 0x00E12F20 0x00E1CD40 0x00E2A320 0x00E9AEB0 0x00EE1E40 0x00EE76F0 0x00F01480 0x00F02210 0x00F0BB10 | 0x00D50C60 0x00DD1AF0 0x00E2A320 0x00EE1E40 |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 19: 0x00D0F640 0x00D496F0 0x00D49A20 0x00D50C60 0x00D55E90 0x00DBF2D0 0x00DD1AF0 0x00DF0750 0x00DF0B70 0x00DF2D30 0x00E12F20 0x00E1CD40 0x00E2A320 0x00E9AEB0 0x00EE1E40 0x00EE76F0 0x00F01480 0x00F02210 0x00F0BB10 | 0x00D0F640 0x00D496F0 0x00D49A20 0x00D50C60 0x00D55E90 0x00DBF2D0 0x00DD1AF0 0x00DF0750 0x00DF0B70 0x00DF2D30 0x00E12F20 0x00E1CD40 0x00E2A320 0x00E9AEB0 0x00EE1E40 0x00EE76F0 0x00F01480 0x00F02210 0x00F0BB10 |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 1: 0x00D0F640 | 0x00D0F640 |
| `?clear@?$vector@KV?$allocator@K@std@@@std@@QAEXXZ` | 0x005156D0 | 1: 0x00D0F640 | none |
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 2: 0x00D45060 0x00DEF3B0 | 0x00D45060 0x00DEF3B0 |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 3: 0x00E2A320 0x00EE1E40 0x00EE76F0 | 0x00E2A320 0x00EE1E40 0x00EE76F0 |

## Landing
- Queue subject: `land: 31 quest scripts use the shared vector, map and movie classes (C_NSTL_1)`
- Body: `The rows had their own classes for the list of things, the cast of a cut scene and the pointer inside a movie object, so their calls had names that no function has. They stand on the shared headers now and call the functions by their real names. 31 rows change, no header. No function changes a byte.`
