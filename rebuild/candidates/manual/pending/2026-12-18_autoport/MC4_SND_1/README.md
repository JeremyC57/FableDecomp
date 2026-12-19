# MC4_SND_1: CSoundManagerLH forwarding slots (missing-code kit)

Twenty slots of the CSoundManagerLH vtable 0x0129D2C4 had no manifest row. Each now has a row and a byte-matching source on the shared
header `engine/CSoundManagerLH.h` (new opt-in `FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM`).

| Address | Slot | Row | Grade |
|---|---|---|---|
| 0x00A3E3A0 | 9 | Get2DEmitter (descriptive) | MATCH |
| 0x00A3E3B0 | 11 | GetReceiver | MATCH |
| 0x00A3E540 | 44 | SetPlatform2DGain | MATCH |
| 0x00A3E560..0x00A3E600 | 19..24 | SetOutputPCMBufferCount / SampleSize / PreloadBufferCount, SetDiskByteGranularity / FrontBufferCount / BackBufferCount | MATCH |
| 0x00A3E620..0x00A3E680 | 25..28 | SetAtmosMapBlendTime, SetDistanceModelRolloff, SetAtmosSFXDampingDistance / Weight | MATCH |
| 0x00A3E760..0x00A3E7E0 | 30..34 | SetReverbLevel, SetReverbTailWaitTimeMS / FadeUpTimeMS / FadeDownTimeMS, SetHRTFHemisphereMirroring | MATCH |
| 0x00A3E980 / 0x00A3E9D0 | 45 / 46 | SetPitchFader / SetGainFader | MATCH |

## Names
- Member names: the CASoundManager slot names already in `engine/CASoundManager.h` (Anniversary 360 PDB publics at the same slots, and
  the Ego_r / FableWin `NGlobalConsole::ConsoleAudio_<Name>` commands for the setters). CSoundManagerLH is in none of the three PDB name
  sets, so every row has a descriptive line (basis: Anniversary PDB + TLC slot; Get2DEmitter: style).
- Callees: the sound system at +0x40 implements `LHA::CSystem` (FableWin TPI). Slot 3 GetAtmosSystem, 5 GetMusicSystem, 6 GetEngine
  and 7 GetMixer hand out `LHA::CAtmosSystem`, `LHA::CMusicSystem`, `LHA::CEngine` and `LHA::CMixer`. All four interfaces come from the
  FableWin TPI (names, slot order, parameter lists). Each matches the libpk table bodies the landed labels already name
  (e.g. CSoundPlayer::SetOutputPCMBufferCount 0x00C15F30 = CMusicSystem slot 7, PKCDeferredBank::SetMapBlendTime 0x00C14820 = CAtmosSystem slot 7).

## Headers
- `engine/CSoundManagerLH.h` (replace, add-only, guarded):
  - The opt-in types +0x40 as `LHA::CSystem*` and adds +0x44 Emitter2D and +0x48 Receiver (the ctor 0x00A3EF00 layout).
  - It declares the 26 forwarding overrides, including those of kit MC4_SND_2.
  - It declares `CGameMapInterface` (RTTI, vtable 0x0129D288; landed slots 0x00A3F8B0 / 0x00A3F900).
  - It `#error`s with the ATMOS_MAPS / HEADPOSITION views, which model +0x44 differently.
  - The new assert is pinned with `FABLE_STATIC_ASSERT_AT(22, ...)`.
- `engine/LHA_CEngine.h` (replace): new opt-in `FABLE_RETAIL_LHA_CENGINE_INTERFACE`, which adds the 37 LHA::CEngine slots and `LHA::CReverbParameters`.
- `engine/LHA_CSystem.h` (replace): new opt-in `FABLE_RETAIL_LHA_CINITIALISEATMOSOPTIONS_CTOR`, which declares the out-of-line default ctor (FableWin TPI).
- New headers: `engine/LHA_CMusicSystem.h`, `LHA_CAtmosSystem.h` (with `LHA::CMixerConfiguration`), `LHA_CMixer.h`, `LHA_CDebugSystem.h`,
  `LHA_CGameMap.h` (all FableWin TPI) and `engine/CReverbParameters.h` (Ego_r layout: `float Parameters[21]`).

## Shape notes
- SetPitchFader / SetGainFader compute the lowest set bit of the group mask before GetMixer (a named local). Passed inline as an argument,
  it would be evaluated after GetMixer.

## Landing
- Base commit: see logs/GATED_AT.txt.
- Kit MC4_SND_2 (the other six CSoundManagerLH slots and the three CSoundEmitterLH flag getters) builds on these headers.
- Queue subject: `land: MC4_SND_1, twenty CSoundManagerLH setter and getter slots get byte-matching rows (missing-code kit MC4_SND_1)`
- Body: `Twenty CASoundManager overrides of CSoundManagerLH (0x00A3E3A0..0x00A3E9D0) that vtables reference but no row reproduced now land as MATCH rows with tests. Names follow the CASoundManager slot names with the Anniversary 360 PDB publics (descriptive lines, 0x00A3F340 precedent). Guarded add-only opt-ins in CSoundManagerLH.h, LHA_CEngine.h and LHA_CSystem.h plus six new LHA headers from the FableWin TPI; existing asserts pinned.`
