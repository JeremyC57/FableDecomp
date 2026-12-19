# MC4_SND_2: CSoundManagerLH atmos, fader, command and reverb slots, plus three CSoundEmitterLH flag getters (missing-code kit)

Nine more vtable slots of the sound module had no manifest row. Each now has a row and a byte-matching source on the shared headers
landed with MC4_SND_1 (`engine/CSoundManagerLH.h`, opt-in `FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM`, and the `engine/LHA_*.h` interfaces).

| Address | Slot | Row | Grade (local) |
|---|---|---|---|
| 0x00A3EA20 / 0x00A3EA80 | 47 / 48 | CSoundManagerLH::GetGainFader / GetInstantGainFader | RELOCATION_MATCH |
| 0x00A3EAE0 | 43 | CSoundManagerLH::SendLibCommand | RELOCATION_MATCH |
| 0x00A3E920 | 42 | CSoundManagerLH::StopAllAtmos | RELOCATION_MATCH |
| 0x00A3E850 | 36 | CSoundManagerLH::InitAtmos | RELOCATION_MATCH |
| 0x00A3E6A0 | 29 | CSoundManagerLH::SetReverbParameters | MATCH |
| 0x00AAB9D0 / 0x00AAB9E0 / 0x00AAB9F0 | 18 / 19 / 20 | CSoundEmitterLH::Is3D / IsPlaying / IsActive | MATCH |

## Names
- The member names are the slot names in engine/CASoundManager.h / engine/CASoundEmitter.h (Anniversary 360 PDB publics at the same slots).
  The LH classes are in no PDB set, so every row has a descriptive line. Is3D is a style name: no source names it.
- NAME_FIXES (two landed callee spellings this kit's TUs reference under their proven/header names):
  0x00C087B0 `?Init@T@@QAEPAU1@XZ` -> `??0CInitialiseAtmosOptions@LHA@@QAE@XZ`, and 0x00A3F900 `?GetFlagsAt@CGameMapInterface@@UAEJMM@Z` ->
  `?GetAtmosphereIndexAt@CGameMapInterface@@UAEIMM@Z` (the HEAD header's slot-1 spelling).

## Header
- engine/CSoundEmitterLH.h: a guarded, add-only opt-in `FABLE_RETAIL_CSOUNDEMITTERLH_FLAG_GETTERS` (the three getters). The two existing asserts below it
  are pinned with FABLE_STATIC_ASSERT_AT to their old line numbers.

## Landing
- Base commit: see logs/GATED_AT.txt.
- Queue subject: `land: MC4_SND_2, nine CSoundManagerLH and CSoundEmitterLH slots get byte-matching rows (missing-code kit MC4_SND_2)`
- Body: `Nine sound-module vtable slots that no row reproduced now land on the shared sound headers (MATCH / RELOCATION_MATCH, tests PASS). They are the atmos start and stop, the two gain-fader getters, the debug command, the reverb parameter copy and the emitter's three flag getters. The names are the Anniversary slot names, each with a descriptive line. One guarded add-only opt-in in CSoundEmitterLH.h; NAME_FIXES respells two landed callees.`
