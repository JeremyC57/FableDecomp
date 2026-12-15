# Advisor kit t01: never-recorded bindings, batch A (table-only, RULINGS A3.1)

Staged and gated; nothing landed. Base: `BASE` (bd6c9af535, origin/FullDecomp after r03 landed, 2026-12-15; regenerated after r01 /
r02 / r03 from the first build at 4060f184db, commit 5c8a569d19, which is superseded). The kit adds **3,281 lines** to `rebuild/oracles/reloc_bindings.tsv` and touches nothing else:
no source, header, test, catalog, oracle byte file or manifest. Bytes cannot change.

## What it adds
The never-recorded list was regenerated at BASE with the census tools (`inv.py` dropped the 94 cache rows that r01 / r02 / r03 made
stale and `drv.py` recompiled them, then `agg.py` over the per-row census cache; at 4060f184db it was byte-identical to the committed
`2026-12-14_full_census/NEVER_RECORDED_AT_HEAD.tsv`). Of the never-recorded spellings:

| set | lines | where it goes |
|---|---:|---|
| symbol at no other target (table or list), no `?A0x` hash, no second name at its target | **3,281** | this kit (3,094 never in any table version + 187 removed earlier while still bound) |
| `?A0x` anonymous-namespace spellings (census build-directory hash) | 13 | t02 |
| symbol already at another target, or two targets inside the list | 630 | t02 (per-TU classes) / t03 audit |
| **two names, one address** (`HELD.tsv`) | 13 | t03 `TWO_NAMES_ONE_ADDRESS.tsv` (verdicts); SetLoopEnd / SetLoopStart fixed by t07 |

**Two-names hold (new in this build, coordinator 2026-12-15).** An added symbol is held when its target already carries another
spelling (table line or landed self), and either both are PDB-set names, or both are made-up members of the same class and neither
is a stand-in. Retail has no ICF, so one of the two names is wrong, and adding the second would book it. 13 lines, among them
`?SetLoopEnd@CSoundPlayParameters@@QAEXI@Z -> 00c1bba0` / `?SetLoopStart@...@QAEXI@Z -> 00c1bb80` (witness 0x00C2E2B0) on SetMaxDist /
SetMinDist(float): verdict WITNESS_WRONG (0x00C1BA20's `fld dword ptr [esp+4]` takes a float), fixed by kit t07. After r02,
`?CLandscapeBackgroundPatch_dtor_00c16580@@YIXPAVCLandscapeBackgroundPatch@@@Z -> 00c16580` is gone: 0x00C097F0 now calls
??1PKCCustomDrivers@@QAE@XZ there. RULINGS' "192 removed earlier" = the 187 here + 4 of the 13 two-names lines + one two-target line,
`?ProcessInput@CConsole@@QAE_NABVCInputEvent@@@Z` at 0x009EA540 (t03 audit, OPEN).

Each line's witness is a binder chosen as the census did (first clean binder: MATCH / RELOCATION_MATCH, no funclet, no HARD
`RELOC_` note). `WITNESS_PROOF.tsv` records each witness's source sha1 and grade; none needed a fallback (0 HARD-note witnesses).

## Expected tracker effect (a measurement correction, not a regression)
`EXPECTED_MOVES.tsv`: **2,187 status moves**; `SPELLING_MOVES.tsv`: 474 addresses change only their spelling count (land_check
MEASURE at BASE; the 4060f184db build measured 2,191 / 482 twice, independently, with a scratch tracker root and MEASURE, equal).

| from -> to | addresses |
|---|---:|
| agree_pdb -> split_fixable | 605 |
| new address -> agree_pdb | 598 |
| standin -> split_unknown | 363 |
| agree_std -> split_unknown | 161 |
| agree_descriptive -> split_unknown | 143 |
| agree_unverified -> split_unknown | 132 |
| agree_std -> standin | 88 |
| other (14 kinds) | 97 |

Status totals before -> after: agree_pdb 34,972 -> 34,965 (−7 net), split_fixable 3,161 -> 3,801, split_unknown
5,244 -> 6,030, standin 7,907 -> 7,645, agree_std 5,858 -> 5,593, agree_descriptive 2,468 -> 2,324, agree_unverified 3,231 -> 3,113,
unmeasured 8 -> 12 (split_pdb_multi 39, rtti_identified 1,568, rtti_conflict 80 unchanged). **Waiver (RULINGS Q3, owner choice OWNER-1 accepted in EXTRA_RULES 2026-12-15):** the
agree -> split moves are splits the landed objects already contain; the table only reveals them. Please print these before / after
counts in HANDOFF so the agree_pdb drop is not read as a regression. The 605 agree_pdb -> split_fixable addresses head the naming queue
(RULINGS A3.5, Q6 step 2).

## Gates (`land_check.sh`, last line `T01_GATES_PASS`)
The table is read by the grader, pk_all, vtgate2, descriptive_check and the tracker. Each is checked:

