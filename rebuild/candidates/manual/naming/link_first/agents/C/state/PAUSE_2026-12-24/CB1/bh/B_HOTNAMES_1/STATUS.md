# B_HOTNAMES_1 (55 rows)
**What.** Vertex shader inputs, particle emitter vector, two definition getters, memory file copy. Rows: rows.txt. New names: HAND.tsv.
**Names it closes (18, computed from the edits, not from a landing).** 00751190 007719c0 0098ba10 009ca4c0 009e6a70 009e9900 00a5e7f0 00a5e900 00a98600 00ab3b10 00ab4450 00ab4490 00ab4540 00adba40 00af1b30 00b2ec80 00b840a0 00cd2b1c
**State.** edits proven one by one in a trial tree (row by row, objects kept). Not built.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on f25bd056b6, not again on this commit.
Tests on record (trial tree): 55 of 55 rows PASS, none failing.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. 
**To do.** 1. Rebase 0x006F9F90 on C's text or leave the row out. 2. If engine/NParticleEngine_CParticleEmitterInfo.h has landed from C, drop it here (it is C's text unchanged). 3. Build, pre-check, gate with --pk-debt.
**Waits for.** B_CALLERNAMES_5; C_CAFILE_1 for 0x006F9F90 (it removes FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY there, which also closes 0x0099A300).
**Waiting for it.** B_OWN_4 (compare 0x00B2D330).
**Agreements and claims.** MAY list has 0x00A5EB70 0x00A98640 0x00A986D0. engine/CTCExplodingObject.h claimed. Keep the PK_DEBT line for ??1CAFile (0x009E99C0) with its explanation.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** 0x00A986B0 and 0x00A98740 (default constructors) left out: they need one unit with 0x00A910E0 0x00A91180 0x00A914B0 0x00A92740 0x00A931F0.
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
