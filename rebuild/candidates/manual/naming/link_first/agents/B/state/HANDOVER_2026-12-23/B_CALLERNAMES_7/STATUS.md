# B_CALLERNAMES_7 (75 rows)
**What.** Console parameter lists, cutscene argument maps, target points, thing map cells, troll actions and their callers. Rows: rows.txt. New names: HAND.tsv.
**Names it closes (27, computed from the edits, not from a landing).** 00722c90 00769c00 007b5400 007ce1f0 007f9330 008001f0 00806c00 00806e10 00806ea0 00807980 0082c450 0082cb70 0084ba50 0084f130 0085de40 0085e3e0 0085e440 0085e570 0085eaa0 0086d870 0086d8c0 008c78f0 008c79b0 008fc430 0091ad70 009aace0 009ef900
**State.** BUILT on 5f91f0a987 (75 rows proven, 0 lines left, 57 moves, none worse; kit tests 0 not PASS). THE FULL PRE-CHECK FAILED at step 6b on 2026-12-23 22:36. Steps 0 to 6 passed (regrade 78/78).
edits.patch applies to 617ea69cba (`git apply --check` done there; text check only).
**Stopped by.** Step 6b: the new self ??0CTCElectrocutedEffect@@QAE@AAVCThing@@@Z of 0x007CEB00 (strong) is also defined, strong, with an EMPTY body by the landed row 0x007CED40 (??_G row outside the kit) = LNK2005. The quick pre-check clash6b.py had reported the kit clean, so do not trust it alone.
Cure to try (NOT tried): 0x007CED40 as a thin row of 0x007CEB00 (its constructor writes the class table, so the unit emits ??_G), with a claim, a HAND identity line and vtpre. Otherwise take 0x007CEB00 out of the kit; then check which rows bind its name.
**NOT run.** Steps 7, 7b, 7d and LEAFEQ of the pre-check, the orphan link (3d), the gate.
**To do.** 1. The cure above. 2. Merge FullDecomp, rebuild. 3. copiescheck.py for the README list of differing copies. 4. Full pre-check, 3d, gate.
**Waits for.** No kit has to land first.
**Waiting for it.** C_CONSOLE_1 (engine/CConsoleCommandBase.h, macro in edits.patch); the kit that holds 0x007B4F20 and 0x007B5030 needs 0x007B3760; K_POOLINFO.
**Agreements and claims.** engine/NCameraModes_CPhysicsForceModelBase.h is claimed for this kit. 0x008FAC30 needs /d2inlT370: README line 26 gives the reason.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** 0x008FC430 dropped: its port to the shared header is unprovable by the builder (respell_batch.py has no DATA_ADDEND support). 0x0085DB50 must keep /Gr in its file: without it the proof fails. 0x00B2AA50 and 0x00B31C70 are unchanged thin rows of 0x00B31700 and must be in the kit. 0x008C7D30 is an unchanged thin row of 0x008C74F0, not in the kit.
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
