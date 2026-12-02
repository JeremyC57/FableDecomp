# 0x00E70460 CDF_BeEvil::Main and 0x00EBE620 CVO_Woman::Main: gates (wfm4 SCRIPTS, porter WM4SCRIPTS)

## Status
**Both READY as NEW rows, on their own.** The unit has no co-rows: no landed row, header, table line or catalog label changes, so
there is no `UNITS/` run dir and no lock was taken. The coordinator lands both rows with verify_and_land on the current HEAD.

The rows in `rows/` are the wfm2 P2 rows, byte for byte (sha1 5257f9e3d5 / 21decbc79d). Only the tests are new. The hold was F-M2P2-7 /
R-WFM2P1-3: the tests modelled every collaborator locally and ran a stale copy of the body. R-WFM4-1 closes it: each test now pastes the
row text verbatim (the test file starts with the exact row file) and drives that body on the real engine classes.

**Two items stated first:**
- **Pick-any copies beside NoDuplicates owners. Both pairs are already at HEAD with identical bodies, so they are R-WFM2-DUP debt.**
  - `??1CWideScreenMagicPauseEntities@@QAE@XZ` (owner 0x00CBE0B3, a row-local struct compiled out of line, NoDuplicates) appears in both
    rows. HEAD 00cbe09a, 00d5ae70, 00d62480, 00d647f0, 00d706e0, 00d8bcd0, 00e63890, 00e64fb0, 00e6bc50, 00ed17d0, 00ed5f50 and
    00ed8680 emit identical pick-any copies. The owner body is identical too.
  - `??0CScriptGameResourceObjectMovieBase@@QAE@XZ` (owner 0x006E7B60, NoDuplicates) appears in 0x00EBE620 only. Ten of the HEAD rows
    above emit an identical copy (all except 00d647f0 and 00cbe09a).
  - Sources: `../evidence/<addr>/ownerkind.tsv` and `precedent.tsv` (the HEAD objects were compiled at this HEAD, in `work/head/wd`).
    DEBT lines are filed, and F-WM4S-1 is the owner ports.
- **The name_gate split lines are old splits, and the rows add no spelling.** The split_fixable callees are 0x004AA840, 0x004ABE90,
  0x006E7B80, 0x007E7450, 0x007E74D0, 0x0099A380, 0x0099A430, 0x0099EAE0, 0x0099EBF0, 0x00CBE2FF, 0x00F35B10, 0x0126008C and
  0x0143E90C. name_gate reads each one OK.
  - For every relocation target, the row's spelling equals the PDB spelling. Where the target is landed, it also equals the landed self.
  - Every pair is already in `reloc_bindings.tsv` (25 + 19, all `present`), and the spelling counts in sandbox A equal those in sandbox B.
  - Sources: `../evidence/target_records.tsv` and `relpairs_<addr>.tsv`.

## Final stamp
Source: `../evidence/final_stamp.log`. No landing was in progress at the start (01:01:40 UTC) or at the end (01:02:01 UTC).
HEAD did not move between the link / precedent / tracker runs (00:51–00:54 UTC) and this stamp: reloc_bindings.tsv and self_symbols.tsv
are still 00:46:29, build_candidates.ps1 and auto-re-candidates.tsv still 00:38:38, T3_PORT_QUEUE.tsv still 00:46:54, and no file under
rebuild/include or rebuild/src/compiled is newer than 00:40.
Hashes: row sha1 5257f9e3d5 / 21decbc79d; test sha1 00ed13feaa / 818fb57458.

