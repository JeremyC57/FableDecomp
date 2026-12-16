# P4B_EP1: 59 static initializer / atexit pairs as Option S units (the pair pilot)

PLAN4 wave 1, agent B, item B5; ruling R1 / R1b, the route P4B_EP0 proved (landed 7b959943b4). **Tracker moves: 177** (3 per pair),
equal to the gate's step 8. Sized from the EP0 screen; the coordinator allowed 60 pairs.

## Selection: 63 candidates, 59 pairs

From the 71 EQ pairs of the EP0 screen (`pending/2026-12-15_plan3/P4B_EP0/logs/EP0_SCREEN.tsv`): minus EP0's 5, minus 0x0122A9F0 (its
initializer file has a landed includer, 0x009F4A30), minus the two 32 B CCharString-array thunks 0x012294A0 / 0x01229DF0 (a second shape,
not yet shown). That left 63; the first 60 by address were built, and the tracker dry run took 4 out, each because the datum keeps a second
spelling at **another binder row** (so the pair would only move its thunk to standin). They are LEFT for a binder respell (B7 data lines):

| datum | the static (initializer, PDB) | the other binder's spelling | cause |
|---|---|---|---|
| 0x013BAB0C | `?GlobalSectionName@CLevelLoader@@2VCCharString@@A` | `?g_DefaultSerialisationSectionName@@3VCCharString@@A` (0x004CAA00) | stand-in name at a binder |
| 0x013BACB8 | `?SHOT_CREATION_POINT@@3VCCharString@@B` | `?SHOT_CREATION_POINT@@3VCCharString@@A` (0x007BF000) | const letter (`B` v `A`) at a binder |
| 0x013BCA28 | `?GAME_REG_KEY@CSystemRegistry@@2VCWideString@@B` | `?g_RegistryKeyLocation@@3VCWideString@@A` (0x00401FE0) | stand-in name at a binder |
| 0x013D27E8 | `?CurrentFilename@CCRCSymbolMap@@1VCWideString@@A` | `?CurrentFilename@CCRCSymbolMap@@2VCWideString@@A` (0x00A39010) | access letter (`1` protected v `2` public) at a binder |

The two clean leftovers (0x013CA7DC, 0x013CAA34) replaced three of them. Pass rate: 59 of 63 attempted pairs close all three addresses
(94 %; threshold 50 %); the 4 failures are binder-side spellings, none a thunk or LNK2005 problem.

## The pairs (all graded EQ by the EP0 screen; per pair as in P4B_EP0)

Each thunk row's source is replaced in place by an Option S thin row (`// Leaf: _$E2`, `#include`s the initializer's file, no code of its
own; the header comment carries the retail bytes, the PDB names and the stand-in spellings it replaces); its test is replaced in place by a
behaviour model with the same PassPattern. The initializer is an unchanged owner. `OPTION_S.tsv` thunk -> initializer; one
`DATUM_WITNESSES.tsv` line per thunk (step 4w measured all 59); one `TABLE_CHANGES.tsv` delete per pair (the
`?g_AutoTinyThunkObject_<datum>@@3UAutoTinyThunkTarget@@A` spelling whose only binder was the thunk); one `ORACLE_EDITS.tsv` name per thunk:
the PDB proc `dynamic atexit destructor for ...`, found in both Ego_r.pdb and FableWin.pdb in objects of the same basename for all 59 (the
PDBs write a namespace-scoped static as `NGlobalConsole::`dynamic atexit destructor for 'XBPerfLogFileName''`; the builder takes either form
and keeps it only when both PDBs agree). The `Invoke_*` destructor stand-ins keep other binders (no move there). `HDR_AS_HEAD.txt` lists 6
unchanged initializer owners whose HEAD text carries header warnings (0x0121A610, 0x0121E5C0, 0x0121E5E0, 0x01223E00, 0x01223E40,
0x01223E80); they regrade as at HEAD. 52 thunks destroy a CCharString, 7 a CWideString.

