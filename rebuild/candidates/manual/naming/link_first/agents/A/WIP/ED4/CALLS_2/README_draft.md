# E4_CALLS_2: 57 rows call functions and read variables by their original names

Built at BASE with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** These rows call a function or read a variable under a made-up name, or have a made-up own name, although the PDBs have the original. A linker then sees two names for one address.

**Change.** Each line below takes the PDB name, through the shared class where one exists. For each line the address in Fable.exe was read again: it is the address in the table.

| | |
|---|---|
| rows | 57 |
| rows that change their own name | 17 |
| calls and variables renamed | 58, at 30 addresses |

## Own names
| row | name at HEAD | now |
|---|---|---|
| 0x009BE8F0 | `bool CDisplayManager_IsValidTextureFormat(CDisplayManager *, void *, FmtHolder *)` | `bool CDisplayManager::IsValidTextureFormat(CPixelFormat const &)` |
| 0x009BF160 | `bool CDisplayManagerSetRenderTargetView::SetRenderTarget(CRenderTarget &)` | `bool CDisplayManager::SetRenderTarget(CRenderTarget &)` |
| 0x009BF220 | `bool CDisplayManagerBackScreenView::SetRenderTargetAsBackScreen(void)` | `bool CDisplayManager::SetRenderTargetAsBackScreen(void)` |
| 0x00AE85B0 | `long CParticleEmitterDatabase::GetEmitterTemplateHandleFromName(CCharString const &)` | `long NParticleEngine::CParticleEmitterDatabase::GetEmitterTemplateHandleFromName(CCharString const &) const` |
| 0x00AE85F0 | `void CParticleEmitterDatabase::CreateSymbolMap(void)` | `void NParticleEngine::CParticleEmitterDatabase::CreateSymbolMap(void)` |
| 0x00AE8810 | `void CParticleEmitterDatabase::GenerateHeaderFile(CCharString const &, NParticleEngine::CEmitterDatabaseSerialis...` | `void NParticleEngine::CParticleEmitterDatabase::Save(CAFile &, NParticleEngine::CEmitterDatabaseSerialiseInfo co...` |
| 0x00AE8980 | `void CParticleEmitterDatabase::OpenBank(CCharString const &)` | `void NParticleEngine::CParticleEmitterDatabase::OpenBank(CCharString const &)` |
| 0x00AE89E0 | `NParticleEngine::CParticleEmitter * CParticleEmitterDatabase::GetEmitterTemplate(long, long)` | `NParticleEngine::CParticleEmitter * NParticleEngine::CParticleEmitterDatabase::GetEmitterTemplate(long, bool)` |
| 0x00AE8BF0 | `CParticleEmitterDatabase::CParticleEmitterDatabase(void)` | `NParticleEngine::CParticleEmitterDatabase::CParticleEmitterDatabase(void)` |
| 0x00B31D10 | `void CBlock112::StoreToGlobal_0143b8e0(void) const` | `static void CEngineInternalPrimitiveBase::SetCurrentInterpolateInfo(CEngineInterpolationInfo const &)` |
| 0x01229270 | `void GlobalMethodTailThunk_01229270(void)` | `_$E2` |
| 0x0122A4D0 | `void GlobalMethodTailThunk_0122a4d0(void)` | `_$E2` |
| 0x0122A6A0 | `void GlobalMethodTailThunk_0122a6a0(void)` | `_$E2` |
| 0x0122A780 | `void GlobalMethodTailThunk_0122a780(void)` | `_$E2` |
| 0x0122AE00 | `void GlobalMethodTailThunk_0122ae00(void)` | `_$E2` |
| 0x0122AE10 | `void GlobalMethodTailThunk_0122ae10(void)` | `_$E2` |
| 0x0122AE20 | `void GlobalMethodTailThunk_0122ae20(void)` | `_$E2` |

0x00AE8810 is `Save` and not `GenerateHeaderFile`: its first argument goes to `CCharString::SaveToFile(CAFile&)` (0x0099E5F0), and its only caller is the function at 0x00AE8D50, which opens that file.

The `_$E2` rows are exit destructors, which the compiler writes for a static variable. Each is now a thin row that includes the row of the initializer, where the variable is defined (the form of 0x0122A9E0). 0x01223D20 defines `CThreadedFile::Manager` under its PDB name.

