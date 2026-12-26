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
