# E4_VARS_2: 69 rows use the original names of ten global variables

Built at b95769ad09 with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** These rows read a global variable under a made-up name (`g_emptyLiteral_0129aaf4`, `g_pScriptRunner`, `g_pApplication`, ...), often with a made-up type. The PDBs name the variable, and other landed rows use that name already. A linker sees two or more variables where Fable.exe has one.

**Change.** Each row reads the variable by its PDB name, through the shared class where one exists. For each line the address in Fable.exe was read: it is the address in the table. All ten names stand in Ego_r.pdb or FableWin.pdb and are landed already, so nothing new is named.

| | |
|---|---|
| rows with a corrected name | 69 |
| rows that only include the text of a corrected row | 3 (0x0070E2A0 and 0x0070FE30 include 0x0070D940, 0x00BE0BF0 includes 0x00BE06B0; their own sources do not change) |
| names corrected | 70 places, 10 addresses (0x00665860 has two) |
| rows that change their own name | 0 |

## Per variable: which rows still have another name after this kit?
| address | name | rows that still have another name |
|---|---|---|
| 0x0129AAF4 | `CCharString::NullChar` | 0x00404720 0x009EB2C0 (stay with C), 0x005DCF70 0x009EB590 (claimed by C), 0x00A63DB0 0x00A64230 (free; local string structs, for a later kit with the shared string header), 0x00995F50 (back to C, see "Left out") |
| 0x0129CB44 | `NAVIGATOR_TYPE_FLYER` | 0x004A6E30 (stays with C) and 0x004A9260, which includes its text |
| 0x0139A728 | `StaticMapLoadingPriority` | none |
| 0x013B86A0 | `CMainGameComponent::PMainGameComponent` | 0x00542140 0x0095F9A0 (claimed by C), 0x005DC230 0x0073A690 (see "Left out") |
| 0x013B8774 | `CDisplayEngine::GamePrimitiveDefaultFadeRangeRatio` | none |
| 0x013B8A04 | `NGraphicAppearance::CTCGraphicAppearance::PMeshBank` | 0x004BE170 0x004BE2C0 (stay with C) |
| 0x013BC870 | `CThreadedFile::Manager` | 0x0098F0E0 0x0098F370 (claimed by C), 0x0122A4D0 0x01223D20 (free; C has patches for them) |
| 0x013BD804 | `CCharString::NullString` | 0x004B0540 (its whole model is made up; needs a rewrite) |
| 0x013D2838 | `CASuspendableProcess::PActiveProcess` | 0x00CBFB7D (C). Tried: with the shared accessors its 74,998 bytes come out different, so it stays as it is |
| 0x013D2880 | `GEnableSIMD` | 0x00A9D750 0x00AA0FA0 0x00AA2110 (all claimed by C): the other name (`g_SSEAvailable`) comes from the default text of `CMatrix4x4AlignedSSE.h`, which has a switch for the right one |

How the address is used: `NullChar`, `NullString` and `Manager` are used by their address (returned, passed, or as `this`), the seven others by their value. 0x00A44660 also stores to `PActiveProcess`.

**Shared headers.** Each new text stands behind its own new switch; without the switch nothing changes.
- `CDisplayEngine.h` (`FABLE_RETAIL_CDISPLAYENGINE_FADERANGERATIO`): the protected static `GamePrimitiveDefaultFadeRangeRatio` and its public accessor `GetGamePrimitiveDefaultFadeRangeRatio()` (FableWin.pdb), expanded in retail.
- `fable_threaded_file.h` (`FABLE_RETAIL_CTHREADEDFILE_GETMANAGER`): the private static `Manager` and its public accessor `GetManager()` (FableWin.pdb), expanded in retail.
- Both headers have an older switch that declares the same static; the new switch leaves it out when the older one is on.

**Access.** Protected and private statics are reached as retail does: from the class's own members, or through the public accessor. The rows with a row-local `CCharString` get `NullChar` as a protected static member of that class, 0x004BC4F0 and 0x004BD160 get `PMeshBank`, 0x0098EC40 0x0098EC70 0x0098EC90 0x0098F350 0x00991450 get `Manager`, and 0x00A44660 gets `PActiveProcess` the same way in the class that the row declares already. No row has a new local class.

**Real types.** 0x006E28A0, 0x006E28D0, 0x006E2DC0, 0x00541F20 and 0x0095E790 had a made-up class for the object at 0x013B86A0 (`CApplication`, `CWorld`, `CEngine`, `Game`). They use the shared `CMainGameComponent` now.

**Tests.** Two tests link the row's object, so they define the variable under its new name; their checks are unchanged: 0x008902E0 (`PActiveProcess`) and 0x0070E2A0 (`GamePrimitiveDefaultFadeRangeRatio`). The other tests carry their own copy of the body with their own variable names; those are unchanged.

