# Naming-queue plan (2026-11-29)

Owner request (2026-11-29): "have the advisor make a full comprehensive plan for the naming queue and continue launching new agents as
the old ones finish". The plan below is the advisor's (framed as an expert game reverse engineer), written up by the coordinator. The
numbers are the tracker at `f2da4f515f` (`rebuild/candidates/manual/naming/status/SUMMARY.md`). Phase 0 exists to replace the estimates
in the stream table with measured ones.

## The constraint
- **Open:** 21,513 addresses (T1 1,704, T2 27, T3 19,739, plus 43 split_pdb_multi), and 4,037 more agree_unverified.
- **Done:** agree_pdb 31,461 (49%), done incl. agree_std 56.9%, named incl. best-guess 60.0%.
- **Throughput this round:** hand units closed about 40 addresses in eight passes. The scripted routes (nf490, nf491) closed 75-87 per
  pass.
- **So:** passes move to scripted, family-level work. A hand unit is justified only when it unblocks a whole family or a Codex row.

## Phase 0: measure (agent NF498)
1. `FAMILIES.tsv`: all of OPEN.tsv by class and status, with count, shared header, T3 lines and blocker.
2. Regenerate `rtti-vtables.tsv` from its generator (R496-6), as its own `tools:` commit with a tracker before / after.
3. A blocker histogram for the 1,704 T1 addresses: why is each still open?
4. Triage agree_unverified: same name in a PDB set under other letters, Ego_d, an SDK symbol, or none.
5. Leaf lines for the 139 landed rows that have none (comment-only, objgate equal). This clears most of `unmeasured` and is the only
   Phase 0 item that lands.
6. Audit the 3,942 T3_PORT_QUEUE lines against HEAD; stale lines held three landings this round.
7. Identify the name the 485 addresses from 0x01219E90 onward share. If they are init / atexit thunks, NF496's 0x0122A9E0 form can be
   scripted.

## Streams, in expected yield order

| Stream | Open | Route | Lane |
|---|---:|---|---|
| A. T1 caller respells | 1,704 | scripted binder waves by class | naming |
| B. RTTI emission | 2,302 + 98 | inherited-slot waves, one vftable per unit | naming |
| C1. CCountedPointer | ~800 | header exists; generated respells | naming + header |
| C2. STL instances (vector, _Rb_tree, list, std algorithms) | ~1,750 | prove the element type, then generate | naming + header |
| C3. Invented templates | ~880 | one identity ruling each, then generate | naming + header |
| D. Placeholder and unclassed (`T`, none) | ~5,200 | identity research; feeds B and E | naming |
| E. split_fixable units | 2,554 | unit_fix waves, losers first | naming (copies to header) |
| F. libpk / GameCODA | unknown | match every CODAApi.lib member by order and size | naming |
| G. Class rulings | 43 + 98 + wchar_t | one ruling per class | coordinator |

- **B** rests on retail's own RTTI, the strongest identity source in the repo. R496-3 extends it to no-RTTI script vftables if the
  pilot holds.
- **C2:** an instance's name follows from its element type, so the work is proving that type (the caller's PDB signature, NF492's
  discriminators, check492).
- **C3** covers AutoTinyCountedHandle, CIVCP, PKCTRList, CRetailTreeIterator, CVectorMap, List and Slot. Each needs its real template,
  from two sources, once.
- **F** gives one-source names, and resolves the R494-1 holds and the `_FtoL` / `sal_round` duplicate.
- **G:** check whether the 43 multi-PDB addresses are identical bodies the linker folded; if so, one policy closes them.
  - wchar_t is already ruled: one `/Zc:wchar_t` wave gated on a full-catalog run (journal 2026-11-29).
- **Not scheduled:** agree_descriptive, until a new source appears.

## Schedule (2 agents at a time)
- **Now:** NF497 (live: the 0x00557960 Option S unit, the Invoke_0099a410 thunks, 4 access-only virtual rows, the R496-3 pilot,
  sal_round research) and NF498 (Phase 0).
- **Header lane:** HP4 once HP3 is landed, on the booked items:
  - 0x0042D9E0 and the two whole-set duplicates;
  - engine/CVolume.h with the CSurface / CVolume Lock duplicates;
  - the R495-3 friend pair with the 0x00A02140 four-row unit;
  - 0x004FE2A0;
  - 0x00BF8810, if held.

  After that, whatever header each family needs.
- **Naming lane after NF497 / NF498:** a T1 wave (stream A), an RTTI wave (B), a libpk identity pass (F), then family respells (C1-C3, E).
- **Every brief:** the scripted route first; 50 rows per batch as the target; hardest item first; no hand-back clause after the easy
  part.

## Re-plan rule
Record the addresses closed per pass in the table below. After four passes, re-rank the streams; a stream under 25 addresses per pass
drops to research.

| Pass | Agent | Stream | Addresses closed | Note |
|---|---|---|---:|---|
| 2026-11-29 | NF494 | binder units | 3 | + Codex 0x00A19430 |
| 2026-11-29 | NF495 | binders / access | 6 | 23 rows |
| 2026-11-29 | NF496 | surfaced splits / SDK | 5 | 6 rows |
| 2026-11-29 | HP1 / HP2 | header ports | 4 / 3 | 26 + 13 rows, 14 Codex rows |
| 2026-11-29 | HP3 | header ports | 8 | 16 rows |
| 2026-11-29 | NF497 | Option S / thunks / access | 5 | 8 rows; R496-3 pilot held |

## Coordinator changes (these cap throughput more than the agents do)
- Commit the coordinator scripts (apply_records.py, trkcmp.py, cut_oracle.py) under
  `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/`. The scratchpad is cleared on reclaim.
- Fold the landing steps into one wrapper: locks, claim, records, tests, T3 snapshot and restore, tracker compare.
- Write claim lines without `0x` addresses (land_scripted holds every address an open claim names).
- Measure what one shared symbol cache, refreshed at each landing, would cost. Each agent now builds its own.