## Homes that become pick-any (HOME_CHANGE.tsv, on the MAY list)
- 0x00419680 `CBulletTimeManager::IsBulletTimeActive`: both PDBs have it in main_game_component.obj, the class's own functions in bullet_time_manager.obj; Fable.exe expands it at 0x005DC260, 0x0073A6B1 and 0x007EA302. The five landed objects that write a copy (0x0051EAB0 0x005DC230 0x0073A690 0x007EA580 0x007EA2F0) were compared with the new home: identical.
- 0x00B31D10 `CEngineInternalPrimitiveBase::SetCurrentInterpolateInfo`: FableWin.pdb has it in Engine_Primitive_Renderer.obj; Fable.exe expands it at 0x00B3270C. The copy of 0x00B32660 is identical to the new home. It is a rename too: at HEAD the row has a made-up name of a class `CBlock112`.
Both bodies come from the shared header now; a helper that takes the address makes the compiler write the copy. The helper is scaffolding and marked so in the row.

## Per line
| row | name at HEAD | now | Fable.exe |
|---|---|---|---|
| 0x0042F70B | `bool g_bCompileFrontendDefinitions` | `bool GOnlyBuildStaticMaps` | 0x013B8648 |
| 0x004A3200 | `bool IsPathFile(CWideString const &)` | `static bool CAFile::IsPathFile(CWideString const &)` | 0x00999A30 |
| 0x004B9250 | `long Compare(char const *, char const *)` | `static long CBasicString<char>::Compare(char const *, char const *)` | 0x00411570 |
| 0x005BCAFE | `CRenderManager2D *g_pRenderManager2D` | `CRenderManager *GPRenderManager` | 0x013B8384 |
| 0x005DC230 | `CApplication *g_pApplication` | `static CMainGameComponent *CMainGameComponent::PMainGameComponent` | 0x013B86A0 |
| 0x0062B070 | `CInputManager *PInputManager` | `CInputManager *GPInputManager` | 0x013B8388 |
| 0x00637C80 | `CRenderManager2D *g_pRenderManager2D` | `CRenderManager *GPRenderManager` | 0x013B8384 |
| 0x006AA2E0 | `bool g_DebugDrawStealth` | `static bool CThingManager::DrawPerceptionDebug` | 0x013B8A80 |
| 0x006AB0E0 | `CInputManager *PInputManager` | `CInputManager *GPInputManager` | 0x013B8388 |
| 0x006E0730 | `bool g_bCompileFrontendDefinitions` | `bool GOnlyBuildStaticMaps` | 0x013B8648 |
| 0x006E0970 | `bool g_bCompileFrontendDefinitions` | `bool GOnlyBuildStaticMaps` | 0x013B8648 |
| 0x0073A690 | `CApplication *g_pApplication` | `static CMainGameComponent *CMainGameComponent::PMainGameComponent` | 0x013B86A0 |
| 0x0076DF90 | `long Compare(char const *, char const *)` | `static long CBasicString<char>::Compare(char const *, char const *)` | 0x00411570 |
| 0x0076DF90 | `""` | `static char const CCharString::NullChar` | 0x0129AAF4 |
| 0x0076E2F0 | `long Compare(char const *, char const *)` | `static long CBasicString<char>::Compare(char const *, char const *)` | 0x00411570 |
| 0x0089AD90 | `long Compare(char const *, char const *)` | `static long CBasicString<char>::Compare(char const *, char const *)` | 0x00411570 |
| 0x00904030 | `void CTCScriptedControl::AddAction(NTCScriptedControl::CActionBase *)` | `void CTCScriptedControl::AddAction(CTCScriptedControl::CActionBase *)` | 0x007137D0 |
| 0x0094B740 | `void CTCPub::RemoveCustomer(CThing *)` | `void CTCGatherPointBase::RemoveAsUser(CThing const &)` | 0x007FFDB0 |
| 0x009BE8F0 | `unsigned int *g_texFormatTable` | `CD3DFormatInfo const *const GD3DFormats` | 0x0129BA40 |
| 0x009BF160 | `void CDisplayManagerSetRenderTargetView::InitVirtualPixels(void)` | `void CDisplayManager::InitVirtualPixels(void)` | 0x009BE980 |
| 0x009BF160 | `void CDisplayManagerSetRenderTargetView::SetViewport(C2DBoxI const &)` | `void CDisplayManager::SetViewport(C2DBoxI const &)` | 0x009BEF80 |
| 0x009BF220 | `void CDisplayManagerBackScreenView::InitVirtualPixels(void)` | `void CDisplayManager::InitVirtualPixels(void)` | 0x009BE980 |
| 0x009BF220 | `void CDisplayManagerBackScreenView::SetViewport(C2DBoxI const &)` | `void CDisplayManager::SetViewport(C2DBoxI const &)` | 0x009BEF80 |
| 0x00AE8810 | `void CCharString::SaveToFile(CCharString const &)` | `void CCharString::SaveToFile(CAFile &) const` | 0x0099E5F0 |
| 0x00AE89E0 | `CParticleEmitterInfo * NParticleEngine::CParticleDataBank::GetEmitterInfo(long)` | `NParticleEngine::CParticleEmitterInfo * NParticleEngine::CParticleDataBank::GetEmitterInfo(long)` | 0x00AF1280 |
| 0x00AE89E0 | `bool CParticleEmitterInfo::GetEmitterTemplate(CEmitterPointer &, long)` | `bool NParticleEngine::CParticleEmitterInfo::GetEmitterTemplate(CCountedPointer<NParticleEngine::CParticleEmitter...` | 0x00AF1480 |
| 0x00AE89E0 | `CEmitterPointer::~CEmitterPointer(void)` | `CCountedPointer<NParticleEngine::CParticleEmitter>::~CCountedPointer<NParticleEngine::CParticleEmitter>(void)` | 0x00AE94A0 |
| 0x00B25950 | `CRenderStateManager *g_pRenderStateManager_013cb508` | `static CRenderStateManager *CRenderStateCaptureBlock::StateManager` | 0x013CB508 |
| 0x00B31D10 | `SBlock112 g_block_0143b8e0` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00B32660 | `CEngineInterpolationInfo g_EngineInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00B6B0B0 | `CRenderStateManager *g_pRenderStateManager` | `static CRenderStateManager *CRenderStateCaptureBlock::StateManager` | 0x013CB508 |
| 0x00B9E950 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00BAFA00 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00BB0970 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00BCF040 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00BD1F70 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00BD2D90 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00BD5C90 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00BD71B0 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00BDC450 | `void DiscardAsyncData(CCountedPointer<CBankFileAsyncData> *)` | `static void CBankFileAsyncData::DiscardAsyncData(CCountedPointer<CBankFileAsyncData> &)` | 0x009D68A0 |
| 0x00BF18B0 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x00D20790 | `CScriptThingVector::~CScriptThingVector(void)` | `std::vector<CScriptThing, std::allocator<CScriptThing>>::~vector<CScriptThing, std::allocator<CScriptThing>>(void)` | 0x008AC970 |
| 0x00D91320 | `long Compare(char const *, char const *)` | `static long CBasicString<char>::Compare(char const *, char const *)` | 0x00411570 |
| 0x00DA0820 | `CScriptThingVector::~CScriptThingVector(void)` | `std::vector<CScriptThing, std::allocator<CScriptThing>>::~vector<CScriptThing, std::allocator<CScriptThing>>(void)` | 0x008AC970 |
| 0x00F1A990 | `long Compare(char const *, char const *)` | `static long CBasicString<char>::Compare(char const *, char const *)` | 0x00411570 |
| 0x00F38930 | `CRenderStateManager *g_pRenderStateManager` | `static CRenderStateManager *CRenderStateCaptureBlock::StateManager` | 0x013CB508 |
| 0x01223D20 | `CThreadedFileManager g_CThreadedFileManager_013bc870` | `static CThreadedFileManager CThreadedFile::Manager` | 0x013BC870 |
| 0x01223EC0 | `long g_CCharStringInstanceCount` | `static long CCharString::NoStrings` | 0x013BD800 |
| 0x01224900 | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | `static CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x0143B8E0 |
| 0x01229270 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013ba89c` | `static CVectorMap<CCharString, CTCBase::CRegisteredTCInfo, CKeyPairCompareLess<CCharString, CTCBase::CRegistered...` | 0x013BA89C |
| 0x01229270 | `void AutoTinyThunkTarget::Invoke_00687180(void)` | `std::vector<std::pair<CCharString, CTCBase::CRegisteredTCInfo>, std::allocator<std::pair<CCharString, CTCBase::C...` | 0x00687180 |
| 0x0122A4D0 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013bc870` | `static CThreadedFileManager CThreadedFile::Manager` | 0x013BC870 |
| 0x0122A4D0 | `void AutoTinyThunkTarget::Invoke_0098e690(void)` | `CThreadedFileManager::~CThreadedFileManager(void)` | 0x0098E690 |
| 0x0122A5E0 | `long g_CCharStringInstanceCount` | `static long CCharString::NoStrings` | 0x013BD800 |
| 0x0122A6A0 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013ca79c` | `CBankFileManager NBankFileManager::GBankFileManager` | 0x013CA79C |
| 0x0122A6A0 | `void AutoTinyThunkTarget::Invoke_009a7b70(void)` | `virtual CBankFileManager::~CBankFileManager(void)` | 0x009A7B70 |
| 0x0122A780 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013ca828` | `CDefStringTable GDefStringTable` | 0x013CA828 |
| 0x0122A780 | `void AutoTinyThunkTarget::Invoke_009d4e90(void)` | `CDefStringTable::~CDefStringTable(void)` | 0x009D4E90 |

