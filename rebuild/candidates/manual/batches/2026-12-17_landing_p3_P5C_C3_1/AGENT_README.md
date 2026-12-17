# P5C_C3_1: thirteen two-spelling data globals take one name each (agent C, PLAN5 round 3), 13 tracker moves

C3 records from `plan5/assign/c/C3_unknown_data.tsv` whose spellings are all identifiers (the lane screen `c3/cand2.tsv`).
Before this kit, each global had two spellings across its landed binders. Following the round-3 ruling on C3 targets, each takes
one name: a PDB name where one exists, else the spelling with the most binders. Binder counts come from the current-hash census
entries and are cross-checked against a source grep for the `0x<addr>` comments.

| datum | new spelling | basis | binders respelt |
|---|---|---|---|
| 0x01375445 | `?g_bProgressDisplayEnabled@@3_NA` | most binders, 2 v 1 | 0x00499D90 |
| 0x01375749 | `?AllowSneakAtAnySpeed@NGlobalConsole@@3_NA` | one PDB (Ego_d) | 0x006AB5D0, 0x00747DA0 |
| 0x01375CDC | `?GInitialFadeAllowedToBeActive@@3_NA` | one PDB (Ego_d) | 0x00434C00, 0x00434C90, 0x00434CD0, 0x00435530 |
| 0x01384494 | `?g_LevitationOffset@@3VC3DVector@@A` | 1-1 tie (case only), the data_vas bound spelling | 0x007F8300 |
| 0x0138D2D8 | `?g_HornetDiveBombRange@@3MA` | 1-1 tie, the assigned target | 0x0095AB50 |
| 0x013B7C8C | `?g_hConfigDetection@@3PAUHINSTANCE__@@A` | 1-1 tie, the definer's spelling (0x004017B0) | 0x00401B20 |
| 0x013B89C0 | `?g_bSaveLoadFailed@@3_NA` | most binders, 4 v 1 | 0x00499D90 |
| 0x013B89D3 | `?g_bProgressDisplaySuppressed@@3_NA` | most binders, 4 v 1 | 0x00499D90 |
| 0x013BAD24 | `?g_HeroIdleParticleDelay@@3JA` | the only non-placeholder spelling | 0x0121EC90 (`_$E1` definer) |
| 0x013CA7D8 | `?g_bLoadBinaryDefinitions@@3_NA` | most binders, 2 v 1 | 0x009B0AC0 |
| 0x013CAA70 | `?g_allocatorLock@@3PAEA` | most binders, 13 v 2 | 0x009F2550, 0x009F2660 |
| 0x013CAAB0 | `?g_GraphicsMemoryBytes@@3KA` | most binders, 3 v 1 | 0x009F2870 |
| 0x013D2D64 | `?g_MinGoalDistance@@3MA` | the only non-placeholder spelling | 0x01224430 (`_$E1` definer) |

**The two Ego_d names, for the coordinator's ruling (are they pinned?):**
- **0x01375749:** the binder relocations 0x00747DA0 CTCStealth::FrameUpdate and 0x006AB5D0 CThingPlayerCreature::GetCurrentMaxMovementSpeed read the byte.
  - When it is set, FrameUpdate keeps sneaking while the hero jogs (HeroState 4) and starts sneaking at any speed.
  - The slot sits between the landed NGlobalConsole bools 0x01375748 GDefaultToUsingPhysicsInCutsceneAnimations and 0x0137574A AllowCreatureActionRepulsion.
- **0x01375CDC:** 0x00434CD0 CDisplayEngine::SetAboutToRun sets InitialFadeActive only when the byte is set.
  - StartScreenFadeOut, EndScreenFadeOut and DoRender's inline EndScreenFadeOut copy clear it together with InitialFadeActive.
- **The pin is a binder relocation plus behaviour:** neither name has an initializer datum.
  - DECISIONS.tsv gives both a PDB basis (empty), so they carry no DESCRIPTIVE line.
  - If you rule them not pinned, give both a `best-evidence:` basis and a DESCRIPTIVE add. The moves then become agree_descriptive.
- NGlobalConsole::AllowSneakAtAnySpeed is declared as a row-local `namespace NGlobalConsole { extern bool ...; }`, as the landed CombatParticleEffects rows do; `engine/NGlobalConsole.h` is not touched.

- **DECISIONS.tsv:** decisions_check `--pending --rows rows.txt`: all pass.
  - 0x0138D2D8 first took the writer's spelling (g_WaspQueenCircleRadius); that failed COVERAGE against the assign rows_touched.
  - On the 1-1 tie, the kit takes the assigned target instead.
- **DESCRIPTIVE.tsv:** 11 adds, one for each best-evidence name. No line is left on an old spelling.
- **TABLE_CHANGES:** 15 deletes of the old spellings and 2 adds (the Ego_d names).
  - `?g_InitialFadeActiveMirror@@3_NA` is deleted by hand, where respell_batch had rewitnessed it to 0x00435530.
  - The reason: 0x00435530 CDisplayEngine::DoRender references it only from its inline EndScreenFadeOut COMDAT, which the census does not pair.
  - The kit respells that copy by hand, with an owner line, a RENAME.tsv line and an HDR_AS_HEAD line, since DoRender's HEAD text already fails strict headers.
