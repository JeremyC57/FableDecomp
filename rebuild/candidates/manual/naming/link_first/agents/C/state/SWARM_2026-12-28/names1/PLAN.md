# One name per address: the plan for four agents (29 December 2026, state 17:55)

**State.** Mine were 2,021 addresses; with 4 that would otherwise become new pairs, 68 lines for double function names and 11 that running kits may leave behind, ADDR.tsv has 2,104 lines.
1,960 names are decided. 1,016 rows have a text that is compiled, proven and may land (`texts/`: 649 change names only, 367 also copies); about 705 addresses are complete with them. 263 more texts are right in every byte, but bring a NEW local class
that has a shared header: the packer refuses them (grade 3; my first count had them as done). About 1,315 rows are to write or to finish.
66 addresses need only old table lines taken out. 17 kits, no row in two of them but for the late kit C_ONE_17. Nothing is built or gated yet.

**Why this is faster.** Kits until now: 26 to 40 rows, preparation median 178 minutes (tests, header moves, cured copies), and stops because of table lines and name pairs. Here: only names change, the object stays
HEAD's object; tests stay (75 of 77 sample tests need no edit); the tables come from a script; an address, its home and all its callers are in one kit; names that would join copies with other bytes are kind G in kits 15 and 16.

**The other machine:** the folder `pack/` holds all it needs; `export S=.. W=..; bash setup.sh` makes the working files (10 seconds), again after every new head. Its rows that moved on go to the write lists by themselves, and `recheck.py` reads every address against the NAMES of the head: done addresses go out, a proven name of the head stays, line "changed since the plan: n", list in `changed.tsv`.
**Second addresses of double names (kind N):** kit `late` until `choice.tsv` has a descriptive name for them (proposals: second_names.tsv). No new `_<address>` name anywhere.
**Order of answers:** ANSWERS.md goes before this plan where they differ.

## One kit, step by step (N = $S/swarm/names1, K = kit)
1. `cd $N; source env1.sh; export NAMES1_T=t_$K`. The state of the head: `git -C $W diff --name-only 5d984c1724 HEAD | grep '^rebuild/\(src\|include\)' > moved.txt` (one agent, after each landing).
   `mkdir -p w/$K; cp -r texts/. w/$K/`. The rows are in `kits/$K.rows`, without a text `kits/$K.write`, with changed copies `kits/$K.grade2`.
2. Write the missing texts, 10 to 15 rows at a time: `python3 -B brief.py ROWS` shows the text, the names now and the names wanted; change it in `w/$K/rebuild/src/compiled/..`; `python3 -B chk.py w/$K ROWS` gives the grade.
   A row of the write list may have a text already (grade 3): put the shared header in place of the new local class, or start from HEAD's text (`HEADTEXT=1`). Patterns are in `examples.py` (helper `ed.py`): std template in place of the local class; a template declared without layout and a cast at the call; `const` in the template argument. Aim at grade 1.
   Beside it, once: `nohup python3 -B onename.py kits/$K.write want.tsv w/$K.script 6 &` (brings about a fifth of the rows).
3. The same for `kits/$K.grade2`: `HEADTEXT=1 python3 -B brief.py ROWS`, from HEAD's text to grade 1. What does not work in one try stays grade 2 and needs a test with controls (or question 3).
   Class with a shared header and rows that resist two tries: ANSWERS.md 2 and 3. A name chosen later (placeholder, kind N) goes into `choice.tsv` (address TAB name) and into ADDR.tsv.
4. `python3 -B leaf.py w/$K @kits/$K.rows; python3 -B chk.py w/$K @kits/$K.rows` (all 1 or 2), then `sample.py`, `exe.py`, `retail.sh`, `aligncheck.py`, `testchk.py` as in SAMPLE.md. Class tables and deleting destructors do not show in a byte comparison: run
   `swarm/kitwork/ahead/vt1.sh FOLDER` and `g1.py FOLDER` (lane 2: `vt6.sh`) on the drafts before the build. Respell the few tests that link the row.
   New header switches (`.._ONE`, from `t/hdr`): `python3 -B hdrmin.py w/$K t/hdr` puts only the headers and blocks that the kit's texts use into `w/$K/rebuild/include` (proof: without the new blocks it is HEAD's file).
   Grade 2 rows, answer of 29 Dec 19:00: `python3 -B copyhome.py w/$K w/$K/g2 w/$K/tab TESTS.tsv` (g2 = the rows with grade 2, TESTS.tsv from testchk.py): own function, copies with a home, copies without a home (called or not, bytes searched in
   Fable.exe, other bytes at HEAD). `MODEL_TESTS_2.tsv` holds only rows where all holds. A copy whose other variant at HEAD is found in Fable.exe: often a last line `#pragma optimize("y", on)` is enough (own function compiled without frame omission).
   Table-only addresses (kind T): `python3 -B tableonly.py $K w/$K/tab` writes the delete lines and proves that no landed object binds the old spelling.