| gate | 0x00E70460 | 0x00EBE620 |
|---|---|---|
| vland non-strict | `RELOCATION_MATCH PASS Main` (1665 bytes, no extra flags) | `RELOCATION_MATCH PASS Main` (1482 bytes, no extra flags) |
| vland strict (HEADERS, LEAF, RELOCS) | `RELOCATION_MATCH PASS Main` | `RELOCATION_MATCH PASS Main` |
| test | PASS in vland (self-contained link). Direct run: 5556 scenarios / stop points, 240 of them reach the door opening | PASS in vland. Direct run: 18432 scenarios / stop points |
| mutation control | 19 / 19 one-token mutants of the pasted body fail (`../evidence/00e70460/mutants.tsv`). Re-run 01:00:52–01:01:31 UTC with no landing in progress (`../evidence/mutants_rerun_stamp.log`); the first run overlapped the SFX landing and is not counted | 19 / 19 fail (`../evidence/00ebe620/mutants.tsv`), the same re-run |
| event coverage | the test fails unless each of the 29 event kinds occurs at least once (every branch, every speech line, every cleanup) | the same, for 26 event kinds |
| purity | genuine, row and test (`../evidence/purity.txt`); no `__asm` / `naked` / `_emit` / `volatile` | genuine, the same |
| shared headers | the row includes 18 engine headers (21 includes in all) and has no local class. The test defines no class that has an engine header (see Test design in NOTES.md) | the same (19 engine headers, 22 includes) |
| name_gate (`--test`) | PASS. Self agree_pdb (egor, fablewin); 26 name lines, all OK | PASS. Self agree_pdb (egor, fablewin); 20 name lines, all OK |
| pk_all `--leaf` | `# leaf ?Main@CDF_BeEvil@CV_DemonDoorsScript@NScript@@EAEXXZ source_a=yes`. 10 EQ, 13 NOADDR, 0 NEQ. Reach-y copies: 0x004AA840 and 0x007E74D0, both EQ at table addresses | `# leaf ?Main@CVO_Woman@CV_OracleScript@NScript@@EAEXXZ source_a=yes`. 14 EQ, 13 NOADDR, 0 NEQ. Reach-y: 0x004AA840, 0x007E74D0, 0x006E7B60, 0x006E7B80, all EQ. Every NOADDR copy is leafref n / reach n |
| definer | 37 externals. 1 strong: the leaf, NoDuplicates, with no other definer. 12 pick-any copies are landed selfs: 11 are Any + Any, plus the pause-dtor pair above | 40 externals. 1 strong (the leaf). 16 pick-any landed selfs: 14 Any + Any, plus the two pairs above |
| definer link | see below: 0 new pairs, the planted control is caught | the same |
| .drectve | n/a: no co-rows | n/a |
| table | 25 relocation pairs (reloc_identity.check, as verify_and_land records them), all already in the table; 0 NEW, 0 CONFLICT; RELOC hard 0, warn 0. No TABLE_CHANGES / HAND_TABLE_CHANGES lines, so `apply_table --dry` has nothing to apply (multi-target count untouched) | 19 pairs, the same |
| tracker | see below | see below |
| T3 | no line names 0x00E70460 or 0x00EBE620 (with or without `0x`). 39 queue lines name a relocation target; `../T3_PULL.tsv` holds 41 lines (`pull_and_restore`) | (shared file) |
| holds / claims / locks | `pending/2026-11-29_research/HOLDS.tsv` line 324 is the wfm2 test hold; R-WFM4-1 answers it, so it closes at landing. The claims are released / done (COORDINATION_CLAIMS lines 907, 924). No lock on either address | HOLDS.tsv line 325, the same |

## Definer link
The expected counts were written before the runs (`../evidence/link/link_expected.txt`). The tool is `/DLL /NOENTRY /FORCE /NODEFAULTLIB`,
and it counts LNK2005 + LNK4006 lines. The inputs are 27 HEAD objects (the 16 landed definers plus the 11 precedent rows) and the two new
strict objects. The plant is a second copy of the 0x00E70460 object.

**Order 1** (catalog order). Expected 22 / 25 / 27; observed 11 / 12 / 13.
- The first expectation ignored link order: 00cbe09a's pick-any pause-dtor copy comes before its NoDuplicates owner, so every later pick-any
  copy links silently.
- The deltas still hold: new − HEAD = 1 (0x00EBE620's MovieBase ctor copy, a pair HEAD has 10 times); plant − new = 1 (the planted strong self).

**Order 2** (both NoDuplicates owners first). Expected 22 / 25 / 27, written before the run; observed **22 / 25 / 27**.
- The 3 new lines are the pause dtor of each new object and the MovieBase ctor of 0x00EBE620, all against the owners HEAD already pairs.
- The plant adds its strong self and its pause dtor.
- Logs: `../evidence/link/link_{HEAD,new,plant}{,2}.txt`.

## Tracker dry run
- Base: two sandboxes at the current HEAD (`work/tools/trk_sandbox25.py`, the ENEMY unit's tool). Sandbox A has an empty spec. Sandbox B
  adds both rows as verify_and_land would (catalog entry, source, self_symbols line, catalog oracle line, record_bindings).
- The expected moves were written first (`../evidence/trk_expected.txt`, `EXPECTED_MOVES.tsv`):
  - 0x00E70460 None -> agree_pdb, landed y;
  - 0x00EBE620 None -> agree_pdb, landed y;
  - nothing else; NEW_SPLIT 0.
- **Observed** (`../evidence/tracker_compare.txt`): exactly those 2 records, each with n_spellings 1 (the self, pdb_sets egor,fablewin).
  0 other changes, NEW_SPLIT 0, agree_pdb 32890 -> 32892.
- The coordinator base (`lwr6/post_trk` after.json) differs from sandbox A by 40 records. These are the ENEMY / SFX / wfr3 landings since
  that base; none is a unit row or a relocation target.