| Gate | What it proves | Result at BASE |
|---|---|---|
| base | code / catalog / oracles / manifest / labels equal BASE, table sha1 = `TABLE_SHA1_BEFORE`; else "regenerate" | ok |
| proof (exhaustive) | every add's witness, at its current source sha1, binds the pair in the census cache; the grader's only table read (`reloc_identity.check` RELOC_CONFLICT: symbol -> first table target) evaluated over all 58,623 catalog rows before and after | 3,281 adds, 3,028 witnesses proven; RELOC_CONFLICT 771 -> 771, 0 gained, 0 lost |
| fidelity (live) | every witness (3,028) + the 3 vtgate rows recompiled fresh with the census worker; their pairs equal the cache the proof read | 3,031 recompiled, 0 differ |
| pk_all (sample) | 120 seeded witness objects + 3 vtgate rows, table before v after (pk_all's address source b) == `PK_DELTA.tsv` | 7 copies gain source `b` beside `a`; **0 verdict changes** |
| vtgate2 (sample) | same objects (39 define a vftable) == `VT_DELTA.tsv` | 0 changes. Only 3 newly bound targets are RTTI slots (0x00BD2BC0, 0x0055A3D0, 0x00651B04); their emitters 0x00651A7E, 0x00BD6B90, 0x00BD94E0 are in the sample. No vftable end dword becomes a function start. |
| descriptive_check | already failing at BASE (508 FAIL); after == `DESCRIPTIVE_DELTA.tsv` | 508 -> 657 FAIL (157 lines gained, 8 lines re-listed). Same splits the tracker reveals |
| multi-target | `bindings_multi_check` before == after | 20 -> 20 (so `fin.sh`'s MULTI=20 holds) |
| tracker | status moves == `EXPECTED_MOVES.tsv`, spelling-count changes == `SPELLING_MOVES.tsv`, exactly | 2,187 / 474 |

`logs/land_check.log` is the MEASURE run at BASE that wrote the expected files (`logs/regen.log`: regen.sh). The base, proof,
fidelity and multi-target gates run live in it; the lander's run is the compare run against the files it wrote.

`tools/test_proof.sh` runs the proof's planted controls (a target moved by 4; `??1A@@QAE@XZ` added at one of its two targets): both
FAIL, the kit PASSes (`TEST_PROOF_OK`).

## Landing
Land with the follow-on lander, which runs this script in the shared tree and commits with fin.sh:

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv TITLE="never-recorded bindings, batch A" \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh t01 "land: never-recorded reloc bindings batch A (3,281 table lines, measurement correction)" \
      "Table-only (RULINGS A3.1): every add proven by the census cache and recompiled live; 2,187 tracker moves as measured."

Run time about 15 min (`logs/land_check.log`: tracker twice, 3,031 compiles, pk_all on 123 objects twice). fin.sh also
regenerates `rebuild/oracles/data_vas.tsv` from the new table (its evidence column); no gate reads that file. Order: **t01 first**, then t02. The respell kits
t04 to t07 add no table line that t01 touches and land in any order around t01.

**Why not `land_naming33.sh`.** For a table-only kit it regrades every witness with `recheck.py --with-includers` + `vland.py` twice
(3,040 rows, each run under one `timeout 6000`, exit code unchecked: two truncated logs can diff equal), and its pk check compares
old v new objects under the *same* table, so it never sees the table's effect on pk_all. This kit instead proves the grader's table
read exhaustively, re-proves every witness live, and measures pk_all / vtgate2 / descriptive_check with the table before v after.
If the coordinator prefers `land_naming33.sh`, it needs one change: when the kit folder has a `land_check.sh`, run it (and skip
steps 1 to 4) instead of the witness regrade.

**If the tree moved** (any landing since BASE under code / catalog / oracles / manifest / labels, or another table change),
land_check stops with "regenerate". `tools/regen.sh` rebuilds the kit at the new origin/FullDecomp in a scratch worktree (census cache
delta with the census tools, `agg.py`, `tools/mk_batch.py A`, MEASURE run) and leaves the new folder there.

## Files
`TABLE_CHANGES.tsv` (apply_table format), `HELD.tsv` (the 13 two-names lines), `WITNESS_PROOF.tsv`, `EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`, `PK_DELTA.tsv`,
`VT_DELTA.tsv` (empty), `DESCRIPTIVE_DELTA.tsv`, `BASE`, `TABLE_SHA1_BEFORE`, `VT_ROWS.txt`, `BATCH`; `tools/`: `tablegate.py` (proof,
sample, fidelity, tracker and delta checks), `fid.py` (the census worker, writing to its own dir), `mk_batch.py`, `regen.sh`,
`test_proof.sh`. The census cache (`$S/census/cache`) is lane scratch and must stay.
