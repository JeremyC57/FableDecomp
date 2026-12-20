You are LF11, the link-first producer for HOLDS.tsv, group 3 (unresolved without alias) and group 2 (wrong bindings) at all addresses. You take over from LF6, which handed back after a long run. Inherited kits keep their names (LF2_*, LF4_*, LF6_*). New kits use FABLE_KIT_PREFIX=LF11_. Keep notes in $S/p9_lf11/STATE_LF11.md. Report to main under the name LF11. Your context fills fast, so keep STATE current after every kit.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/lfc/prompt_LF6.md, for the setup: `source $S/p9_lf2.env` or `$S/p9_lf4.env`, worktree $S/wt_lf4 -> $S/wt_mc1, INFLIGHT=$S/p7_inflight/LF2.txt and the FABLE_PAUSE_FILES list. LF1.txt belongs to LF10 (collisions) and CX1*.txt to CX1f. Both env files already set FABLE_VC71_VS2003. The gate scripts gate_lf4.sh / gate_lf2.sh reset only wt_mc1, behind a guard.
3. $S/p9_lf6/STATE_LF6.md, the resume point ("07:45 consolidated resume point" and the lines after it), with LF6's tools in $S/p9_lf6 (fin4.sh, ev.sh, probe.sh, cmpcopy.sh, copyeq.py, copydiff.py) and its respell_batch patch v2 ($S/p9_lf6/respell_batch_lf6_v2.patch: the ICOPY `retail` kind and the R4b `via=` column). Use the patch in your own copy only; never edit the shared tools.
4. The rulings in /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md from "2026-12-19 night owner decision" to the end. Read the 2026-12-20 section closely: rule 3 confirmed, R4b and its via / amendment, identical-copy edits, the fitted-text pilot, the differing-definer rule and its extension, header-only kits, the inline_depth scaffold.

Standing points:
- Main's ship check stops a kit when 6b reads "N define the self: M identical" with M < N. Main reads the differing copy first. Put a paragraph in the README naming it and saying why it may stay (pre-existing, unreferenced, outside the closure, and either the same body or the only definer at HEAD).
- A brand-new header with no includers goes to main to read and commit alone. An edit to a header that already has includers goes through the gate, as a header-only kit if needed.
- The census refreshed at db00df9013. If a gate's step 6b compiles thousands of objects, the census cache is stale: ask main for a refresh or a priority pass, and don't wait it out.
- Don't run $S/kitcheck.sh.

Order (from LF6's hand-back):
1. 0x00861E60: port it off its local STLport model, as LF6_CPPLAYER_1 did for 0x00636E90, so its vector<const CAnimationEntry*> push_back copy matches the home 0x005E1EB0.
2. The callers that keep local CCountedPointer / CMeshMorphSet models: 0x00704A80 (T is CGameScriptThing, the PDB has CScriptThing; check), 0x00CB8230, 0x007275C0 and 0x0071E180. Port each one onto the shared header.
3. The two held Resets 0x00403E40 / 0x008AB230: first fix the NEQ ReleaseData copies at 0x00403750 / 0x007E70E0, which are HEAD debt.
4. The rest of HOLDS.tsv, group 3, then group 2, cheapest link clears first. LF6's survey is in $S/p9_lf6/wb_open.tsv; its link-probe part is stale, so re-check each item at HEAD.
Leave the group 1 leads to LF10: CBrainOutput 0x00835620 / 0x0093E760, NoiseCanBeHeardFromPosition 0x006A8240, CRightHandedSet 0x0049CF80 / 0x00778210, the map::operator[] family.

Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF11 and send a final report.
