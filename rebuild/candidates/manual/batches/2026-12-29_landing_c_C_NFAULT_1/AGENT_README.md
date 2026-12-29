# C_NFAULT_1: 6 rows ask the script definition manager by its real name, and the copy of CSExtractParameterList in RunCutsceneMacro is mended

Account C link-first kit, 6 rows, one changed header, no new file. Drafts of the combined order (lane 1).

**On top.**

- **A real fault is mended.** The object of 0x00CBFB7D holds a copy of `CSExtractParameterList` (home 0x00CBFACA), and the verb TintScreenTo calls it twice (the colour and the list of things). At HEAD the text `current + c` had no matching operator in sight, so the compiler added the character to a pointer. The copy built wrong strings from any text. Now it calls `operator+(const CCharString&, char)` (0x0099F7A0), as Fable.exe does, and equals its home. The test asks for "a,b" and expects the entries "a" and "b". Without the switch that shows the operator the test fails on "a,b" and on every other text with a character between the commas.
- **One shared header changes:** engine/NScript_CV_RandomPopulationSimScript.h gets the switch `FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_REGIONSIM`, off by default: two declarations, `SetCurrentPopulationRegionFromRegionName(CCharString&)` and `ProcessAlbionPopulationSim()`, with the spellings of Ego_r.pdb and FableWin.pdb. Only 0x00EC2240 sets it. Its local class and the local struct `CPopulationSim` are gone.
- **0x00CBFB7D still needs text that is not in Fable.exe.** 29 dead asserts (HEAD: 36) emit no bytes; they only make the function large enough in the eyes of the compiler. FableWin.exe calls no assert reporter in this function, so they are carriers, not retail's statements, and the true cause is open. The bytes are right with 29 or 30, not with 28 or 31. The 7 that went made up for 22 process checks, which were written with a plain pointer variable at HEAD and use the inline `CASuspendableProcess::GetPActiveProcess()` now.
- **One helper is new in 0x00CBFB7D:** `ArrayHelpersInSpeedMode`, an inline function in an unnamed namespace that nobody calls, with a comment "Fidelity: scaffolding, not retail". Without it the row keeps its bytes, but its copies of the two array helpers of the compiler (0x004038C0 and 0x00401400) are size code; Fable.exe has speed code.
- **0x00CBFB7D spells six shared functions itself:** `CBasicString<char>::operator==`, `_M_insert_overflow` and `push_back` of `vector<float>`, the destructor, `_M_insert_overflow` and `push_back` of `vector<CCharString>`. Each was tried as a declaration only, too: the row then has other bytes. The table below has both measurements. `std::__copy` for `CScriptThing` (home 0x008AC2A0) is only declared.
- **Two strong copies stay in the object of 0x00CBFB7D,** `IsCutsceneSkipped` (home 0x00CBEB7E) and `CSExtractParameterList` (home 0x00CBFACA). HEAD had seven. Both equal their home. If they are only declared, the row has other bytes (74,776 and 74,808 instead of 74,778). The other five are only declared now.
- **Four unused copies in 0x00CBFB7D differ from their home, the same four as at HEAD:** `CThing::HasTC` (0x004118C0), `map<CCharString, bool>::~map` (0x007ADD50), the deleting destructor of `CCharString` (0x004133A0), `map::clear` of the actor map (0x00CD3699). No unused copy that differs is new.
- **0x00CD3EF0 gets one new unused copy without a home,** `CCountedPointer<CScriptDefinitionManager>::operator*` (the shared header engine/CCountedPointer.h, expanded in the function).
- **Speed code in a size unit.** Where the home of a copy is speed code, the include or the text of 0x00CBFB7D stands between two `#pragma optimize` lines.
- **Two class tables leave the object of 0x00CBFB7D** (VT_GONE.tsv): `CScriptGameResourceObjectBase` and `CScriptGameResourceObjectScriptedThingBase`. 0x006E70A0 and 0x007E7640 write them. At HEAD the copies here led to destructors with other bytes than Fable.exe.
- **The test of 0x00CBFB7D runs six of its verbs,** as at HEAD, not all. The other verbs, actors and sound cues are proved by the bytes only.

## What was wrong

0x00CD3EF0 was `extern "C" int GetGlobal()` over an integer. It is `CScriptDefinitionManager::Get()` (Ego_r.pdb and FableWin.pdb) and returns the object of the static pointer `PClass` (Ego_d.pdb). The five callers of this kit called it as a free function `GFGetPDefinitionManager`, a name that no PDB has. A sixth landed caller, 0x00CDDCB0, uses the right name already.

## What to read

