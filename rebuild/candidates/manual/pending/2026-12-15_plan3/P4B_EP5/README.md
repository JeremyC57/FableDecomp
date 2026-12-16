# P4B_EP5: nine more initializer / atexit pairs and the binder respells that close five of them, after a screen of every thunk row

PLAN4 wave 2, agent B. Rulings R1 / R1b / R2, the coordinator's re-order (the screen first). **Tracker moves: 14**, equal to the gate's step 8.

## The screen of every remaining stand-in thunk row (no build; `logs/THUNK_SCREEN.tsv`, `logs/THUNK_SCREEN_REPOOL.tsv`)

At 40659bcfad, 302 `_$E2` table lines named a landed row that was not yet an Option S thin row. P4B_EP3's 21 were left out, so 281 were
screened with `p4b/ep0/ep0_screen.py`, each initializer compiled on its own catalog flags.
- 234 EQ.
- 47 NEQ, all length mismatches: the thunk row's catalog length is 11..84 bytes against a 10-byte `_$E2`, so the row spans more than the
  thunk. One T3 family line (below).

The EQ rows are re-pooled by the datum symbol the initializer's TU emits, matched against the census with `?A0x` hashes stripped:

| pool | rows | meaning |
|---|---:|---|
| P1 | 11 | the PDB-named datum has no other binder (one is the precedent 0x01228AF1); 3 sit at unaligned retail addresses (ruling R1c) |
| P2 | 10 | a PDB-named datum with another binder on another spelling (binder respells first) |
| P3 | 197 | the initializer's own datum symbol is not a PDB name (93 descriptive, 65 unverified, 18 placeholder, 19 compiler_std, 2 not in the census): pool (3) identity first |
| P6 | 16 | `_$E2` has no data relocation (destructor-only): one T3 family line (below) |

## What the kit carries

**P1 pairs, 6 attempted, 4 kept (the 16-byte aligned ones):**
- 0x012288B0 gIME, 0x012297F0 BUILDING_BOUNDRY, 0x0122A4C0 CShaderRenderManager::SingletonInstance, 0x0122A790 NProfileTimer::LogFile.
- The P1 datums were already agree_pdb at the tip; the census was older. So these pairs move only the thunk rows that were still split_unknown:
  0x012297F0 and 0x0122A4C0. 0x012288B0 and 0x0122A790 are already agree_std and become proper Option S units (0 moves).