5. **Last step before the build, again after every new head:** `python3 -B tables.py $K kits/$K.rows w/$K OUT` until it ends `TABLES ok`: HAND (with `__ehhandler$` and unwind names), DESCRIPTIVE, LINES_GONE, ANON, MODEL_ROWS.
   EXPECTED_ADD and EXPECTED_MOVES (tables.py does not write them): from the pre-check with LAND_PRE=1 on the assembled tables (B2's `lanes/ahead/two.sh`, compiles nothing; it stands only on B2 and is needed here too), never from an old NAMES.tsv. Send all lists that need a yes at once.
6. Second agent reads the names against the evidence column (about 15 minutes), while the kit folder is packed (SWARM_HOWTO steps 7 to 10; `namepairs.py`, `pairs.sh`).
7. Build (`b3.sh` or lane 2), exekit.sh, kitcheck.sh, gate under `flock -s swarm/gate.lock`, READY.tsv: KITWORK.md, unchanged. During build and gate the agent writes the next kit.

## Size
| rows in the kit | gate, measured median | gate per row | kits for 2,500 rows | gate + store + landing in all |
|---|---|---|---|---|
| 41 to 70 | 9 min | 10.6 s | 42 | about 13 h |
| 71 to 130 | 16 min | 10.5 s | 25 | about 11 h |
| 131 and more | 20 min | 5.4 s | 14 | about 7 h |

So up to **180 rows**, with no shared header in the kit (a widely read header costs 2 to 25 minutes in step 4b; only C_ONE_05 and 14 have one). A bigger kit is not better: a stop holds more rows, and the writing gets longer than build and gate.

## Order and time (KITS.tsv; odd numbers here, even numbers on B2, two agents each)
1. **C_ONE_01 to 04** first (most texts proven; 178 rows to write, 165 grade 2 rows to rewrite): no waits at all. C_ONE_01 also takes the 66 table-only addresses. Start it alone about 30 minutes ahead: it tests `tables.py` in a real build.
2. **05 to 12**: texts to write, no waits. 3. **13, 14, 16**: share rows with running kits, after those have landed. 4. **15, 16**: decisions and kind G. 5. **17**: what the running kits leave (list `late.tsv`; read it again then).
6. Then the 14 copy kits.

Per kit: writing 45 to 65 minutes (110 to 150 rows and the grade 2 rows, 30 s each on average), kits 01 to 04 about 45; tables, second reader, packing 30; build 30 to 45; gate 20; store and landing 10. That is **2¼ to 3 hours for one kit**,
of which about an hour (build, gate, landing) overlaps with the next kit. Four agents, 17 kits: **8 to 10 hours**, if the running kits are in by then and each kit builds at the first or second try.
Serial is only main's part: store and landing, 17 times about 10 minutes = 3 hours, spread out. Two gates run beside each other, one per machine; this machine takes two builds or one build and one gate.

The time per written row is measured on 28 rows, the build, gate and landing times on earlier kits; the total is an estimate from them. No C_ONE kit has gone through yet.

## Risks
- `tables.py` ends "TABLES ok" on the 177 rows of C_ONE_01 (271 HAND lines, 217 old lines, 40 seconds), but no build has used it. C_ONE_01 alone first; correct the script, not the kit.
- 367 rows sit at grade 2. If the rewriting fails often, each needs a test: up to 200 tests would add 2 to 3 hours in all. Question 3.
- The class rule stops about a fifth of the hand-made texts (question 1 and 2).
- A landing changes a row or header of a later kit: `moved.txt` takes out the row, chk.py tests it again. The proven texts were made at 5d984c1724; 14 rows have changed since and are on the write lists.
- 60 second addresses of double names get a placeholder (question 8). They are marked N; all of them are descriptive lines.
- This machine runs at load 12 to 16; compile steps here take two to three times as long as on a quiet one.

## Your five points
Table lines from the measured head: step 5. Pairs: all callers and the home of an address are in one kit (union of rows, checked: no row in two kits but C_ONE_17). Copies with other bytes: 75 addresses, 146 rows, kind G; proposal per address: the caller
declares the name without a body, so no copy comes into its object; else it takes the home's present name until the copy kits. Second names left behind: 11 addresses, C_ONE_17. Rows that C_NCURE_14, C_NGDEL_1 and C_NCURE_18 take (5, `taken.tsv`) are out of C_ONE; 3 addresses are done with them, marked `taken` in ADDR.tsv. Alignment: aligncheck.py in step 4 (77 sample rows: 0 wrong).

PACK READY (29 December, 18:20): `pack/` for B2, kits 02 04 06 08 10 12 14 16; setup.sh tested in an empty folder with and without the census; it reads the names of the head since 18:20.
