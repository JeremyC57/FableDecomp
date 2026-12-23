# Hand-over of account B's open work (2026-12-23)

The owner ended B's work on 2026-12-23: "Wind down your work here and once done winding down release your remaining reservations for A to give to C". This folder holds everything of B that had not landed. B's machine is gone, so nothing here points to it.

**Nothing in this folder has passed a gate.** What ran and what did not run is stated per kit in its STATUS.md.

## State of the first list (1,621 link-breaking names)

- 1,224 are done and 397 are open (measured 2026-12-23 22:40 on FullDecomp, with B_CALLERNAMES_4 landed). The addresses are in `open_names/OPEN_NOW.txt`, the plan of each one in `open_names/OPEN_NOW_PLANS.tsv`, the ones without a plan in `open_names/OPEN_NOW_LEFT.tsv`.
- Two kits of B are final and stand in A's queue: B_QUADRICS_1 (23 rows, 22 names of the list) and B_LHNET_1 (20 rows, 1 name). They are not in this folder. B_CALLERNAMES_4 landed as 76d56c9364, so every kit that waited for it is free to build.

## What is where

| Folder | Content |
|---|---|
| `B_*`, `K*` | one folder per kit: STATUS.md first, then edits.patch, HAND.tsv, KIT.tsv, rows.txt, README.md and its tables |
| `B4_PLANS.md`, `B6_PLANS.md`, `B7_PLANS.md`, `plans/` | plans that were never started, and open leads |
| `research/` | drafts of the researchers that stand in no kit, by plan (INDEX.tsv lists all). The older plans themselves are in `agents/B/plans/` |
| `open_names/` | the open names, the pause notes, the running notes (QUEUE.md) |
| `tools_B/`, `tools_B4/`, `tools_B6/`, `tools_B7/` | B's own checks that ran before the gate. LANEROOT, SCRATCH and `<S>` stand for paths of B's machine; set them first |

A draft in `research/` or `edits.patch` was measured on the commit of its day. Rows change: grade it again on the newest FullDecomp before use. Where a draft of `research/` and a kit's patch hold the same row, the kit's is newer.

## The kits

Every patch applies with `git apply --check` to 617ea69cba. Current means FullDecomp 9c35e0aadb, after B_CALLERNAMES_4 landed. "Proven one by one" means that each row was compiled and graded alone, never as a kit.

**Read first.** On B_CALLERNAMES_7 B's quick check (`clash6b.py`) said clean, and the real step 6b then found a double definition. All other kits had only quick checks for that step unless their STATUS.md says otherwise. Run the real step 6b early.

### Closest to a gate

| Kit | Rows | State | Next step |
|---|---|---|---|
| B_LAST_1 | 16 | built, all pre-gate checks passed; the first gate stopped at step 4 on an evidence comment, repaired since | gate |
| B_HOTNAMES_2 | 35 | built (`built/`), pre-check stopped at the flags step, line added since | pre-check, gate. 00523540 goes back to A's ED2 |
| B_LEFTOVER_1 | 56 | built, but 00675e20 with the text of B_LEFTOVER_2; the patch has the right one | build, checks. The version in `agents/B/kits/B_LEFTOVER_1` is old, do not queue it |
| B_SHAPES_1 | 19 | built, checks not run on the last build | checks |
| B_CHUNKEDFILE_1 | 85 | built, 00aa8d50 has a newer text | build, checks |
| B_CALLERNAMES_7 | 73 | built; step 6b found 007ceb00 against the landed 007ced40 (LNK2005) | cure (an untried one is in STATUS.md), then steps 7, 7b, 7d, gate |

### Partly built

| Kit | Rows | State | Waits for / who waits |
|---|---|---|---|
| B_LIBPK_1 | 40 | 31 rows built, stopped at the tracker; nine curing rows proven one by one | A's MORPHABLE_1 waits for it |
| B_LEFTOVER_2 | 43 | an older version of 39 rows stopped at 6b; the cures are in the patch, not built | after B_LEFTOVER_1 (`edits_after_B_LEFTOVER_1.patch`) |
| B_PROFILES_1 | 6 | the text with the cured copies was never built; the 30-byte copies of 00412130 in ten outside objects are open | - |

### Proven one by one, never built

