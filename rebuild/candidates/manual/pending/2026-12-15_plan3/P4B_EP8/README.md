# P4B_EP8: the leftover initializer / atexit pairs (PLAN4 R1 / R1b / R2), 5 tracker moves

Two pairs close here: CLevelLoader::GlobalSectionName, a P2 datum with its binder respells, and COpinionReactionManager::AttitudeStrings, an EP3 R2 datum whose type change sits inside the pair kit. The rest of the leftover list is held: 4 T3 lines, and 3 pairs that wait for agent A's ctor homes (see below).

## Rows

**Pair 1: CLevelLoader::GlobalSectionName (datum 0x013BAB0C, initializer 0x0121E160, thunk 0x012293F0)**
- **0x012293F0 (thunk):** becomes an Option S thin row of 0x0121E160 (`#include`s its file, Leaf `_$E2`). Its oracle name becomes the two-PDB proc name `` `dynamic atexit destructor for 'CLevelLoader::GlobalSectionName'' ``. The stand-in spelling `?g_AutoTinyThunkObject_013bab0c@@3UAutoTinyThunkTarget@@A` leaves with it, since the thunk was its last binder.
- **0x004CA390 and 0x004CAA00 (binders):** CThing::ConstructFromBinarySave and ConstructFromLevelScript stop declaring the descriptive `extern CCharString g_DefaultSerialisationSectionName`. They read `CLevelLoader::GlobalSectionName` through `engine/CLevelLoader.h` as it is (the existing `FABLE_RETAIL_CLEVELLOADER` / `_GLOBALSECTION` opt-ins, the prelude 0x004CA010 of their TU uses). No header change.
  - The TU's local inline helper stays, since each object emits its pick-any body unreferenced. Ego_r's inline GetGlobalSectionName is `__fastcall`, and spelling the call through it changed that body's bytes (21 v 17: the cdecl hidden-pointer form), which failed OBJEQ_RENAME in gate run 1.
  - The descriptive table line goes; the name had no descriptive_names line.
- **Evidence:** Ego_d PUB32 `?GlobalSectionName@CLevelLoader@@2VCCharString@@A`. Ego_r and FableWin both name `dynamic initializer for 'CLevelLoader::GlobalSectionName'`, and the header cites a third source (the Anniversary test PDB).

**Pair 2: COpinionReactionManager::AttitudeStrings (datum 0x013BABD0, initializer 0x0121E480, thunk 0x012295F0)**
- **0x0121E480 (initializer):** defines the private static const array of `engine/COpinionReactionManager.h`, `?AttitudeStrings@COpinionReactionManager@@0QBVCCharString@@B`, through the header's existing `FABLE_RETAIL_GREETING_PASS23` opt-in (the prelude of the landed binder 0x00890970).
  - It was the assumed public non-const `...@@2PAVCCharString@@A` over a row-local model, and that table line goes.
  - Ruling R2 allows the type change inside the pair kit: the initializer TU has no includer or copy other than its own test, which is self-contained and unchanged.
  - The compiled `_$E1` / `_$E2` / `??_I` disassembly and the section layout are identical (`.bss` 0x48).
- **0x012295F0 (thunk):** becomes an Option S thin row of 0x0121E480, under the two-PDB proc name `` `dynamic atexit destructor for 'COpinionReactionManager::AttitudeStrings'' ``. The stand-in `?g_AutoTinyReverseLoopObjects_013babd0@@3PAUAutoTinyReverseLoopTarget@@A` leaves.
  - Its catalog label was wrong ("CFontBankStateBlock::CreateCRC"; the initializer's header comment already said so).
  - The stand-in already carried the array-end offset (+0x48) in its bytes, so LEAFEQ passes. This is the opposite case to 0x0122A460 below.
- **Evidence:** Ego_d PUB32, the spelling of every landed binder (0x00683C10 .. 0x00985F40). Both PDBs name the initializer and its atexit destructor in opinion_reaction_manager.obj.

**Not closed in this kit:** 0x0121E480 stays standin. The datum's table witness is the binder 0x00683C10, and step 4w takes witness lines only for thin rows. A delete-and-re-add of the witness cannot be applied: step 3 skips the add as already present, and 3b would flag the delete. It closes with any later kit that witnesses the datum from the initializer.

## Kit files
- `FILES.tsv`: 7 replaces (2 thin rows + tests, 2 binders, 1 initializer).
- `OWNERS.tsv`: 6 rows.
- `OPTION_S.tsv`: 2 thin rows.
- `TABLE_CHANGES.tsv`: 4 deletes (2 stand-ins, `g_DefaultSerialisationSectionName`, the `2PAV` AttitudeStrings).
- `RENAME.tsv`: 3 lines.
- `RESIDUAL_OK.tsv`: 1 line. The census matches `COpinionReactionManager::AttitudeStrings`, which every remaining binder spells `0QBV`.
- `DATUM_WITNESSES.tsv`: 2 lines, measured. 0x012295F0's row_sha1 hashes the edited initializer.
- `ORACLE_EDITS.tsv`: 2 names.
- `T3_ADD.tsv`: 4 lines.
- Logs: `logs/SCREEN8.tsv` and `logs/PRECHECK8.tsv` (the no-build screen and precheck, both clean), `logs/tracker_dry_measurement.txt`, and `logs/gate_P4B_EP8.log`.

## Gate (`logs/gate_P4B_EP8.log`): KIT_P4B_EP8_GATES_PASS

Gated at **b291f284fc**, with the shared land_check.sh. 67 s.

| step | result |
|---|---|
| 1 / 1e | include_gate: 7 changed paths, 1 includer line (0 not carried); header policy 0 gained warnings, 2 notes (the thin-row tests' local model class) |
| 3 / 3c / 3b | 4 deletes, misses 0; multi-target 44 -> 44; self_symbols at 2+ addresses 1,021 -> 1,021; residual binders 0 (1 RESIDUAL_OK) |
| 4 / 4w | 6 / 6 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf); datum witnesses 2 added |
| 5 | pk_all EQ 14, NOADDR 50, NEQ 0; owners' NEQ copies unchanged from HEAD 2; no-home pick-any copies gained 0 (0 stopping, 0 listed) |
| 6 / 6b | vtgate2: no object defines a vftable; strongdef 0 clashes, 4 HEAD debt (0x004CA390 / 0x004CAA00's PeekComponent, Transfer<bool>, TransferBinaryIn copies, unchanged), 0 new selves |
| 7c / 7d / 7b | OBJEQ_RENAME PASS x4; LEAFEQ PASS x2 (10 and 32 bytes); owner link 6 objects: LNK2005/LNK1169 lines 2 = HEAD's 2, gained 0 |
| 8 / 8b | **moves 5, expected 5**; 0 addresses gain a spelling outside EXPECTED_MOVES; T3_PORT_QUEUE lines added 4 |

- **LNK2005 (kept apart from LNK1169):** the owner link's one LNK2005 is `?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ` between 0x004CA390 and 0x004CAA00, which define it strongly. That is HEAD debt (strongdef HEAD lines, T3 plan3_S1_SIG3 family), present in HEAD's owner link too, and gained 0. Each pair's static, defined in both objects, is the known static-pair shape (nf164, CPY1); no DEBT line.
- **N1_TOOLS3 lines:** NEQ 0, bookings 0, listed copies 0.

### Tracker moves (EXPECTED_MOVES = step 8 = the dry run)
| kind | moves |
|---|---:|
| datum split_fixable -> agree_pdb (0x013BAB0C, 0x013BABD0) | 2 |
| thunk split_unknown -> agree_std (0x012293F0, 0x012295F0) | 2 |
| initializer standin -> agree_std (0x0121E160) | 1 |
| **total** | **5** |

Passed / failed / unopened by kind:
- **pairs:** 2 built, 2 passed. GlobalSectionName closes on all three addresses; AttitudeStrings closes on datum and thunk, with the initializer left open (above).
- **binder respells:** 2 rows passed.
- **R2 type change:** 1 passed (0x0121E480).
- **Held, T3 (4 lines):**
  - 0x0122A460 Behaviours (7d raw bytes: the stand-in binds 0x013BB768 at addend 0, while VC7.1 puts +0x20 in the bytes; no new acceptance).
  - CSystemRegistry::GAME_REG_KEY (the binder 0x00401FE0 needs a fable_string.h `CCharString::GetString` opt-in; a lane compile stops at C2039).
  - GBankFileManager (six spellings, U/V binders, R2 parents-first).
  - PProgressDisplay (thunk NEQ 10 v 57).
- **Held, no new line:** PEnvironmentInteraction 0x013D2E2C. Its thunk 0x0122AC30 is already on P4B_EP5's bounds / identity T3 line.
- **Held for agent A (`p4b/for_A.tsv`):** GGame 0x01228930, GInkeyBuffer 0x0122A9E0 and GScratchBuffer 0x0122A9F0.
  - Each initializer TU emits its class's ctor pick-any, against the NODUPLICATES homes 0x00413200 / 0x009F49B0 / 0x009F4A00, so a thin thunk clashes at 6b.
  - The home fix (the home as an Option S thin row of its initializer, as 0x009F49E0) turns the homes' vtgate2 from GATE2 BAD into OK (measured in the lane). Under the coordinator's sweep-scope ruling that is A's.
  - The three pairs (5 moves with GScratchBuffer's 9-binder respell) follow once the homes land.
  - GGame's T3 line rides in B's next gated kit.

## T3 (`T3_ADD.tsv`, 4 lines)
Every row and held address was grepped in T3_PORT_QUEUE.tsv. 0x004CA390 appears only as a strong definer in plan3_S1_SIG3's line (0x004CBC70), which this kit does not change. 0x0122A890 and 0x0122AC30 are on P4B_EP5's bounds line. No line is fixed.

## Landing block
- **Queue subject:** `land: P4B_EP8, the GlobalSectionName and AttitudeStrings initializer / atexit pairs with their binder and R2 respells, 5 tracker moves (PLAN4 kit P4B_EP8)`
- **Body:** `PLAN4 R1 / R1b / R2. Two stand-in atexit thunks (0x012293F0, 0x012295F0) become Option S thin rows of their initializers under the PDBs' dynamic atexit destructor names. CThing::ConstructFromBinarySave / ConstructFromLevelScript read CLevelLoader::GlobalSectionName through engine/CLevelLoader.h (was g_DefaultSerialisationSectionName), and the AttitudeStrings initializer defines the header's private static const array (was the assumed public 2PAV spelling). 4 table deletes, 2 datum witnesses, no header change. Four T3 lines (Behaviours addend, GAME_REG_KEY binder, GBankFileManager, PProgressDisplay). Gated at b291f284fc: 5 moves = expected.`