| datum | static (PDB) | initializer | thunk (Option S thin row) | destructor |
|---|---|---|---|---|
| 0x013B8664 | `?GPacketFileName@@3VCWideString@@A` | 0x01219FA0 | 0x01228960 | `??1CWideString@@QAE@XZ` |
| 0x013B8668 | `?GForceLevel@@3VCWideString@@A` | 0x01219FC0 | 0x01228970 | `??1CWideString@@QAE@XZ` |
| 0x013B8670 | `?GDummyObjectFilter@@3VCCharString@@A` | 0x0121A000 | 0x01228990 | `??1CCharString@@QAE@XZ` |
| 0x013B8674 | `?GRunLUAScript@@3VCCharString@@A` | 0x0121A020 | 0x012289A0 | `??1CCharString@@QAE@XZ` |
| 0x013B86F8 | `?GDebugPlaySpeechForNarratorName@@3VCCharString@@A` | 0x0121A070 | 0x01228A00 | `??1CCharString@@QAE@XZ` |
| 0x013B86FC | `?XBPerfLogFileName@NGlobalConsole@@3VCCharString@@A` | 0x0121A090 | 0x01228A10 | `??1CCharString@@QAE@XZ` |
| 0x013B8700 | `?LastSpeechSubString@NGlobalConsole@@3VCCharString@@A` | 0x0121A0B0 | 0x01228A20 | `??1CCharString@@QAE@XZ` |
| 0x013B8704 | `?LastSpeechSymbol@NGlobalConsole@@3VCCharString@@A` | 0x0121A0D0 | 0x01228A30 | `??1CCharString@@QAE@XZ` |
| 0x013B8708 | `?GConsoleDebugString@NGlobalConsole@@3VCCharString@@A` | 0x0121A0F0 | 0x01228A40 | `??1CCharString@@QAE@XZ` |
| 0x013B877C | `?ScriptDebugString@@3VCWideString@@A` | 0x0121A310 | 0x01228B10 | `??1CWideString@@QAE@XZ` |
| 0x013B8A50 | `?MostRecentGroupQueried@CSubtitledMessage@@0VCCharString@@A` | 0x0121A610 | 0x01228DC0 | `??1CCharString@@QAE@XZ` |
| 0x013B8AE4 | `?ConsoleVarScoreboardUserName@@3VCCharString@@A` | 0x0121A6F0 | 0x01228E60 | `??1CCharString@@QAE@XZ` |
| 0x013B8AE8 | `?ConsoleVarScoreboardPassword@@3VCCharString@@A` | 0x0121A710 | 0x01228E70 | `??1CCharString@@QAE@XZ` |
| 0x013B8AEC | `?ConsoleVarScoreboardSelectedClan@@3VCCharString@@A` | 0x0121A730 | 0x01228E80 | `??1CCharString@@QAE@XZ` |
| 0x013B8AF0 | `?ConsoleVarScoreboardServerIPAddress@@3VCCharString@@A` | 0x0121A750 | 0x01228E90 | `??1CCharString@@QAE@XZ` |
| 0x013B8AF4 | `?ConsoleVarServerScoresAgent@@3VCCharString@@A` | 0x0121A770 | 0x01228EA0 | `??1CCharString@@QAE@XZ` |
| 0x013BAB2C | `?MarriageEnabledMaleVoice@CTCWife@@2VCCharString@@B` | 0x0121E1F0 | 0x01229470 | `??1CCharString@@QAE@XZ` |
| 0x013BAC18 | `?DAY_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B` | 0x0121E5C0 | 0x01229610 | `??1CCharString@@QAE@XZ` |
| 0x013BAC1C | `?NIGHT_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B` | 0x0121E5E0 | 0x01229620 | `??1CCharString@@QAE@XZ` |
| 0x013BAC58 | `?EYE_RIGHT_DUMMY_OBJECT_NAME@@3VCCharString@@B` | 0x0121E740 | 0x012296F0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC5C | `?HEAD_POS_HELPER_NAME@@3VCCharString@@B` | 0x0121E760 | 0x01229700 | `??1CCharString@@QAE@XZ` |
| 0x013BAC60 | `?MOUTH_DUMMY_OBJECT_NAME@@3VCCharString@@B` | 0x0121E780 | 0x01229710 | `??1CCharString@@QAE@XZ` |
| 0x013BAC64 | `?STRIKE_EVENT_WEAPON_START_IDENTIFIER@@3VCCharString@@B` | 0x0121E7A0 | 0x01229720 | `??1CCharString@@QAE@XZ` |
| 0x013BAC68 | `?STRIKE_EVENT_WEAPON_END_IDENTIFIER@@3VCCharString@@B` | 0x0121E7C0 | 0x01229730 | `??1CCharString@@QAE@XZ` |
| 0x013BAC6C | `?STRIKE_EVENT_START_IDENTIFIER@@3VCCharString@@B` | 0x0121E7E0 | 0x01229740 | `??1CCharString@@QAE@XZ` |
| 0x013BAC70 | `?STRIKE_EVENT_END_IDENTIFIER@@3VCCharString@@B` | 0x0121E800 | 0x01229750 | `??1CCharString@@QAE@XZ` |
| 0x013BAC74 | `?STRIKE_EVENT_RESET_COMBO@@3VCCharString@@B` | 0x0121E820 | 0x01229760 | `??1CCharString@@QAE@XZ` |
| 0x013BAC78 | `?STRIKE_EVENT_BEGIN_LEGACY@@3VCCharString@@B` | 0x0121E840 | 0x01229770 | `??1CCharString@@QAE@XZ` |
| 0x013BAC7C | `?STRIKE_EVENT_END_LEGACY@@3VCCharString@@B` | 0x0121E860 | 0x01229780 | `??1CCharString@@QAE@XZ` |
| 0x013BAC80 | `?SECONDARY_STRIKE_EVENT_BEGIN_LEGACY@@3VCCharString@@B` | 0x0121E880 | 0x01229790 | `??1CCharString@@QAE@XZ` |
| 0x013BAC84 | `?SECONDARY_STRIKE_EVENT_END_LEGACY@@3VCCharString@@B` | 0x0121E8A0 | 0x012297A0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC88 | `?STRIKE_ACTION_FINISHED@@3VCCharString@@B` | 0x0121E8C0 | 0x012297B0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC8C | `?ACTION_LATEST_START_TIME@@3VCCharString@@B` | 0x0121E8E0 | 0x012297C0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC90 | `?ACTION_PAUSE_ON_THIS_FRAME@@3VCCharString@@B` | 0x0121E900 | 0x012297D0 | `??1CCharString@@QAE@XZ` |
| 0x013BAC94 | `?NAVIGATION_TRANSITION_POINT@@3VCCharString@@B` | 0x0121E920 | 0x012297E0 | `??1CCharString@@QAE@XZ` |
| 0x013BACA4 | `?ACTION_POINT_SWAB_01@@3VCCharString@@B` | 0x0121E9A0 | 0x01229820 | `??1CCharString@@QAE@XZ` |
| 0x013BACA8 | `?ACTION_POINT_SWAB_02@@3VCCharString@@B` | 0x0121E9C0 | 0x01229830 | `??1CCharString@@QAE@XZ` |
| 0x013BACAC | `?ACTION_POINT_ADJUST_01@@3VCCharString@@B` | 0x0121E9E0 | 0x01229840 | `??1CCharString@@QAE@XZ` |
| 0x013BACB0 | `?ACTION_POINT_BED_START_NAME@@3VCCharString@@B` | 0x0121EA00 | 0x01229850 | `??1CCharString@@QAE@XZ` |
| 0x013BACBC | `?WEAPON_SCABBARD_POS@@3VCCharString@@B` | 0x0121EA60 | 0x01229880 | `??1CCharString@@QAE@XZ` |
| 0x013BACC4 | `?OBJECT_GROUP_PREFIX@@3VCCharString@@B` | 0x0121EAA0 | 0x012298A0 | `??1CCharString@@QAE@XZ` |
| 0x013BACC8 | `?MESH_LIGHT_POINT_NAME@@3VCCharString@@B` | 0x0121EAC0 | 0x012298B0 | `??1CCharString@@QAE@XZ` |
| 0x013BACCC | `?MESH_FLARE_POINT_NAME@@3VCCharString@@B` | 0x0121EAE0 | 0x012298C0 | `??1CCharString@@QAE@XZ` |
| 0x013BACD0 | `?PERFORM_ACTION@@3VCCharString@@B` | 0x0121EB00 | 0x012298D0 | `??1CCharString@@QAE@XZ` |
| 0x013BACD4 | `?CAST_FIREBALL@@3VCCharString@@B` | 0x0121EB20 | 0x012298E0 | `??1CCharString@@QAE@XZ` |
| 0x013BACD8 | `?CUT_SCENE_EVENT_PREFIX@@3VCCharString@@B` | 0x0121EB40 | 0x012298F0 | `??1CCharString@@QAE@XZ` |
| 0x013BACE0 | `?COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT@@3VCCharString@@B` | 0x0121EB80 | 0x01229910 | `??1CCharString@@QAE@XZ` |
| 0x013BACEC | `?CARRY_SLOT_LEFT_HAND@@3VCCharString@@B` | 0x0121EBE0 | 0x01229940 | `??1CCharString@@QAE@XZ` |
| 0x013BACF0 | `?CARRY_SLOT_RIGHT_HAND@@3VCCharString@@B` | 0x0121EC00 | 0x01229950 | `??1CCharString@@QAE@XZ` |
| 0x013BACF4 | `?CARRY_SLOT_PRIMARY_SHEATHE@@3VCCharString@@B` | 0x0121EC20 | 0x01229960 | `??1CCharString@@QAE@XZ` |
| 0x013BACF8 | `?CARRY_SLOT_SECONDARY_SHEATHE@@3VCCharString@@B` | 0x0121EC40 | 0x01229970 | `??1CCharString@@QAE@XZ` |
| 0x013BACFC | `?CARRY_SLOT_BELT@@3VCCharString@@B` | 0x0121EC60 | 0x01229980 | `??1CCharString@@QAE@XZ` |
| 0x013BAF5C | `?TooHeavyAnimationGroupName@CWeaponDef@@2VCCharString@@B` | 0x0121F610 | 0x0122A070 | `??1CCharString@@QAE@XZ` |
| 0x013BCA10 | `?CurrentPath@NFile@@3VCWideString@@A` | 0x01223D80 | 0x0122A4E0 | `??1CWideString@@QAE@XZ` |
| 0x013BCA2C | `?GFX_RESET_KEY_NAME@CSystemRegistry@@2VCWideString@@B` | 0x01223E00 | 0x0122A5B0 | `??1CWideString@@QAE@XZ` |
| 0x013BCA30 | `?GAME_LOCAL_MACHINE_REG_KEY@CSystemRegistry@@2VCWideString@@B` | 0x01223E40 | 0x0122A5C0 | `??1CWideString@@QAE@XZ` |
| 0x013BCA34 | `?PID_KEY_NAME@CSystemRegistry@@2VCWideString@@B` | 0x01223E80 | 0x0122A5D0 | `??1CWideString@@QAE@XZ` |
| 0x013CA7DC | `?CompiledDefDirectory@CDefinitionManager@@1VCWideString@@A` | 0x01224050 | 0x0122A6B0 | `??1CWideString@@QAE@XZ` |
| 0x013CAA34 | `?CurrentFilename@CSymbolMap@@1VCWideString@@A` | 0x01224190 | 0x0122A880 | `??1CWideString@@QAE@XZ` |