| Kit | Rows | Note |
|---|---|---|
| B_BANKTREES_1 | 80 | the checks before the build pass |
| B_CALLERNAMES_5 | 81 | C_BANK_1 waits for 00415c10 |
| B_CALLERNAMES_6 | 56 | does not apply to the current head: 004a3740 must be redone after B_CALLERNAMES_4 |
| B_CALLERNAMES_9 | 37 | after B_LEFTOVER_1 and B_CALLERNAMES_6; 59 used differing copies left, no cure tried |
| B_CALLERNAMES_10 | 70 | - |
| B_FILLN_1 (with K3_7) | 53 | use `edits_after_B_CALLERNAMES_4.patch` |
| B_HOTNAMES_1 | 55 | 006f9f90 is lent to C (C_CAFILE_1) |
| B_TARGETING_1 | 31 | the newer pre-checks were not run |
| B_LHNET_2 | 32 | after B_LHNET_1 and C_CAFILE_1 (00560d00 conflicts) |
| B_STRONG_35 | 28 | cured texts of 00401400 in `cure_00401400/`, not in the patch; 00615520 open |
| B_IPTR_1 | 26 | - |
| B_CALLTARGETS_2 | 21 | - |
| B_PRIMHOMES_1 | 19 | the newer pre-checks were not run |
| B_STLHOMES_1 | 15 | - |
| B_RESIZE_1 | 14 | - |
| B_MORPHSORT_1 | 12 | - |
| B_SCRIPTMAP_1 | 11 | row tests not run |
| B_OWN_4 | 8 | - |
| B_CUTSCENECOPY_1 | 5 | does not apply to the current head: 00cbfb7d must be redone; row tests not run |
| B_ITEMTABLES_1 | 4 | row tests not run |
| B_VTCURES_2 | 4 | row tests not run |

### Not ready

| Kit | Rows | Why |
|---|---|---|
| B_QUADRICS_2 | 20 | trial compiles only. Applies only on top of B_QUADRICS_1. 00ac8c80 is unsolved, trials in STATUS.md. C_LOCALBODIES_2 needs its header declaration |
| K_SCANINCL (with K_POOLINFO, K6_GUILDSEAL) | 12 | use `edits_after_B_CALLERNAMES_4.patch`; 00b3e340 00b3e390 00b3e920 were never claimed |
| K3_10 | 28 | four thin rows never compiled |
| B_HARMLESS_1 | 4 | all five differing copies break the owner's rule on used copies; row tests not run |
| B_SCRIPT_SLOTS_1 | 27 | old base, two headers no longer apply, C holds nine of the rows; row tests not run |
| B_TCHOMES_1 | 7 | address proof only, no edits. A's E1_TABDTOR_2 waits for it |

Rows of B_CALLERNAMES_6 (6), B_CALLERNAMES_9 (32) and B_PRIMHOMES_1 (12) were never claimed by B; each STATUS.md says which. Claim them before work. In B4's seven kits the README counts of closed names are wrong; STATUS.md has the right ones.

## Owner rules that bind these kits

- Used copies that differ (2026-12-23): "If retail has those slightly different copies, they should stay, if not they should be fixed". Full text in EXTRA_RULES.md, entry "2026-12-23 21:41". Unused copies stay ("Allow unused copies").
- "Allow all five" covers only 0x00C69870 0x00C69880 0x00C698D0 0x00C6A280 0x00C75530.
- "Keep, label as library" (2026-11-08) for library bodies.

## One question to the owner that was never asked

0x00A3F470 could take the name of a destructor that the compiler generates, `??1?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@QAE@XZ`. The class has no PDB record of its own, so the owner's destructor ruling does not cover it. It needs his decision before anybody lands it.

## Not started: ED3's class tables

The 1,132 rows of `name_risk/research/editors/ROWS_TABLES_B.tsv` were assigned to B and never begun. The brief is `TABLES_TO_B.md` beside it. ED3's gate patch stands unchanged in `agents/A/WIP/ED3/GATE_EQOBJ/`: its own test passes 28 of 28, but the full gate run of the UI kit with and without it was never made, so it is not ready to merge.

## Leads that belong to no kit

- Callers first, home later: 0099a380 0099b510 0099ebf0 0099a300 0099eae0 0099ec30 00a01b50; 00c17640 after B_LIBPK_1.
- No edit possible as far as tried: 00a555c0 00b38d10 00b866a0 0063fd40 00c9ec20.
- One source file each: 00a986b0 with 00a98740; lib_wide_string.obj (0099af00 0099af10 0099b6b0 0099be70 0099bf30 0099bff0 0099c120); 00513b60 with 005794c3 is a small kit of its own; pair 00669df0 / 0066a1c0.
- Open rows with notes in QUEUE.md: 00721f70 0055cb10 00841f60 007ced40 0056d050 009f9a50 00915890 005f9495 005f9633 0082e250 00475453 00725f10 0098d9f0 0070b8a0 00918230 009182d0 00927c00 00485a46 0085e570 00a66750 00659164 005f9f37 0086e3b0, and the comments of 009e6530.
- After B_LHNET_1: copies in 0083f870 and 0083fb20 can be cured; LHStringFunctions_bodies.h and LHHttpHeaders_bodies.h are unused then.
- 00756d00 007560c0 007563e0 are free for A's ED1 since B_CALLERNAMES_4 landed.
- For GOTCHAS: VC7.1 has to see the callee's body to know that it does not keep an argument's address (00bee420 185 to 179 bytes, 0064a3ed 104 to 99 bytes).