## Per address: which rows still have another name after this kit?
Read from the object symbols of all landed rows, for every other spelling in the tables. "C" = claimed by or planned by C.

| address | name | rows that still have another name |
|---|---|---|
| 0x00411570 | `long CBasicString<char>::Compare(char const *, char const *)` | 0x00431606 0x008330D0 0x009E5290 0x00DEF760 0x009E6A70 0x006D41F0 (C); 0x004316CF 0x004636CF 0x004AF610 0x00DCDF60 0x00E3AC70 0x00F058D0 0x00787F29 (free) |
| 0x008AC970 | `std::vector<CScriptThing, std::allocator<CScriptThing>>::~vector<CScriptThing, std::allocator<CSc...` | 0x00EE1E40 0x00E05360 0x00DEF3B0 0x0089A6E0 (C); 0x00D1CAC0 (A); 0x00D19AF0 0x00D1C9E0 0x00E2FC50 (free) |
| 0x0098E690 | `CThreadedFileManager::~CThreadedFileManager(void)` | 0x00991330 (C) |
| 0x009A7B70 | `virtual CBankFileManager::~CBankFileManager(void)` | 0x009AC870 (C) |
| 0x009BEF80 | `void CDisplayManager::SetViewport(C2DBoxI const &)` | 0x00B89140 (free) |
| 0x009D68A0 | `void CBankFileAsyncData::DiscardAsyncData(CCountedPointer<CBankFileAsyncData> &)` | 0x00BF38F0 (free) |
| 0x00AE94A0 | `CCountedPointer<NParticleEngine::CParticleEmitter>::~CCountedPointer<NParticleEngine::CParticleEm...` | 0x00AE8A80 (C) |
| 0x00AF1280 | `NParticleEngine::CParticleEmitterInfo * NParticleEngine::CParticleDataBank::GetEmitterInfo(long)` | 0x00AE8A80 (C) |
| 0x00AF1480 | `bool NParticleEngine::CParticleEmitterInfo::GetEmitterTemplate(CCountedPointer<NParticleEngine::C...` | 0x00AE8A80 (C) |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x005DCF70 0x009EB590 0x00404720 0x00995F50 0x009EB2C0 (C); 0x00A63DB0 0x00A64230 (free) |
| 0x0129BA40 | `CD3DFormatInfo const *const GD3DFormats` | 0x009E3820 0x009C02D0 0x009BFB30 (C); 0x009C05C0 (A) |
| 0x013B8384 | `CRenderManager *GPRenderManager` | 0x004022B0 0x0069E980 0x004179EE (C) |
| 0x013B8388 | `CInputManager *GPInputManager` | 0x00651B04 (C) |
| 0x013B8648 | `bool GOnlyBuildStaticMaps` | 0x00402510 0x00416953 (C); 0x004138D0 0x00499AA0 (free) |
| 0x013B86A0 | `CMainGameComponent *CMainGameComponent::PMainGameComponent` | 0x00542140 0x0095F9A0 (C) |
| 0x013BC870 | `CThreadedFileManager CThreadedFile::Manager` | 0x0098F0E0 0x0098F370 (C) |
| 0x013BD800 | `long CCharString::NoStrings` | 0x0099ED10 0x0099EBF0 (C); 0x00859040 (free) |
| 0x013CA828 | `CDefStringTable GDefStringTable` | 0x005DCF70 (C) |
| 0x013CB508 | `CRenderStateManager *CRenderStateCaptureBlock::StateManager` | 0x00BAD2E0 0x00BCB800 0x00B2E6C0 0x00B76BC0 0x00B89140 0x00B89A20 (free); 0x00B25C00 0x00B870A0 (C) |
| 0x0143B8E0 | `CEngineInterpolationInfo CEngineInternalPrimitiveBase::CurrentInterpolationInfo` | 0x00BD7110 0x00B812F0 (free) |

