# B_HARMLESS_1 (4 rows)
**What.** Vector members of CEngineTextureDecal, CParticleProgram::ReadFromFile. Rows: rows.txt. New names: HAND.tsv.
**State.** Rows graded one by one, BUT THE KIT MAY NOT GO AS IT IS: under the owner's rule of 2026-12-23 (a used differing copy stays only if retail has it) all five copies in DIFFCOPY_REF.tsv fail.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on f25bd056b6, not again on this commit.
Tests: NO record kept for this kit; treat its row tests as not run.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. 
**To do.** 1. Cure the copies or take the rows out. 2. Build on B_LEFTOVER_1's text of 0x00AE3C30. 3. Take DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt out.
**Waits for.** B_CALLERNAMES_5 (three rows), B_LEFTOVER_1 (0x00AE3C30).
**Waiting for it.** None known.
**Agreements and claims.** A asked for the emulator command and output per pair: logs/EMU_VALID.txt.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** inretail.py: the 156, 210 and 305 byte copies stand nowhere in retail; the 87-byte vector copy constructor only at 8 other addresses, not its home. 0x0070B240 with the vector opt-in and /d2inlT41 to T50: row matches and the copies of 0x0070AA50, 0x0070AAF0, 0x005BB346, 0x005BAA6B are IDENTICAL (table in ../open_names/CURE_0070b240.md); not made into a kit text. 0x00AE3C30: the 210 and 305 byte copies may come from helpers called as __cdecl (untried). Failed trials: README, "Cures tried".
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
