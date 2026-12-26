## Per address: which rows still have another name after this kit?
| address | name | rows that still have another name |
|---|---|---|
| 0x00411570 | `CBasicString<char>::Compare` | 0x006D41F0 0x008330D0 (C), 0x00787F29 (released by B); 0x00DCDF60 0x00E3AC70 0x00F058D0 (free, tried, see "Left out") |
| 0x008AC970 | `~vector<CScriptThing>` | 0x00E05360 (C), 0x00D1CAC0 (see "Left out"), 0x00D19AF0 (free, calls it `Destroy`) |
| 0x0098E690 | `~CThreadedFileManager` | 0x00991330 (C) |
| 0x009A7B70 | `~CBankFileManager` | 0x009AC870 (C) |
| 0x009BEF80 | `CDisplayManager::SetViewport` | 0x00B89140 (free, other parameter type) |
| 0x009D68A0 | `CBankFileAsyncData::DiscardAsyncData` | 0x00BF38F0 (free, local pointer class) |
| 0x00AE8980 | `CParticleEmitterDatabase::OpenBank` | 0x004174F1 (without the namespace; released by B) |
| 0x0129AAF4 | `CCharString::NullChar` | 0x00404720 0x005DCF70 0x00995F50 0x009EB2C0 0x009EB590 (C), 0x00A63DB0 (free) |
| 0x0129BA40 | `GD3DFormats` | 0x009BFB30 0x009C02D0 0x009E3820 (C) |
| 0x013B8384 | `GPRenderManager` | 0x004022B0 0x004179EE 0x0069E980 (C) |
| 0x013B8388 | `GPInputManager` | 0x00651B04 (C) |
| 0x013B8648 | `GOnlyBuildStaticMaps` | 0x00402510 (C) |
| 0x013B86A0 | `CMainGameComponent::PMainGameComponent` | 0x00542140 0x0095F9A0 (C) |
| 0x013BC870 | `CThreadedFile::Manager` | 0x0098F0E0 (C) |
| 0x013BD800 | `CCharString::NoStrings` | 0x0099EBF0 0x0099ED10 (C) |
| 0x013CA828 | `GDefStringTable` | 0x005DCF70 (C) |
| 0x013CB508 | `CRenderStateCaptureBlock::StateManager` | 0x00B870A0 (C), 0x00BAD2E0 (free, local view class) |

The other addresses of the table have no other name left.
