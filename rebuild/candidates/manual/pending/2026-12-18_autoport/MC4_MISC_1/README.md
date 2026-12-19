# MC4_MISC_1: seven small unrowed functions get byte-matching rows, plus a catalog fix for 0x0067C490 (missing-code kit)

| Address | Row | Grade (local) | Name basis |
|---|---|---|---|
| 0x00AAC6C0 | CCountedPointer<CSoundEmitterLH::CActiveSound>::DeleteData (Option S thin row of the ctor 0x00AAC820) | RELOCATION_MATCH | template header plus Anniversary RTTI (descriptive) |
| 0x00C3C4D0 | CVtable_012b4f74::ReportNoResources, slot 3 of the CODA buffer tables (returns C_ERR_NORESOURCES) | MATCH | style |
| 0x00C574A0 | CVtable_012b8ed4::LockChunk, the OpenAL output's FrameLock slot (returns the inline frame) | MATCH | style |
| 0x00C5EE30 | CSalOutputNull::CreateBuffer | MATCH | GameCODA SDK |
| 0x00C5CA00 | CSalSw2DVoice::MixChannel | RELOCATION_MATCH | GameCODA SDK (one source) |
| 0x00C088C0 | CParam_012b1b70::Visit, the visitor slot that purges a script host's unreferenced owners | RELOCATION_MATCH | style |
| 0x00D0EBA0 | CSpawnedFunc2<NScript::CQ_BanditCampBossBattleScript, float, CCharString>::SuspendableProcess | RELOCATION_MATCH | FableWin + Ego_r |

Also: 0x0067C490 keeps its self ??4CBlurredAttitudesDef. Its catalog Module, file names and manifest_sync label still said CCardDef. They now follow the self (CBlurredAttitudesDef_operator_0067c490), and the source moves onto engine/CBlurredAttitudesDef.h. This part was split out of the held MC4_CARDDEF_1.

## Notes
- 0x00C5CA00 calls 0x00C5C360 through its landed spelling ?MixRingBlock@CSoftwareStreamVoice@@QAEXXZ. That class name is the old stand-in for
  CSalSw2DVoice (vtable 0x012B5D70; the 0x00C5C800 row was moved off it). If that row is ever respelt, this caller follows it.
- Headers used unchanged: engine/CCountedPointer.h, engine/CSalOutputNull.h, engine/CSalSw2DVoice.h, libpk/CScriptHost.h, engine/CSpawnedFunc2.h,
  engine/CBlurredAttitudesDef.h. No header changes. The two libpk vtable classes keep row-local models, as their landed siblings do (no shared header exists).

## Landing
- Base commit: see logs/GATED_AT.txt.
- Queue subject: `land: MC4_MISC_1, seven small audio, visitor and spawned-script slots get byte-matching rows (missing-code kit MC4_MISC_1)`
- Body: `Seven small functions that no row reproduced now land as plain C++ on the existing headers (MATCH / RELOCATION_MATCH, tests PASS). They are a counted-pointer deleter, two libpk CODA output and buffer slots, the null output's CreateBuffer, the 2D voice's MixChannel, a script-host visitor slot and a spawned-script call. 0x0067C490's catalog module, file name and label now follow its existing self ??4CBlurredAttitudesDef.`