## Per line
| row | name in the code at HEAD | now | Fable.exe |
|---|---|---|---|
| 0x00401B80 | `CThreadedFileManager g_ThreadedFileManager` | `CThreadedFileManager CThreadedFile::Manager` | 0x013BC870 |
| 0x00402130 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00407E10 | `char *g_EmptyCharString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x004138D0 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00434F60 | `float g_primitiveDrawDistanceScale` | `float CDisplayEngine::GamePrimitiveDefaultFadeRangeRatio` | 0x013B8774 |
| 0x004380A0 | `char const *const g_szEmpty` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x004B64E0 | `char *g_EmptyCharString_0129AAF4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x004B7980 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x004BC4F0 | `CMeshDataBank *g_pMeshDataBank` | `CMeshDataBank *NGraphicAppearance::CTCGraphicAppearance::PMeshBank` | 0x013B8A04 |
| 0x004BD160 | `CMeshDataBank *g_pMeshDataBank` | `CMeshDataBank *NGraphicAppearance::CTCGraphicAppearance::PMeshBank` | 0x013B8A04 |
| 0x004BD2E0 | `float g_primitiveDrawDistanceScale` | `float CDisplayEngine::GamePrimitiveDefaultFadeRangeRatio` | 0x013B8774 |
| 0x004BE3E0 | `CMeshDataBank *g_pMeshDataBank` | `CMeshDataBank *NGraphicAppearance::CTCGraphicAppearance::PMeshBank` | 0x013B8A04 |
| 0x004C0560 | `CMeshDataBank *g_pMeshDataBank` | `CMeshDataBank *NGraphicAppearance::CTCGraphicAppearance::PMeshBank` | 0x013B8A04 |
| 0x004FB880 | `char *g_CCharStringEmptyText` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00541F20 | `Game *Game_013b86a0` | `CMainGameComponent *CMainGameComponent::PMainGameComponent` | 0x013B86A0 |
| 0x005DC020 | `char const *const g_EmptyCharString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00663C40 | `float g_primitiveDrawDistanceScale` | `float CDisplayEngine::GamePrimitiveDefaultFadeRangeRatio` | 0x013B8774 |
| 0x00665860 | `float g_primitiveDrawDistanceScale` | `float CDisplayEngine::GamePrimitiveDefaultFadeRangeRatio` | 0x013B8774 |
| 0x00665860 | `unsigned long FlyingNavigatorType` | `unsigned long const NAVIGATOR_TYPE_FLYER` | 0x0129CB44 |
| 0x0069D090 | `char const *const g_EmptyString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x006BA030 | `char const *const g_EmptyCharString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x006E28A0 | `CWorld *g_pWorld` | `CMainGameComponent *CMainGameComponent::PMainGameComponent` | 0x013B86A0 |
| 0x006E28D0 | `CWorld *g_pWorld` | `CMainGameComponent *CMainGameComponent::PMainGameComponent` | 0x013B86A0 |
| 0x006E2DC0 | `CWorld *g_pWorld` | `CMainGameComponent *CMainGameComponent::PMainGameComponent` | 0x013B86A0 |
| 0x006E71B0 | `CSuspendableProcessMicrothread *g_pScriptRunner` | `CASuspendableProcess *CASuspendableProcess::PActiveProcess` | 0x013D2838 |
| 0x006E71F0 | `CSuspendableProcessMicrothread *g_pScriptRunner` | `CASuspendableProcess *CASuspendableProcess::PActiveProcess` | 0x013D2838 |
| 0x006E7410 | `CSuspendableProcessMicrothread *g_pScriptRunner` | `CASuspendableProcess *CASuspendableProcess::PActiveProcess` | 0x013D2838 |
| 0x006E7820 | `CSuspendableProcessMicrothread *g_pScriptRunner` | `CASuspendableProcess *CASuspendableProcess::PActiveProcess` | 0x013D2838 |
| 0x00702D10 | `char const *const g_EmptyString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x0070D940 | `float g_primitiveDrawDistanceScale` | `float CDisplayEngine::GamePrimitiveDefaultFadeRangeRatio` | 0x013B8774 |
| 0x0076D640 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x007791F0 | `CCharString g_EmptyName` | `CCharString CCharString::NullString` | 0x013BD804 |
| 0x00779260 | `CCharString g_EmptyName` | `CCharString CCharString::NullString` | 0x013BD804 |
| 0x007792D0 | `CCharString g_EmptyName` | `CCharString CCharString::NullString` | 0x013BD804 |
| 0x00830150 | `char const *const CUnprovenGlobal_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x0083B3E0 | `char const *const g_EmptyString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x0083D710 | `char const *const g_EmptyString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x008902E0 | `CSuspendableProcessMicrothread *g_pScriptRunner` | `CASuspendableProcess *CASuspendableProcess::PActiveProcess` | 0x013D2838 |
| 0x00898C40 | `CSuspendableProcessMicrothread *g_pScriptRunner` | `CASuspendableProcess *CASuspendableProcess::PActiveProcess` | 0x013D2838 |
| 0x0089B5B0 | `CSuspendableProcessMicrothread *g_pScriptRunner` | `CASuspendableProcess *CASuspendableProcess::PActiveProcess` | 0x013D2838 |
| 0x008E72D0 | `char const *const CUnprovenGlobal_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00912700 | `unsigned long FlyingNavigatorType` | `unsigned long const NAVIGATOR_TYPE_FLYER` | 0x0129CB44 |
| 0x0095B020 | `long g_NavigatorTypeHover` | `unsigned long const NAVIGATOR_TYPE_FLYER` | 0x0129CB44 |
| 0x0095E790 | `CEngine *g_pEngine` | `CMainGameComponent *CMainGameComponent::PMainGameComponent` | 0x013B86A0 |
| 0x0098EC40 | `CThreadedFileManager g_ThreadedFileManager` | `CThreadedFileManager CThreadedFile::Manager` | 0x013BC870 |
| 0x0098EC70 | `CThreadedFileManager g_ThreadedFileManager` | `CThreadedFileManager CThreadedFile::Manager` | 0x013BC870 |
| 0x0098EC90 | `CThreadedFileManager g_ThreadedFileManager` | `CThreadedFileManager CThreadedFile::Manager` | 0x013BC870 |
| 0x0098F350 | `CThreadedFileManager g_ThreadedFileManager` | `CThreadedFileManager CThreadedFile::Manager` | 0x013BC870 |
| 0x00991450 | `CThreadedFileManager g_ThreadedFileManager` | `CThreadedFileManager CThreadedFile::Manager` | 0x013BC870 |
| 0x00995AE0 | `char *g_EmptyCharString_0129AAF4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00997BB0 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00998010 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00998250 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x0099F450 | `char *g_EmptyCharString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x0099F4D0 | `char *g_EmptyCharString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x009BBA40 | `char *g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x009CC750 | `char const *const g_emptyString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x009CE050 | `char const *const g_emptyText_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x009ECB70 | `char *g_emptyString` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00A36140 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00A36350 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00A38420 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00A44660 | `CSuspendableProcessMicrothread *g_pScriptRunner` | `CASuspendableProcess *CASuspendableProcess::PActiveProcess` | 0x013D2838 |
| 0x00A9D480 | `bool g_SSEAvailable` | `bool GEnableSIMD` | 0x013D2880 |
| 0x00AAF5B0 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |
| 0x00B6DC40 | `enum EThreadedFilePriority g_HighLoadingPriority` | `long StaticMapLoadingPriority` | 0x0139A728 |
| 0x00BB1F50 | `bool g_SSEAvailable` | `bool GEnableSIMD` | 0x013D2880 |
| 0x00BE06B0 | `enum EThreadedFilePriority g_HighLoadingPriority` | `long StaticMapLoadingPriority` | 0x0139A728 |
| 0x00CBF6DC | `CSuspendableProcessMicrothread *g_pScriptRunner` | `CASuspendableProcess *CASuspendableProcess::PActiveProcess` | 0x013D2838 |
| 0x00CD5170 | `char const *const g_emptyLiteral_0129aaf4` | `char const CCharString::NullChar` | 0x0129AAF4 |