- **0x00CD3EF0** `CScriptDefinitionManager::Get()`: the shared class.
- **0x00CB5D80** `CScriptInfoManager::Init()`: engine/CScriptDefinitionManager.h instead of two local classes; the virtual call is `InitAndCompile()`.
- **0x00F2A0F0** `CScriptInfoManager::RegisterDefs()`: seven local classes give way to the shared ones, and three casts of the allocator functions are gone: `CDefClassInit` takes a `__fastcall` function, as in FableWin.pdb.
- **0x00CBF647** `SetGlobalScriptDef()`: the shared `CDefinitionManager`; HEAD renamed the class of the header by a macro and derived another from it.
- **0x00EC2240** `CV_RandomPopulationSimScript::ProcessAlbionPopulationSim()`: the call, and the shared class (derived from `CLevelScriptBase<CQ_SunnyvaleMasterData>`) instead of a local one derived from `CScriptBase`.
- **0x00CBFB7D** `RunCutsceneMacro()`: see on top. The running process is `CASuspendableProcess::PActiveProcess` (Ego_d.pdb, 0x013D2838); HEAD had a made-up `g_pScriptRunner`. The function `CSFindThing` (0x00CBF9DE) is only declared; HEAD held its text a second time.

## What 0x00CBFB7D adds, measured

Each line was taken out alone. After these measurements two switches (FABLE_RETAIL_CUTSCENE_SCRIPT_SHARE_OWNER_PASS30, FABLE_RETAIL_CUTSCENE_SCRIPT_ASSIGN_OWNER_PASS30) and the two pragma lines round engine/CScriptThing.h left the file, because they changed nothing any more; all 606 sections of the object stayed the same. "Row" means that the function itself then differs from Fable.exe.

| written out | taken out | only declared |
|---|---|---|
| `CBasicString<char>::operator==(const char*)` | row (74833 bytes) | row (74833 bytes) |
| `vector<float>::_M_insert_overflow` 0x004408A0 | these used copies differ: 0x004408A0 | row (74790 bytes) |
| `vector<float>::push_back` 0x00568850 | these used copies differ: 0x00568850 | row (74790 bytes) |
| `vector<CCharString>::~vector` 0x00414EA0 | these used copies differ: 0x00414EA0 | row (74808 bytes) |
| `vector<CCharString>::_M_insert_overflow` 0x00433530 | these used copies differ: 0x0044BFF0; these unused copies differ: 0x00433530 | row (74808 bytes) |
| `vector<CCharString>::push_back` 0x0044BFF0 | these used copies differ: 0x0044BFF0 | row (74808 bytes) |
| both of `vector<float>` | these used copies differ: 0x004408A0 0x00568850 | |
| all three of `vector<CCharString>` | these used copies differ: 0x00414EA0 0x00433530 0x0044BFF0 | |

| added | without it |
|---|---|
| the helper `ArrayHelpersInSpeedMode` | these used copies differ: 0x00401400 0x004038C0 |
| FABLE_RETAIL_STLP_BITSET_TEST_DECL | these used copies differ: 0x00410DE0 |
| FABLE_RETAIL_CCHARSTRING_CONCAT_CHAR_PASS30 | these used copies differ: 0x00CBFACA |
| FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS | these used copies differ: 0x00CD28BC 0x00CD3D2E; these unused copies differ: 0x0042AAB3 |
| FABLE_RETAIL_MENU_BASICSTRING_SPEED_OWNER_PASS29 | these used copies differ: 0x00429950 |
| FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER | these used copies differ: 0x0040F020 |
| FABLE_RETAIL_STLP_TREE_CONSTFIND | does not compile without it |
| FABLE_RETAIL_STLP_TREE_MFIND_DECL | these used copies differ: 0x004B9370 |
| FABLE_RETAIL_STLP_CUTSCENE_SET_FIND_PASS30 | these used copies differ: 0x004BAA30 |
| FABLE_RETAIL_STLP_STRING_ITERATOR_PREVIOUS_SPEED_OWNER | these used copies differ: 0x004AC380; these unused copies differ: 0x004AA220 |
| FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE | these used copies differ: 0x00CD3A16 0x00CD3D2E |
| FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22 | row (74760 bytes) |
| FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ | these used copies differ: 0x00CD3A16 0x00CD3D2E |
| FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR | does not compile without it |
| FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR | these used copies differ: 0x007E74D0 |
| FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY | these used copies differ: 0x007E7520 0x00905330 |
| FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN | these used copies differ: 0x007E70E0 0x008AA8E0 0x008AB1E0 0x008ABD10 |
| FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27 | row (75002 bytes) |
| declared only: 0x008AC970 | these used copies differ: 0x008AC970 |
| declared only: 0x008ADF90 | these used copies differ: 0x008ACA50 0x008AD5F0 0x008ADF90 |
| declared only: 0x008AD5C0 | these used copies differ: 0x008AC9D0 0x008AD5C0 |
| declared only: 0x0066E630 | these used copies differ: 0x0066E370 0x0066E630 |
| declared only: 0x00CD36DF | these used copies differ: 0x00CD36DF |
| declared only: 0x00CD3228 | these used copies differ: 0x00CD3228 |
| declared only: 0x00CD3DCD | these used copies differ: 0x00CD3DCD |
| declared only: 0x007ADB50 | these used copies differ: 0x007ACE20 0x007ADB50 |
| declared only: 0x007ADD10 | these used copies differ: 0x007ADD10 |
| declared only: 0x008ADF10 | these used copies differ: 0x007ACBB0 0x008ADF10 |
| declared only: 0x007ADB30 | these used copies differ: 0x007ADB30 |
| declared only: 0x00515700 | these used copies differ: 0x00515700 |
| declared only: 0x009EF360 | these used copies differ: 0x009EF360 |
| declared only: 0x0049B760 | these used copies differ: 0x0049B760 |
| declared only: 0x008AC2A0 | these used copies differ: 0x008AC2A0 |

