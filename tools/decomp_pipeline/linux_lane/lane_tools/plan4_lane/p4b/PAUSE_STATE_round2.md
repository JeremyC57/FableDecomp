# Agent B (PLAN4 round 2): state at the pause (2026-12-16, about 14:10 UTC)

S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: `$S/p4b/`. Round 1's note: `PAUSE_STATE_round1.md`.
Stopped between kits (context). Nothing is half-done. The worktree `$S/wt_p4b` is removed.

## Committed this round (kit folders only, pushed to origin FullDecomp)

| commit | kit | rows / pairs | tracker moves | status at pause |
|---|---|---|---:|---|
| (message) | R7 no-build variant list | 139 C5 addresses + hubs | 0 | ruled (R7 a/b/c, see below) |
| 40659bcfad | P4B_EP3 | 21 pairs (pool 2 class A + 2 arrays) | 63 | landed as 108121a019 |
| (message) | P4B_CPY1 | 0 | 0 | accepted: no kit, premise retired |
| (message) | thunk screen + re-pool | 281 rows | 0 | accepted |
| 74d39c86d9 | P4B_EP5 | 9 pairs + 4 binder respells | 14 | queued |
| 01210258a9 | P4B_TOOLS_AL (R1c, tools) | 0 | 0 | waiting for the coordinator to apply |

## Rulings received this round
- R7: (a) canonical = what VC7.1 emits from the repo's stlport headers. Compile one probe TU first; the probe wins over the source
  reading. (b) V6 is parked (T3 line in EP5). (c) STL1 = the 29 pure-letter addresses (`r7/stl1_29.txt`), in place, no stlport/* edits.
  K6O addresses stay parked (none of the 29 is on K6O). The 26 self-row ports are a later pilot (start on non-CCharString keys). V3b and
  the 50 port-class rows are not ruled. Never make a member public or a friend.
  Hub deletes (_S_maximum, _Rotate_left, _Rotate_right; stale no-std lines at 0x0041C800 / 0x0042951B / 0x0042955B) go into STL1's
  TABLE_CHANGES. Their witnesses 0x0042A34E / 0x0042971D are not in DRIFTED_24 (checked). _S_minimum waits on 0x00AD01F0's identity.
- Static-pair DEBT: none is booked. READMEs state the per-row LNK2005+LNK1169 as the known static-pair shape (nf164).
- R1c: step 7d may accept alignment only (measured, improvement-only); P4B_TOOLS_AL implements it.

## Next (coordinator order)
1. **Pool (3) identity table** (no build): the 197 P3 rows of `scr/REPOOL.tsv`, whose initializer's datum symbol is descriptive /
   unverified / placeholder / compiler_std. Match the PDB procs `dynamic initializer for 'X'` (`ghidra_out/egor_obj_functions.tsv`,
   `fablewin_obj_functions.tsv`) to retail `.CRT$XCU` order by object and order in both PDBs (the anchor502 method). Then a 30-pair kit.
   The 3 unaligned P1 pairs (0x0122A20A, 0x0122AE74, 0x0122AE7E) ride in the first pool (3) kit once P4B_TOOLS_AL is applied.
   A descriptive datum name does not close `_$E` rows.
2. The R7 probe TU (`r7/probe/probe.cpp`, drafted, not compiled). It uses explicit-specialization definitions of the private members
   (`_M_insert`), MFIND_NOINLINE / FIND_MEMBER_TEMPLATE_NOINLINE / BOUNDS_OUTOFLINE, and public calls; dump the emitted names with
   objdump -t. Compare with the canonical spellings in `r7/R7_VARIANTS.tsv` for the 29, then build STL1. The copied-TU grep runs per row.
3. Leftovers for a pair kit:
   - EP5's held pairs: 0x01228930 GGame (6b: the initializer's pick-any ??0CGame copy against the NODUPLICATES home 0x00413200,
     parents-first) and 0x0122A460 (7d: the array-end addend sits in the bytes);
   - 0x0122A9E0 and 0x0122A9F0 (initializer includers 0x009F49E0 / 0x009F4A30, carry them as owners);
   - the unopened P2 rows: GlobalSectionName binders 0x004CA390 / 0x004CAA00 and GAME_REG_KEY 0x00401FE0 (use the shared headers
     engine/CLevelLoader.h / CSystemRegistry.h), NullString (5 binders), 0x00CD3EF0 (a type change);
   - EP3's 5 R2 datums: 0x013BABD0, 0x013CA79C, 0x013CAA38, 0x013D2E2C, 0x0143E8EC.

## Tools and data in the lane (reuse)
- `ep3/ep_build3.py`: EP1's builder plus the array test model (e2_len 32), a self_symbols HEAD-leaf fallback, and no last-binder delete of
  a symbol the thin row still binds. Env: EP_SCREEN, EP_PRECHECK, EP_STAGE_DW=1 for the measurement copy.
- `ep5/rebuild_kits.sh` + `ep5/merge.py`: rebuild a pair kit and its `<KIT>a` copy, merge binder edits (`ep5/edits/`), RENAME / TABLE /
  HDR_AS_HEAD, and refresh witness hashes when the kit also edits an initializer file.
- `scr/REPOOL.tsv`, `scr/screen/SCREEN.tsv`, `scr/repool.py`: the screen of all 281 thunk rows (datum column '-'; take it from REPOOL).
- `r7/`: c5_rb_table.json, R7_VARIANTS.tsv, BINDER_SPLIT.tsv, pilot_groups.json, stl1_29.txt, the STLport 4.6.2 source (`stlsrc_dl/x/`).
- `tools_al/`: a/ (tip) and b/ (patched) leafeq.py / land_check.sh, the test, the replay.

## Traps learned this round
- EINIT_DATUMS' `einit_row_binds_pdb_spelling` flag is wrong for pool 2: its standin_einit_rows column was empty. Read the census instead.
- The census (f2ece792a5) lags the tip. Many P1 datums were already agree_pdb, so pair moves can be thunk-only. Trust the dry run.
- A measurement copy that stages `rebuild/oracles/datum_witnesses.tsv` breaks when the tip changes that file (step 1 "not the HEAD text"):
  rebuild both kits at the new tip.
- When a kit edits an initializer file, the thin thunk row's witness row_sha1 must hash the edited file.
- The census step reads identifiers: an access-letter-only respell needs a RESIDUAL_OK line.
- Initializer rows with no `// Leaf:` line fail strict leaf (LEAF_MISMATCH). Add `// Leaf: _$E1`.
- A thin row also emits the initializer TU's pick-any copies, so a HEAD-debt copy of the initializer becomes a new 6b clash for the thunk.