**Left out.**
- 0x00995F50 (released to C): its class table 0x0123675C has a made-up first slot at HEAD already (`v00` of a row-local base; Fable.exe has the deleting destructor). With the shared `CMemoryDataInputStream` the bytes differ (79 instead of 96), because the header calls the base constructor and `OpenMemorySource`, which retail expands here. This is class table work.
- 0x005DC230 and 0x0073A690: with the right types they emit a pick-any copy of `CBulletTimeManager::IsBulletTimeActive`, whose landed home 0x00419680 is a strong function (LNK2005). A forced inline does not help: VC7.1 writes a copy of every inline member that is used. They follow when the home is pick-any (S2_SUBDEF-4).
- 0x006D8580, 0x0057CB7E and 0x0075AEC0 (another variable, 0x01375550): with the shared accessor a load moves, so the bytes differ.

**Checks.** On base b95769ad09: strict 73 of 73 with the unchanged checks, pre-check passed, kit tests 72 of 72, call targets 1,023 references with 0 bad, class tables of the nine objects that hold one 0 bad (the stricter step 6), strong-definition clashes 0, home choices measured on all 72 rows: 0 change. Owner link gained 0, pick-any gate passed (0 unequal copies gained). Moves 2, expected 2. No call to an unknown name is new: 38 such names stand in the objects, all at HEAD too. `ship.sh --dry` ends with rc 0 and no stop.

**Copies that the objects did not have at HEAD** (each object compared with its HEAD object). 29 copies in 21 objects, all of seven small accessors that the shared classes hold and that retail expands: `CThreadedFile::GetManager`, `CDisplayEngine::GetGamePrimitiveDefaultFadeRangeRatio`, `CMainGameComponent::Get`, `GetTextBank` and `GetPlayerManager`, `CASuspendableProcess::GetPActiveProcess` and `IsSuspendableProcessStopping`; in 0x009BBA40 also the row's own `GetString`, whose `const` changed. None of them has a home in Fable.exe or a landed row, so nothing can clash. This was the point where 0x005DC230 and 0x0073A690 failed.

## Landing
- Queue subject: `land: 69 rows use the original names of ten global variables (E4_VARS_2)`
- Body: `The rows read these globals by the names of the PDBs, through the shared classes. Three rows that include their text go along. No function byte changes.`