The other addresses of the table have no other name left.

**Shared headers.** Each new text stands behind its own new switch; without the switch nothing changes.
- `CEngineInternalPrimitiveBase.h`: `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE_PRIVATE` makes the static `CurrentInterpolationInfo` private, as the PDBs have it; `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCURRENTINTERPOLATEINFO_INLINE` gives the body of `SetCurrentInterpolateInfo`.
- `CDisplayManager.h`: `FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS` and `FABLE_RETAIL_CDISPLAYMANAGER_ISVALIDTEXTUREFORMAT` declare one member function each. The PDBs have `InitVirtualPixels` as private; its landed row 0x009BE980 and the caller 0x009C0E50 (C) spell it public, so the declaration does too. One correction for all of them can follow.

**Copies that the objects did not have at HEAD** (each object compared with its HEAD object). They are inline functions of the shared classes that the rows use now, all pick-any. Those with a home in Fable.exe were compared with it byte by byte, all equal: `CBasicString<char>::operator==` 0x004A93C0 and 0x004115A0, `Compare` 0x00411570, `CCharString::GetLength` 0x00403A00 and `GetAsCharArray` 0x00403A10, `~vector<CScriptThing>` 0x008AC970, `vector<CScriptThing>::operator[]` 0x00CD1FB1, `IsBulletTimeActive` 0x00419680, `SetCurrentInterpolateInfo` 0x00B31D10. The others have no home: accessors, and parts of the STLport vector.

