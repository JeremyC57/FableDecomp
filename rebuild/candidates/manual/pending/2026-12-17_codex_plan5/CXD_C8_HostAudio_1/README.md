# CXD_C8_HostAudio_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

Twelve proposed identities across 20 records, with five dependent unwind records and three unresolved functions. The tracker has 12 split_unknown and eight standin. All 12 passed the pending check against 1063 ledger lines and kit reservation. The 44-address scan found P2:E:013 at 0122add0 and 0122ade0. No source changes, header claims, builds or measured moves.

## Listener and initialization

The two listener wrappers at 00c10fe0 and 00c110a0 convert LHA::CVector to C3DVector. Their helpers share the manager state at +8h, +14h and +20h and both call 00c1c280 through Resources at +7bch. The latter uses C3DVector::SwapYZ at 00c1c070 for the CODA position and orientation calls. The sample rate retains the unsigned self result of the internal method. The external slot 4 at 00c10ba0 returns int. Coordinate with the landed manager slots and libpk/CSoundEventManager.h and libpk/CAudioResources.h.

FableWin 70c81 with fields 70c80 and Ego_r 62d55 with fields 62d54 agree on the 30h-byte LHA::CInitialiseOptions. They give FileManager at +14h, RolloffCurve at +18h, DefaultMinDist at +1ch, DefaultMaxDist at +20h, DSWindow as void* at +24h, DebugInterface at +28h and XBoxDSPPath as const char* at +2ch. FableWin 70c7d points to 70c7c and Ego_r 62d51 to 62d50, both class LHA::CDebugInterface. Prefer these fields over TimeStep and World in the old interpretation. Preserve SoundSystem 00c094a0 and Mixer 00c096e0 signatures and resolve libpk/CSoundSystemOwner.h with their owners. CreateCodaDevice receives the path in EDX but the PC branch uses only the window. The calls at 00c33400 and 00c33470 get capabilities and defaults, 00c333e0 disables debug messages and 00c334d0 creates the device. Preserve CodaApi and AudioFiles decisions.

## Reply path

00c1d950 calls 00c1d820, 00c1d850 and 00c1d810 to supply block range and read length before passing the destination. Its current DispatchTimes name is misleading. Preserve DriverSamples and the SFileReply queue helpers in PKCQueues. 00c1df70 and CRemoteLoader::LoadDataFromRemote at 00c32060 share the callback table and one-shot mailbox pattern. The sole callback at 00c1db60 sends the reply described in libpk/PKCASyncFileReader.h. The literal at 012b32d0 reads “Cannot reply to the user mailbox”. Retain the existing table spelling from 00c32060.

The critical section destructor already has the header spelling. Its stale references include ThreadCompletion 00c14560 and 00c14630 and related unwind helpers. Reconcile P2, TriggerBase, DriverWorkers and StreamInstance contacts and refresh tracker, pending check and reservations before any source work. The two stubs and the untyped mailbox cleanup remain unresolved as specified on LEFT.

## Additional address references

- 00c10e50  `?UpdateListener@CSoundEventManager@@QAEXABVC3DVector@@00@Z`  
  one-source:00c10fe0. SetListenerSpatialData slot 12 converts the three LHA vectors to C3DVector values. This body caches position and axes at +8h, +14h and +20h, forwards them through Resources and sets bit 4 at +7c8h.
- 00c10f40  `?UpdateListenerPosition@CSoundEventManager@@QAEXABVC3DVector@@@Z`  
  one-source:00c110a0. SetListenerPos slot 13 converts the new position. This path reuses the cached axes when forwarding all three vectors to Resources.
- 00c1bd80  `?SetRolloffCurve@@YGXM@Z`  
  one-source:00c10dd0 and 00c094a0. The typed SetRolloffCurve wrapper and startup options +18h both supply a float. The body writes two to the negative curve power to 0139c974, read by distance attenuation 00c1bda0.
- 00c1beb0  `?SetDebugInterface@@YIXPAVCDebugInterface@LHA@@@Z`  
  one-source:00c094a0, FableWin 70c80 and Ego_r 62d54. CInitialiseOptions +28h holds LHA::CDebugInterface*. This stores that pointer in 0143bb38 for 00c1be90 to dispatch through slot 0.
- 00c1bec0  `?SetCaptureOutputCallback@CAudioResources@@QAEHPAVCCaptureOutput@LHA@@@Z`  
  one-source:00c10c10. Manager slot 5 forwards LHA::CCaptureOutput* through Resources at +7bch. This PC implementation returns -1.
- 00c1c030  `?GetSampleRate@CAudioResources@@QAEKXZ`  
  one-source:00c10ba0. GetSampleRate slot 4 forwards to Resources. The locked body returns the unsigned rate at +60h of the capabilities filled by 00c33400.
- 00c1c1a0  `?CreateCodaDevice@@YIPAXPAXPBD@Z`  
  one-source:00c096e0, FableWin 70c80 and Ego_r 62d54. Startup passes DSWindow and XBoxDSPPath. This PC body uses the window at descriptor +14h, derives an 80 ms buffer from the output rate and returns CODA_Create at 00c334d0.
- 00c1c820  `??1PKCCriticalSection@@QAE@XZ`  
  one-source:00c1c820 and libpk/PKCProtectionInstance.h. Retain the existing destructor spelling. The body deletes the Win32 critical section at this, consistent with cleanup inside PKCProtectionInstance.
- 012b32cc  `??_7CUserMailboxCallback@@6B@`  
  one-source:00c32060, 00c1db40 and 00c1df70. The established callback table is stored at 00c320c0, 00c1db4c and 00c1dfcc. Its only slot points at 00c1db60 and the user mailbox failure string follows at 012b32d0.
