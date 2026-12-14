# CSoundEvent names: what the search found, what is decided here, and what is proposed (2026-12-14)

## 1. Search for original names (all four slot functions and the four landed names in question)

| Source | Result |
|---|---|
| `ghidra_out/egor_pdb_names.tsv`, `fablewin_pdb_names.tsv`, `egod_pdb_names.tsv`, `egod_pdb_func_names.tsv`, `egod_carved_names.tsv`, `egor_publics_noproc.tsv`, `fablewin_publics_noproc.tsv` | 0 lines with `CSoundEvent@@` / `CSoundEvent::`; 0 lines with ResetLevel, QueryAudible, SetPlaybackParameter, SetUserGain, SetUserPitch, RestartPlayback or IsAudible |
| `ghidra_out/struct_layouts_egor.tsv` | no CSoundEvent record (libpk types are not in the PDBs) |
| `refs/fse_api_manifest.json` | 0 hits for any of the tokens or the class |
| Retail strings (`strings -n 5 Fable.exe`) | 0 hits for the tokens. `), user gain(` and `, base gain(` exist (Describe 0x00C21040 prints them) |
| GameCODA SDK tree (`$S/sdk/gamecoda`) | 0 hits |
| **Ego_r.pdb and FableWin.pdb type records of `LHA::CEngine`** | **found: the public engine interface the libpk manager implements, with every method name and vftable offset** (below) |

So no source names the four functions themselves. The PDB type records name their **callers**.

## 2. The new evidence: `LHA::CEngine` (two PDBs) names the manager methods that call each event slot

`evidence/LHA_CEngine_Ego_r_types.txt` (LF_CLASS 0x62CC0, field list 0x62CBF) and `evidence/LHA_CEngine_FableWin_types.txt` (same methods at the
same vftable offsets). The class has 37 virtual slots (offsets 0..144); the retail manager vftable 0x012B2748 has 37 entries. Three slots
of that table are already landed under their `LHA::CEngine` names (offset 8 EnableHRTFHemisphereMirroring 0x00C10A90, offset 36
SetOutputConfig 0x00C10D40, offset 56 PlayEvent 0x00C12E50; their `descriptive_names.tsv` lines cite the same records), which anchors the
table to the class.

`evidence/MANAGER_SLOTS.tsv` (read from Fable.exe with `tools/pe.py`): each `Event*` method looks the handle up (0x00C21E20) and calls
one slot of the found object's vftable. For a CSoundEvent (vftable 0x012B3674) that is:

| `LHA::CEngine` method (offset) | Manager function | Event slot called | Event function | Landed / table name today |
|---|---|---|---|---|
| `void EventStop(unsigned)` (88) | 0x00C11330 | 1 | 0x00C20FD0 -> jmp 0x00C20DF0 | `ResetLevel` -> `RestartPlayback` |
| `void EventRelease(unsigned)` (92) | 0x00C114B0 | 4 | 0x00C21010 | `ResetPlaybackState` |
| `void EventSetPan(unsigned, float)` (96) | 0x00C115D0 | 7 | 0x00C21360 | `ApplyPan` |
| `void EventSetGain(unsigned, float)` (100) | 0x00C113B0 | 2 | 0x00C20FF0 -> 0x00C20C80 | `SetUserGain` -> `SetUserGain(float)` |
| `void EventSetPitch(unsigned, float)` (104) | 0x00C11430 | 3 | 0x00C21000 -> 0x00C20C50 | `SetPlaybackParameter` -> `SetUserPitch(float)` |
| `void EventSet3DPos(unsigned, const LHA::CVector&)` (108) | 0x00C11520 | 8, then 5 | 0x00C21330, 0x00C212F0 | `GetPositionFlag`, `Set3DPosition` |
| `float EventGetPosition(unsigned, int&)` (112) | 0x00C11650 | 9 | 0x00C21380 | `GetGain` |
| `int EventGetState(unsigned)` (116), `E_EVENT_STATES` = INVALID -1, WAITING 0, PLAYING_VIRTUAL 1, PLAYING_PHYSICAL 2 | 0x00C11C00 | 11; if false slot 1 and return -1; else 10 | 0x00C20FE0 -> jmp 0x00C20C10; 0x00C213B0 | `QueryAudible` -> `IsAudible`; `GetPlaybackKind` |

What this proves about the names in question:
- **0x00C21000 / 0x00C20C50** carry the pitch (`EventSetPitch`). `SetUserPitch` is confirmed for 0x00C20C50; `SetPlaybackParameter` is vaguer than the evidence.
- **0x00C20FF0 / 0x00C20C80** carry the gain (`EventSetGain`); with the retail string `user gain(` the name `SetUserGain` is confirmed twice.
- **0x00C21380** returns a float and writes an int: the signature of `EventGetPosition(unsigned, int&)`, which calls it. Its body returns
  `Fraction` and stores `LoopsRemaining` of the playback position. `GetGain` is contradicted; it is the position getter.
- **0x00C20DF0** is what `EventStop` reaches: it sets priority 1, stops listening, asks the active player (slot 4) or marks the stored
  position finished (fraction 1.0, no loops). It restarts nothing. `RestartPlayback` and `ResetLevel` both misdescribe it.
- **0x00C20C10** is the "still playing" test (`LoopsRemaining != 0 || Fraction < 1.0`): `EventGetState` returns `E_STATE_INVALID` and stops
  the event when it is false, and `CheckExisting` 0x00C11230 frees the event on the same condition. It tests no gain. `IsAudible` is contradicted.