## Gate (`logs/gate_P4B_EP1.log`): KIT_P4B_EP1_GATES_PASS

At **04a686979e** (contains P4B_EP0's landing 7b959943b4 and P4B_TOOLS_DW), agent B's worktree, the kit's stub land_check.sh. 471 s.
A probe at d643e95c6a (before EP0 landed) stopped at step 4 on the 6 HDR_AS_HEAD owners; they were listed and the kit regated.

| step | result |
|---|---|
| 1 / 1e | include_gate: 118 changed paths, 0 includer lines, 59 `src/compiled` includes checked in exact case; header policy 0 gained warnings |
| 3 / 3c / 3d | 59 deletes, misses 0; multi-target 44 -> 44, none new; self_symbols at 2+ addresses 1,026 -> 1,026; 59 symbols leave, 0 landed definers or referrers |
| 3b | residual binders 0 |
| 4 | 124 / 124 MATCH or RELOCATION_MATCH with PASS (strict; the 6 HDR_AS_HEAD owners with plain headers) |
| 4w | datum witnesses: 59 added, 0 refreshed, 0 already present (`logs/DATUM_WITNESS.txt`) |
| 5 | pk_all EQ 59, NOADDR 59 (the TU-local `_$E1` in each thin row object), NEQ 0; no-home copies gained 0 |
| 6 / 6b | no vftable; 0 clashes, 0 new selves, **no OUTSIDE lines** |
| 7 / 7d / 7b | in-place kit; LEAFEQ PASS x59 (10 bytes, 2 relocations each); owner link 118 objects one per unit: 0 LNK2005, gained 0 |
| 8 | **moves 177, expected 177**; 0 addresses gain a spelling; T3 lines added 0 |

### LNK2005 (static-pair rule, ruling R1), kept apart from LNK1169

- Unit link (7b, one object per unit): 0 LNK2005, 0 LNK1169.
- Per-row link of each pair (the gate's own thunk and initializer objects, `logs/pair_link_summary.tsv`, `logs/pair_link_lnk2005.log`):
  **exactly one LNK2005 per pair, on that pair's static** (59 of 59 match the table above), and the one LNK1169 each such link ends with
  (the linker's fatal summary of that LNK2005, not a second clash). Correction to P4B_EP0's README: its per-row links also end with that
  LNK1169; EP0 grepped LNK2005 only and wrote "no LNK1169".
- Definer census (`orphan_check.py --symbols`, `logs/datum_definers.tsv`): each of the 59 statics is defined only by its initializer.
- The coordinator books one static-pair DEBT line for this kit in NAME_FIXES_QUEUE at landing.

### Tracker moves (EXPECTED_MOVES = step 8)

| kind | moves |
|---|---:|
| datum split_fixable -> agree_pdb | 59 |
| initializer row standin -> agree_std | 59 |
| thunk row split_unknown -> agree_std | 59 |
| **total** | **177** |

Passed / failed / unopened by kind: pairs 59 passed, 4 left at the dry run (binder spellings, above), 0 failed in the gate; pool (1)
unopened after this kit: the two 32 B array pairs and 0x0122A9F0 (includer). Multi-target unchanged; step 3c unchanged. N1_TOOLS3 lines:
NEQ 0, no bookings, no listed copies.

## T3

Every datum, initializer and thunk address was grepped in T3_PORT_QUEUE.tsv: none is named; no line fixed or added. The 4 LEFT datums
are B7 data respell lines for the sweep (no T3 line: each is one binder respell, not a port).

## Files

`logs/ep_build.py` (kit writer), `logs/tracker_dry_first60.txt` and `logs/tracker_dry_measurement.txt` (the two dry runs, from a
measurement copy that staged the witness lines as an oracle replace for the names14 dry check; never gated or landed),
`logs/pairs.tsv`, the gate log, DATUM_WITNESS.txt, STRONGDEF.txt, the pair link and definer census files.

## Landing block

- Queue subject: `land: P4B_EP1, 59 static initializer / atexit pairs as Option S units (the thunk row includes the initializer's TU), 177 tracker moves`
- Body: `PLAN4 ruling R1 / R1b, after P4B_EP0. 59 stand-in atexit thunk rows become Option S thin rows of their initializers, so VC7.1 emits _$E2 for the PDB-named CCharString / CWideString statics; oracle names take the PDB atexit procs (Ego_r + FableWin); 59 stand-in datum spellings leave reloc_bindings; 59 measured datum witness lines (step 4w). Per pair: datum split_fixable -> agree_pdb, initializer standin -> agree_std, thunk split_unknown -> agree_std. Static-pair LNK2005: one per pair in a per-row link, 0 in the unit link.`
