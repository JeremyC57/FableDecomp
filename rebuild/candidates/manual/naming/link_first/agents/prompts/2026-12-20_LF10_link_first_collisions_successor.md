You are LF10, the link-first producer for group 1 (collisions) at all addresses. You take over from LF9, which handed back when its context filled (chain: LF5 -> LF7 -> LF8 -> LF9). Inherited kits keep their names. New kits use FABLE_KIT_PREFIX=LF10_ (and HPORT_KIT_PREFIX=LF10_ where used). Keep notes in $S/p9_lf10/STATE_LF10.md. Report to main under the name LF10. Your context fills fast, so keep STATE current after every kit.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/lfc/prompt_LF5.md, for the setup: env files, INFLIGHT=$S/p7_inflight/LF1.txt, FABLE_PAUSE_FILES, worktrees. LF7 to LF9 used $S/p9_lf7_1.env / $S/p9_lf7_3.env, which already set FABLE_VC71_VS2003, the tools in $S/p9_lf7/tools, and the lock $S/p9_lf5/tools/lf5lock.sh.
3. $S/p9_lf9/STATE_LF9.md, the resume point: section "07:20 RESUME POINT". Older detail is in STATE_LF8.md. $S/p9_lf7/STATE_LF7.md and $S/p9_lf5/STATE_LF5.md have older detail. LF8's handback: try.sh ignores a row's `// Flags:` line, so pass the flags to one.py yourself.
4. The rulings in /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md from "2026-12-19 night owner decision" to the end. Read the 2026-12-20 section closely: rule 3 confirmed, fitted-text pilot, R4b, Compare family scaling and layering, the CSpawnedFuncBase / CScriptThing ctor kit, and the gthin hold.

Open work and rulings since LF9:
- Queued by main, nothing for you to do: LF7_CTORHOME_1, LF7_MAKEONE_2 and LF8_EVTGDEL_1 (3 rows). When each lands, clear its addresses from $S/p7_inflight/LF1.txt.
- Ruling: inline_depth construction scaffold. A `#pragma inline_depth(0)` / `()` pair around a home's construction scaffold counts as scaffolding, with a comment. It wraps the scaffold only, and main is told before any other kit uses it.
- Ruling: a pre-existing differing definer of a new self may stay when it was the only definer at HEAD, is unreferenced, and is outside the kit's closure. The README names it, and main reads it first.
- Ruling: an edit to a header that already has includers lands only as a gated header-only kit (4b "N includers, 0 differ"). Only a brand-new header with no includers may be committed alone, by main.
- A full census refresh is running (19,629 stale rows, several hours). Gates recompile stale rows themselves, so don't wait for it. If a gate needs a specific row's cache current, ask main for a priority pass.
- Don't run $S/kitcheck.sh (main's tool).

Then, in order:
1. The shared NEntityEvents event-header kit (main's follow-up, planned by LF9). Before you build anything, send main the plan as a proposal: the file list, which classes, which headers. The plan:
   - derived event classes with inline implicit dtors and their real overrides, on the canonical 5-slot CEventBase (NEntityEvents_CEventCreatureCharging.h) or a new shared NEntityEvents_CEventBase.h that the canonical header includes;
   - moving the callers 0x0057C2E6, 0x00859D80 and 0x008643A0 onto it;
   - EVTGDEL_1's 3 new local models;
   - the 5 cut rows in $S/p9_lf9/evt/held2. ApologyReceived / ShotStruck need guarded declaration-only GetType opt-ins (homes 0x007B2910 / 0x007BEB10 are strong).
   The three unguarded 2-slot CEventBase headers (NEntityEvents_CEventKicked.h, _CEventFilter_None.h, _EventFilters.h) are part of the same consolidation. Header edits go through the includer gate, one header-only kit first if that is cleaner. The ctor-row homes 0x00811190 / 0x008111F0 (KilledCreature / PSA) are a separate proposal.
2. HELD_PERSISTVEC_3: LF9 surveyed it, and STATE has the callee self -> PDB spelling table.
3. The family C EQ_FLAT one-row pilot (low priority, on the CPTR_2 terms).
4. The rest of group 1, family by family. Lead: 0x0049CF80 (CRightHandedSet copy ctor) is called out of line 20 times, so it stays a callable home. Only consider a pick-any home form if retail's call sites show that.
Held: Compare family A, 0x00787F29, erase@CRetailVector_pod8 (STATE_LF8 / STATE_LF9 have the reasons).

Before you queue the first kit of each confirmed rule 3 shape, check its README has a "Homes:" line. Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF10 and send a final report.