- The states `IsPlayingVirtual` / `IsPlayingPhysical` (landed, descriptive) agree with `E_STATE_PLAYING_VIRTUAL` / `E_STATE_PLAYING_PHYSICAL`.

## 3. Decided in this hand-back

| Address | Name here | Why |
|---|---|---|
| 0x00C20DF0 | **`?RestartPlayback@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z`, one name** | The `ResetLevel` line of `self_symbols.tsv` (line 23018) is the pre-landing measurement; landing 9ef4a61a93 relanded the row as `RestartPlayback` and appended a later line. The file is append-only (214 addresses have more than one line), the tracker and pk_all take the last line, the row's `// Leaf:` and its only table binding (witness 0x00C11230) say `RestartPlayback`, and the tracker shows one spelling. `SELF_SYMBOLS_REMOVE.tsv` deletes the stale line so the file no longer shows two names. The source file is still called `CSoundEvent_ResetLevel_00c20df0.cpp` (file name only). |
| 0x00C20FD0, 0x00C20FE0, 0x00C20FF0, 0x00C21000 | the names the shared header, the tables and `descriptive_names.tsv` already carry (`ResetLevel`, `QueryAudible`, `SetUserGain`, `SetPlaybackParameter`) | The rows land without a rename, so no declaration, vftable emitter or test outside the unit changes. Their descriptive lines now cite the `LHA::CEngine` evidence. |
| 0x00C20C10 `IsAudible`, 0x00C21380 `GetGain`, 0x00C20C50 `SetUserPitch` | unchanged | `SetUserPitch` is confirmed. The other two are rename candidates (section 4), not renamed here. |

Codex's suggestions (RequestPlaybackRestart, QueryPlaybackPending, HasPlaybackRemaining, GetPlaybackProgress) are not adopted: they are
guesses with no source, and the PDB vocabulary above is better evidence for any new spelling.

## 4. Proposed renames, NOT applied (`NAME_FIXES.tsv`)

Why not applied here: every one of them changes a virtual declared in `libpk/CSoundEventGroup.h`, and 13 landed tests and one test fixture
outside the unit define controllers for the same-named virtuals of CSoundEvent, CSoundEventGroup or CPooledResource (tests of 0x00C11230,
0x00C11520, 0x00C12E50, 0x00C29DC0, 0x00C26500, 0x00C26520, 0x00C26550, 0x00C26560, 0x00C266E0, the Unwind funclets 0x012114F4, 0x0121154E,
0x012117A5, 0x012117AD, and `PositionalAudioManagerFixture.inc`). Those rows are outside the CSoundEvent window and inside the address set of the Codex
pass 33 naming work, which another agent holds. A rename therefore has to be one coordinated group over the header, the unit, the window
rows, the constructor row's slot view and those tests.

| Address | Today | Proposed | Evidence class |
|---|---|---|---|
| 0x00C21000 (slot 3) | `SetPlaybackParameter(CSoundEventManager*, float)` | `SetUserPitch(CSoundEventManager*, float)` (overload, as slot 2 is of `SetUserGain`) | two sources: `EventSetPitch` calls the slot (Ego_r + FableWin), the body forwards to the landed `SetUserPitch(float)` |
| 0x00C21380 (slot 9) | `GetGain(CSoundEventManager*, long*)` | `GetPosition(CSoundEventManager*, long*)` | two sources: `float EventGetPosition(unsigned, int&)` calls the slot and has its shape; the body reads the playback position |
| 0x00C20DF0 + slot 1 0x00C20FD0 | `RestartPlayback` / `ResetLevel` | a `Stop` pair (`EventStop` reaches both). Blocked by the landed `Stop(CSoundEventManager*)` at 0x00C21620, which is the final clean-up (returns the event to the pool) and would need a new name first | one source for the meaning; the spellings need an owner / coordinator choice |
| 0x00C20C10 + slot 11 0x00C20FE0 | `IsAudible` / `QueryAudible` | an `IsPlaying` pair | one source for the meaning (EventGetState, CheckExisting); spelling is a choice |
| 0x00C21010 (slot 4) | `ResetPlaybackState` | `Release` (`EventRelease` calls it; the body calls the player's `Release`) | two sources; landed unit member, same header problem |
| 0x00C213B0 (slot 10) | `GetPlaybackKind` | `GetState` (`EventGetState` returns its value) | one source |
| 0x00C21360 (slot 7), 0x00C212F0 (slot 5) | `ApplyPan`, `Set3DPosition` | `SetPan`, `Set3DPos` (PDB spellings of the callers) | one source each; cosmetic |
| manager 0x00C11330, 0x00C114B0, 0x00C115D0, 0x00C113B0, 0x00C11430, 0x00C11520, 0x00C11650, 0x00C11C00 | placeholders (`CInventory_00c11330::ProcessSelection`, `Inventory_ProcessWeaponSelection_00c113b0`, `DispatchToEntry`, `SetEventPosition`, ...) | `CSoundEventManager::EventStop`, `EventRelease`, `EventSetPan`, `EventSetGain`, `EventSetPitch`, `EventSet3DPos`, `EventGetPosition`, `EventGetState` with the PDB signatures | method name and signature in Ego_r and FableWin at the slot's vftable offset: the same proof the landed `PlayEvent` 0x00C12E50 uses |

The last line is the strongest and the cheapest: eight landed rows (seven with placeholder selves) get PDB-proven method names. The other
29 slots of vftable 0x012B2748 can be named the same way from the same field list.
