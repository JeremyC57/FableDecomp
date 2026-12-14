# g02 name choices (for the coordinator's review at landing)

Evidence for all of them: `../../2026-12-14_csoundevent_slots/NAME_REVIEW.md` and its `evidence/` (the `LHA::CEngine` records of Ego_r.pdb
and FableWin.pdb, and which event slot each `Event*` method calls). No source names the CSoundEvent members themselves, so every
spelling below is a best-evidence name with a `descriptive_names.tsv` line (basis `style`) that records the PDB name it stands for.

| Address | Was | Now | PDB name it stands for | Why this spelling |
|---|---|---|---|---|
| 0x00C21000 (slot 3) | `SetPlaybackParameter(mgr, float)` | `SetUserPitch(mgr, float)` | `EventSetPitch` | Overload of the landed `SetUserPitch(float)` it forwards to, exactly as slot 2 `SetUserGain(mgr, float)` is of `SetUserGain(float)`. No collision. |
| 0x00C21380 (slot 9) | `GetGain(mgr, long*)` | `GetPosition(mgr, long*)` | `EventGetPosition` (`float (unsigned, int&)`) | The PDB stem, no collision (`GetPlaybackPosition(mgr, SSamplePlaybackPosition*)` is the member it reads). The parameter stays `long*` as landed; the PDB's `int&` is the engine method's, and libpk's own types are `long` throughout. |
| 0x00C20FD0 (slot 1) | `ResetLevel(mgr)` | `EventStop(mgr)` | `EventStop` | The stem `Stop(CSoundEventManager*)` is the landed non-virtual 0x00C21620 (the final clean-up that returns the event to its pool; 4 landed binders). A virtual and a non-virtual with one parameter list cannot share the name, so the slot takes the engine method's full name. |
| 0x00C20DF0 | `RestartPlayback(mgr)` | `StopPlayback(mgr)` | `EventStop` (reached through slot 1) | It is the stop request: priority 1, stop listening, the active player's slot 4, else the stored position marked finished. `Stop` is taken (above); `StopPlayback` says what differs from 0x00C21620, which tears the event down. |
| 0x00C21010 (slot 4) | `ResetPlaybackState(mgr)` | `EventRelease(mgr)` | `EventRelease` | The stem `Release(CSoundEventManager*)` exists as a non-virtual of `CPooledResource`, which shares this slot prefix; with the full engine name the slot can later be spelt the same in all three classes. |
| 0x00C20C10 | `IsAudible(mgr)` | `IsPlaying(mgr)` | none (used by `EventGetState`) | It tests the playback position, not a gain. `EventGetState` reports `E_STATE_INVALID` when it is false; the landed `IsPlayingVirtual()` / `IsPlayingPhysical()` (the PDB's `E_STATE_PLAYING_VIRTUAL` / `_PHYSICAL`) are the same family. |
| 0x00C20FE0 (slot 11) | `QueryAudible(mgr)` | `QueryPlaying(mgr)` | none | The virtual that forwards to `IsPlaying`; the landed `Query` prefix is kept so the two differ. |

The same slot names are applied to `CSoundEventGroup` (declared beside `CSoundEvent` in `libpk/CSoundEventGroup.h`; its two vftable
emitters 0x00C29EB0 / 0x00C29F50 now reference `?EventStop@CSoundEventGroup@@...` etc.; those slot symbols have no binding line, as at HEAD).

## Left in NAME_FIXES (not applied)
| What | Why |
|---|---|
| `CPooledResource` slots 1, 3, 4 (`ResetLevel`, `SetPlaybackParameter`, `ResetPlaybackState` in `libpk/CPooledResource.h`, defined by five tests) | a header outside the CSoundEvent / CSoundEventManager headers (coordinator's rule). The same three spellings fit without collision. |
| slot 10 `GetPlaybackKind(mgr)` 0x00C213B0 -> `GetState` and its target `GetPlaybackKind()` 0x00C206E0 | one source (`EventGetState` returns its value); the pair needs two spellings |
| slot 7 `ApplyPan` -> `SetPan`, slot 5 `Set3DPosition` -> `Set3DPos` | cosmetic PDB stems of the callers |
| the player interface `CEventPlayer` (slot 4 `Update` is the stop request, slot 3 `Release`) | libpk/CVirtualPlayer.h, descriptive, not examined here |
| manager slots 19, 21, 27, 30 (0x00C123B0, 0x00C12460, 0x00C11520, 0x00C125E0) | see g01 README: their header virtuals and binders need respelling |
