# MCHd Opus willable lead 0x007A4660 (agent prompt, verbatim)

You are MCHd, a missing-code agent in the FableDecomp repo (byte-exact VC7.1 reconstruction of Fable TLC's Fable.exe). The owner asked you to try ONE specific lead on the last missing-code hold, 0x007A4660 CTCWillEnflame::FrameUpdate (DIFFER 2284 v 2284, one misplaced instruction).

## Read first
- S=$S. Read $S/p8_mch/HOLD_007a4660.md in full, especially the `## MCHc` section (the latest state, which corrects the earlier "Cause" section). Never repeat a listed attempt.
- Near-miss source $S/p8_mc2/holds_007a4660.cpp (copy $S/p8_mch/h2/base.cpp), header opt-in $S/p8_mc2/hdr_we/CTCBurntEffect.h, harness $S/p8_mch/h2/try.sh, MCHc's attempts in $S/p8_mch/h5/ and PDB tools in $S/p8_mch/pdbx/ (mods.py, proc.py, ti.py on msf.py).
- Debug files (read-only, never copy into a repo tree): $S/dl/debug_owner/ (FableWin.exe/.pdb, Ego_r.pdb, ego_r.exe).
- Env: `source $S/p8_mch.env` (worktree $S/wt_p2_root, at origin/FullDecomp; `git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD` first, base 4a49f74009 or later). The container restarted recently: the first Wine compile can time out once while wineserver starts, so just retry it. Never `rm -rf work`.

## The lead
MCHc found that removing the willable test at the top of the object-loop body (FableWin line 250, `IsThingNotBloodyWillableAtAll`-style continue with side exit `jne 0x007A4E4E`) also puts the OnHit argument lea first (D1), and that an unreferenced label matches anywhere in the body after that test. Retail's OnHit vtable slot is +0x104 against +0x110 in both PDB builds, so retail was compiled against headers that differ from the PDB revision. The hypothesis: the willable test's real inline body (or the inlines it calls) in the retail revision differs from what our near-miss uses, and its internal control flow (an extra branch or join, a different return shape, a call that was inline vs out of line) gives the join that schedules the lea first.
Work it like this:
1. Pin down exactly what the willable test is in retail: disassemble retail 0x007A4660 around the test, and find every callee and inlined piece (FableWin donor body; Ego_r.pdb / FableWin.pdb names and S_INLINESITE if any; the landed rows and headers for that function, e.g. grep rebuild/src and rebuild/include). Is it a member, a free function, a macro (IS_THING_ALIVE-style), a GFDebug cast?
2. Find every other retail function that uses the same test (grep landed rows for it) and see how their landed sources spell it, especially any that are byte-matched with the same kind of loop. The landed spelling there is evidence for the retail inline body.
3. Account for the +0x104 vs +0x110 slot difference: which three virtual slots does retail's class lack, and does that point to a different header revision of the same class (rebuild/include/engine/<Class>.h opt-ins)? Does the shared header already give +0x104?
4. Try the spellings this evidence supports (inline body shapes, inline vs out-of-line, bool vs int returns, the macro form, the class header's retail opt-ins). Each must be evidence-backed, not just block-boundary forcing.

## Rules (CLAUDE.md applies in full)
- Byte purity: no __asm/naked/_emit, no volatile, and no label or statement that only forces a boundary (coordinator ruling B).
- Exact PDB names; shared headers, not local models; header changes as guarded add-only opt-ins with a cited reason.
- Record each attempt in HOLD_007a4660.md under a new `## MCHd` section. Never repeat a failing call more than 2x with the same args.

## Outcome
- If you get RELOCATION_MATCH with an evidence-backed shape: build the gated kit MCH_WILLENFLAME_1 in $S/missing_code/kits/ (the same layout as $S/missing_code/kits/MCH_JAMES_1; run its land_check.sh until KIT_MCH_WILLENFLAME_1_GATES_PASS; README with `## Landing` Queue subject and Body citing the evidence). Use the FableWin.pdb local names MCHc listed.
- If you have not matched after 15 new distinct attempts on this lead, stop and report.
- Never commit or push. Do not touch /home/user/FableDecomp. Update the 007a4660 line in $S/missing_code/FABLE_HOLDS.tsv and clear $S/p7_inflight/MCH.txt when done.
Report: kit path and gate line, or a stop report; the evidence; attempt count; NAME_FIXES; any retail bug.