- For 0x0122A4C0, the builder keeps `??1CShaderRenderManager@@UAE@XZ` (0x0098ABF0). The thunk row was its last binder, but the thin row's
  `_$E2` still binds it, so it is not deleted (`logs/ep_build.py` now checks the screen's relocation list before any last-binder delete).
- Left out:
  - 0x01228930 GGame: gate run 3 (`logs/gate_P4B_EP5_run3_strongdef.log`, `logs/STRONGDEF_run3.txt`) stopped at 6b. The thin row's object
    emits the initializer TU's pick-any `??0CGame@@QAE@XZ` against the NODUPLICATES home 0x00413200; the initializer 0x01219F00 carries the
    same copy as HEAD debt. This goes parents-first: the initializer's copy must go before its pair can.
  - 0x0122A460 CAIStateGroup_OpinionReactionRoot::Behaviours: gate run 4 (`logs/LEAFEQ_0122a460.txt`) stopped at 7d on raw bytes. The
    stand-in reached the array through a symbol at its end, 0x013BB768; the PDB static starts at 0x013BB748, so the +0x20 moves from the
    symbol into the instruction bytes. Step 4 grades it RELOCATION_MATCH. The pair needs a LEAFEQ reading of addends, so it is held.
  - 0x0122A9E0 GInkeyBuffer: the initializer file has a landed includer (0x009F49E0).
  - The 3 unaligned P1 pairs (0x0122A20A, 0x0122AE74, 0x0122AE7E) wait for P4B_TOOLS_AL (ruling R1c).

**P2 pairs with their binder respells, 5 pairs, all closing.** Each respell spells the static as its definition row (the initializer)
already defines it, which is also the name both PDBs give in `dynamic initializer for 'X'`:

| datum | static (PDB) | binder row: was -> now |
|---|---|---|
| 0x013BACB4 | `?SHOT_CREATION_DUMMY@@3VCCharString@@B` | 0x007BF000: `extern CCharString` -> `extern const CCharString` (const letter) |
| 0x013BACB8 | `?SHOT_CREATION_POINT@@3VCCharString@@B` | 0x007BF000: same (EP1's LEFT datum) |
| 0x013BACE4 | `?ST_HEAD_TURN_H@@3VCCharString@@B` | 0x00753BA0: `g_CCharString_013bace4` -> `const CCharString ST_HEAD_TURN_H` (its test's `/alternatename` follows) |
| 0x013BACE8 | `?ST_HEAD_TURN_V@@3VCCharString@@B` | 0x00753BA0: `g_CCharString_013bace8` -> `ST_HEAD_TURN_V` |
| 0x013D27E8 | `?CurrentFilename@CCRCSymbolMap@@1VCWideString@@A` | 0x00A39010 and 0x00A38670: the static moves from public to protected in their local CCRCSymbolMap models (EP1's LEFT datum); "access unproven" is corrected in 0x00A39010's header |

- `RENAME.tsv` has 6 lines; step 7c's OBJEQ_RENAME PASSes for all four binder rows, so the code is unchanged.
- `TABLE_CHANGES.tsv` deletes the five old spellings and the five stand-in thunk spellings.
- `RESIDUAL_OK.tsv` has one line, for the access-letter respell: the census step reads identifiers, and the public and protected spellings
  share one (`logs/gate_P4B_EP5_run1.log`).
- The two initializers 0x0121EBA0 / 0x0121EBC0 had no `// Leaf:` line, so strict leaf failed at HEAD (LEAF_MISMATCH). The kit adds
  `// Leaf: _$E1` (run 2). Their thin thunk rows' datum witness hashes are computed over the edited initializer files (`logs/merge.py`).
- `HDR_AS_HEAD.txt` lists six owners whose header-policy warnings already exist at HEAD: 0x00753BA0, 0x00A39010, 0x00A38670, 0x01219F00,
  0x01224100 and 0x012242F0 (step 1e: 0 gained warnings).

## Gate (`logs/gate_P4B_EP5.log`): KIT_P4B_EP5_GATES_PASS

Gated at **108121a019**, which contains P4B_EP3's landing. 181 s.

| step | result |
|---|---|
| 1 / 1e | include_gate: 25 changed paths, 2 includer lines (0 not carried), 9 `src/compiled` includes checked in exact case; header policy 0 gained warnings |
| 3 / 3c / 3d | 10 deletes, misses 0; multi-target 44 -> 44; self_symbols at 2+ addresses 1,026 -> 1,026; 10 symbols leave the tables, 0 still a live self; residual binders 0 |
| 4 | 25 / 25 MATCH or RELOCATION_MATCH with PASS (strict; the 6 HDR_AS_HEAD owners as at HEAD) |
| 4w | datum witnesses: 8 added, 1 refreshed (0x012288B0, whose old line named the stand-in hash) |
| 5 | pk_all EQ 23, NOADDR 71, NEQ 0; owners' NEQ copies their HEAD objects also have, unchanged: 3; no-home copies gained 0 |
| 6 / 6b | vtgate2 3 objects, 3 OK; strongdef 0 clashes, 3 HEAD debt; 0 new selves; no OUTSIDE lines |
| 7c / 7d / 7b | OBJEQ_RENAME PASS x13 (4 binder rows with their map lines); LEAFEQ PASS x9; owner link 22 objects: 0 LNK2005, gained 0 |
| 8 | **moves 14, expected 14**; 0 addresses gain a spelling; T3 lines added 3 |

LNK2005 and LNK1169: the unit link has 0 of each. The per-row link of each pair (`logs/pair_link_summary.tsv`) shows one LNK2005 on that
pair's static plus the LNK1169 summary, 9 of 9. This is the known static-pair shape (nf164, "one TU emits all three"); there is no booking.
Definer census (`logs/datum_definers.tsv`): each static is defined only by its initializer and its thin row (the same TU).

### Tracker moves (EXPECTED_MOVES = step 8; dry run `logs/tracker_dry_measurement_11.txt` less the two pairs taken out after it)

| kind | moves |
|---|---:|
| datum split_fixable -> agree_pdb (the 5 P2 datums) | 5 |
| thunk row split_unknown -> agree_std | 7 |
| initializer standin -> agree_std (0x0121EA40, 0x012242F0) | 2 |
| **total** | **14** |

0x0121EA20, 0x0121EBA0 and 0x0121EBC0 stay standin. Each binds something besides its datum that the tracker still reads as open; that is
not measured here.

Passed / failed / unopened by kind:
- pairs: 9 passed, 3 held (GGame 6b, Behaviours 7d, GInkeyBuffer includer);
- unaligned pairs: 3 waiting for R1c;
- binder respells: 4 rows passed.
- Unopened from the screen: P2 4 (CLevelLoader::GlobalSectionName binders 0x004CA390 / 0x004CAA00 and CSystemRegistry::GAME_REG_KEY
  binder 0x00401FE0 need the shared class headers; CCharString::NullString has 5 binders; CScriptDefinitionManager::PClass 0x00CD3EF0 is a
  type change); P3 197; NEQ 47; P6 16.

## T3 (`T3_ADD.tsv`, 3 lines)

1. **V6, ruling R7(b)**: 0x006F0C70, 0x006F0CF0, 0x00A609C0 and 0x00B2E830 are held out of STLport respells. The return type of
   `_M_lower_bound` / `_M_upper_bound`: the repo header's `_Rb_tree_node_base*` against STLport 4.6.2's `_Link_type`. It is not in the
   bytes, and there is no recorded byte reason (initial import c94bf3563e).
2. **The 47 length-mismatch thunk rows**: a bounds / identity read before any pair kit.
3. **The 16 destructor-only `_$E2` rows**: one read each.

Every datum, initializer, thunk and binder address was grepped in T3_PORT_QUEUE.tsv: no existing line names one (0x01219F00 appears only
as an example inside nf424's family text).

## Landing block

- Queue subject: `land: P4B_EP5, nine initializer / atexit pairs as Option S units plus four binder respells onto the statics' PDB spellings, 14 tracker moves`
- Body: `PLAN4 R1 / R1b / R2 after the screen of all 281 remaining stand-in thunk rows (234 EQ, 47 length mismatches). Nine thunk rows become Option S thin rows of their initializers (9 measured witness lines: 8 added, 1 refreshed); 0x007BF000 (const letter), 0x00753BA0 (two statics onto ST_HEAD_TURN_H / _V) and 0x00A39010 / 0x00A38670 (CCRCSymbolMap::CurrentFilename protected) respell onto the definition rows' PDB spellings (OBJEQ_RENAME), closing five datums; two initializers get their Leaf line. T3: V6 parked (R7(b)), 47 length-mismatch thunks, 16 destructor-only thunks.`