## Tests

- Six rows, six tests that link the object of the row. None of them links without it. Five are new; the one of 0x00CBFB7D is HEAD's with three additions: `CSExtractParameterList` called alone, waits for a flag that end by the flag, the skip or the running process, and a flag that is set only if none was set before.
- **Control.** 231 objects with one error each: the tests failed on 215. For 0x00CBFB7D the errors stand in the call of `Get`, the verbs SetFlag, WaitFlag and TeleportToHSP (66) and in `CSExtractParameterList` (14). The 16 that pass are in controls.tsv, each with its reason.
- One changed source: 0x00CBFB7D without the switch of `operator+` fails.

## Proof

- **Bytes.** All 6 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Against Fable.exe alone.** exe.py: rows 6, equal to Fable.exe 6, other bytes 0, other target 0. retail.sh: 6 of 6 equal (exception tables, strings and unwind blocks too).
- **Tables.** No object of the kit holds a class table now. The two that leave 0x00CBFB7D have their lines in VT_GONE.tsv.
- **Copies that the rows use.** 0 used copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes; 2 strong copies that stood at HEAD (0x00CBFACA and 0x00CBEB7E, see on top). No landed object outside the kit writes a copy of one of the 4 new names, 0 listed as different.
- **Selection change (step 7d).** No home changes its selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 6 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 4689 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 6 rows read, 394 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 6 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0). localkept.py: no local class with a shared header in the six rows.

**Names closed.** EXPECTED_MOVES.tsv has 5 addresses that got a name: 3 end as agree_pdb, 2 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): one, as at HEAD. In 0x00CBFB7D the copy of `map<int, CCharString>::map()` (0x00CD365E) calls the constructor of its tree by the template name; the home at 0x00CD2D61 is landed under the stand-in `CTree_InitSentinelNode`.

**Homes with another name than 0x00CBFB7D uses: eight, each with equal bytes.** Seven are as at HEAD: 0x004302CD, 0x008AC5A0, 0x00CD2410, 0x00CD2790, 0x00CD2D28, 0x00CD3187 and 0x00CD365E are landed under other names (the calls go to the right addresses). The eighth: the row calls the helper of the compiler `vector destructor iterator` (`??_I`), as at HEAD. C++ text cannot spell this name, so the home 0x00401400 is landed as `VectorDestructorIterator`. At HEAD the bytes of the copy differed from the home; now they are equal.

**LEFT.tsv.** No line: the build proved all 6 rows that have a HEAD object.

**Not checked.** The game was not run. The function at 0x00CB5AB0 (it calls `Get` and jumps to 0x009AF720) has no row yet; the call check names it as the one place without a pair. Errors were put only into the places of 0x00CBFB7D that are named under Tests, not into the rest of its 74,778 bytes.

**Gate.** The full gate passed on FullDecomp-C e94ee1c5f8; stage sha 7adbe9aa80dedf8688a9729b345c0ace12786387.

## Landing

- Queue subject: land: the parameter list of the cutscene macros is split correctly, and six script rows use CScriptDefinitionManager::Get
- Body: 6 rows. RunCutsceneMacro held a copy of CSExtractParameterList that added a character to a pointer; it joins the character to the text now. 0x00CD3EF0 is CScriptDefinitionManager::Get, and five callers use that name and the shared classes.
- For A: the binding lines of `GFGetPDefinitionManager` (0x00CD3EF0), `g_pScriptRunner` (0x013D2838) and `g_value_0143e920` (0x0143E920) have no user after this kit; TABLE_CHANGES.tsv deletes the three lines. 0x00CD2D0B still declares the first two, but its object does not use them.
