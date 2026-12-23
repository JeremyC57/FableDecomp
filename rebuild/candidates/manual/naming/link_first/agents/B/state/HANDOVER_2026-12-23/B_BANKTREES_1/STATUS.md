# B_BANKTREES_1 (80 rows)
**What.** Tree, map and set functions, five pair destructors, two village tasks, mesh groups and vertex data, particle emitter. Rows: rows.txt. Names: HAND.tsv.
**Headers.** fable_retail_banks.h, engine/CAFile.h, engine/C3DGroup2.h, engine/CParticleEmitter.h, engine/CAnimateThing.h (one opt-in each, one renamed member), new engine/NProfileTimer_CProfilingInfo.h.
**State.** Edits proven one by one. Built once at 20:18 UTC on an older base (steps to the tracker passed); that build is superseded: four PK_DEBT lines and the used-copy work came after it.
The last build (base b56242c67a) was stopped by the wind-down in its proof stage. All pre-checks before the build pass (neqpre, secondtarget, labelpre, selfdup, clash6b, handgap: 0 stops).
edits.patch applies to 28533024df06a3550a12d6464270ea6bd5992ef9 (`git apply --check` done).
**NOT run.** The build on the final texts, the tracker, tests, step 5 and 6b on them, the gate.
**To do.** 1. Build. 2. Add the hand lines (PK_DEBT.tsv; CATALOG_EDITS.tsv: fix.py appends them to the builder's file). VT_GONE.tsv must go into the kit folder. 3. Gate.
4. Look at OPTION_S.tsv and OWNER_DEFINERS.txt of the build. Seen earlier: 0098d120 0098d320 0098d910 0098dbe0 -> 0098dd10; 00ae4ea0 00ae4ee0 -> 00ae6c70; 0122a4f0 -> 01223d40; 0122a7c0 -> 012240c0.
Open question: 009d81a0 -> 009d6490 is missing there although 009d81a0 is a landed thin row that includes 009d6490's file.
5. Compare the 68 users of CAnimateThing.h.
**Waits for.** Nothing. engine/CAFile.h also gets a hunk of B7's, engine/C3DGroup2.h one of B_RESIZE_1: whoever lands second rebases.
**Claims.** The rows of rows.txt and the headers above.
**Waiting for it.** B_BANKTREES_2 (../plans/B_BANKTREES_2: callers outside the kit that bind another name; not claimed, meant for A when this kit ships). Others: none known.
**Agreements.** neq_ok.txt: 00ae37d0 and 00ae3920 (the kit removes the table line; step 5 passed in the older build). Strong to pick-any homes: HOME_CHANGE.tsv.
**Tools.** ../tools_B6.
**Cures and failed trials.** Open work, as at HEAD: 0042aab3 in 009d4380 and 00553e60 in 00ae3920; README "Copies." has the measured trials.
The insert homes 004313e9 and 00431363 of map<unsigned long, unsigned long> are size code: a speed row that expands operator[] 00553e60 cannot have equal copies without a header opt-in.