- **0x0121EC90** gains a `// Leaf: _$E1` line: its leaf had been read from the old global's name.

**Built with:** `respell_batch.py prep` / `build` at 756330e53e. The edits come from one script (lane `c3/edit.sh`: whole-word renames in 16 row sources and 8 tests, and the NGlobalConsole namespace declaration in 0x006AB5D0 / 0x00747DA0), plus the DoRender hand respell. **16 rows proven** by objeq_rename.

**Tracker moves: 13** (EXPECTED_MOVES = dry run; respell_batch predicted 1, and its FINDINGS.tsv predictions are superseded by the dry run):
- 0x01375749, 0x01375CDC: split_unknown -> agree_pdb;
- 0x01375445, 0x01384494, 0x0138D2D8, 0x013B7C8C, 0x013B89C0, 0x013B89D3, 0x013BAD24, 0x013CA7D8, 0x013CAA70, 0x013CAAB0, 0x013D2D64: split_unknown -> agree_descriptive.

No record moves backward. The `_$E1` definers 0x0121EC90 and 0x01224430 stay standin: their datums are agree_descriptive, not agree_pdb.

Per kind: C3 identifier records: 13 passed, 0 failed, 1 left (0x0143BC7C). The other C3 records (literals, statics) are not opened.

## Gate

Gated at 17c9baf044 (third gate): **KIT_P5C_C3_1_GATES_PASS** (`logs/land_check.log`).
- Gate 1: regrade 14 / 16 (0x0121EC90 LEAF_MISMATCH; 0x00435530 HEADER_POLICY at HEAD).
- Gate 2: objeq_rename 0x00435530 had no map line.
- Both are fixed above.

| Step | Result |
|---|---|
| 1 | include_gate: 24 changed paths, 0 includer lines; placeholder_gate 0 new; header policy 0 gained warnings |
| 3 | 17 table lines; multi-target 44 -> 44; 11 descriptive lines added |
| 3d / 3b | 15 symbols lose their last address (the old spellings), all cleared; residual binders 0 |
| 4 | regrade **16 / 16** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf; 12 HDR_AS_HEAD rows) |
| 5 | pk_all EQ 32, NOADDR 226, NEQ 0 gained (8 NEQ copies the HEAD objects also have, unchanged) |
| 6 / 6b | vtgate2: 2 objects with a vftable, 2 OK; strong-definition 0 clashes (6 HEAD debt); 0 new selves |
| 7b | owner link: LNK2005 / LNK1169 lines 2 on both sides, 0 gained (HEAD debt) |
| 8 | moves **13**, expected 13 |
| 9 | UNMATCHED_ROWS drops 0; T3_PORT_QUEUE +1 (T3_ADD.tsv) |

## LEFT / T3

- **0x0143BC7C** (`g_bUseSimd` / `g_cpuHasSSE`): left.
  - Its binder 0x00C52E40 is RESERVED (Codex, C9 libpk).
  - The Ego_d `GEnableSIMD` is already bound at 0x013D2880, so it is no candidate here.
- **T3_ADD (RD_2 ruling):** kPi 0x0128F604 / kMinusPi 0x012B1EB8 by the RD_1 literal route.
  - 2 moves, so they ride with the next kit that touches libpk/CFader.h or those TUs.
  - 12 of the 15 binders are RESERVED for Codex.
- **FINDINGS.md:** the RD_2 probe of 0x00B314E0, for FINDINGS_LOG. 0x00B314E0 keeps its three named constants, and the RD_1 T3 line stands.

## Known

- SHARED_ROWS: none of the respelt rows is listed. 0x00402510 (lanes A, C) already binds the chosen 0x013CA7D8 spelling and is not touched.
- No row is in RESERVED.tsv. No pending kit (pending/*/FILES.tsv, OWNERS.tsv, DECISIONS.tsv) holds one at 756330e53e.
- The row file name `staticinit_gscaled013bad24_0121ec90.cpp` and the manifest name of 0x0121EC90 keep the old placeholder: sources are never renamed. That is Phase P work.

## Landing block

- Queue subject: `land: P5C_C3_1, thirteen two-spelling data globals take one name each (2 Ego_d names, 11 best-evidence), 16 rows, 13 tracker moves`
- Body: `PLAN5 C3 identifier records: each global's binders take one spelling, the Ego_d name where one exists (NGlobalConsole::AllowSneakAtAnySpeed 0x01375749, GInitialFadeAllowedToBeActive 0x01375CDC), else the spelling with the most binders (11 descriptive lines). 16 binder rows respelt (objeq_rename), 15 old spellings deleted. 0x0143BC7C left (Codex binder). Carries the RD_2 probe finding and the kPi / kMinusPi T3 line. Gated at 17c9baf044: 13 moves = expected.`