**Tests.** The tests of 0x009BF160 and 0x009BF220 link the row's object, so their class has the original name now; their checks are unchanged. The other tests are as they were.

**Other names.** The names of `g_EmptyCString` 0x0143BB3C, `CODA_Buffers` 0x0143BC00 and `CODA` 0x0143BB58 are the landed names of their initializer rows; the kit does not judge them.

**Tracker moves.** The seven `_$E2` rows go from "split_unknown" to "standin". `_$E2` is the name the compiler gives to every exit destructor; the tracker counts such a name as a stand-in because no PDB has it as the name of one address. The 55 rows of C_ATEXIT_1 were booked the same way. There is no better name, and each of them has one name now instead of two.

**Old table lines that stay.** The builder keeps five lines of old spellings because the text census finds the short name in another file: `CCharString::SaveToFile`, `g_CCharStringInstanceCount`, `CreateSymbolMap`, and `GenerateHeaderFile`, which is also the right name of another function (0x00AE8680). `LEFT.tsv` has them.

## Left out
- 0x00AE8810 still calls 0x00998570 by the helper name `GetRelativePathName`; the PDBs have `CAFile::GetRelativeFilePath`. That needs a new line in `CAFile.h`; it goes into the next kit, which changes this header anyway.
- 0x0122AAA0 (exit destructor of `CNavigatorExternalInterface::AgentLists`): its initializer 0x01224320 defines the list with a stand-in type. Both go together with the right type into a later kit.
- 0x00DCDF60 0x00E3AC70 0x00F058D0: equal only when `Compare` is kept out of line, and then their copy of `operator==(const char*)` differs from the home 0x004115A0.
- 0x00D1CAC0: with the shared vector the function comes out different.
- 0x004316CF 0x004636CF: need `operator<` of the string class in the shared header.

## Landing
- Queue subject: `land: 57 rows call functions and read variables by their original names (E4_CALLS_2)`
- Body: `The rows use the names of the PDBs, through the shared classes. 17 of them get their own original name. No function byte changes.`
