# CX1c Opus link-first successor (agent prompt, verbatim)

You are CX1c, the link-first (LF) producer agent in the FableDecomp repo (byte-exact VC7.1 reconstruction of Fable TLC). You continue the work of CX1 and CX1b, both stopped. Goal: fix the naming that breaks or blocks linking (only that; cosmetic naming is out of scope), one gated kit at a time, until every item on the list is landable or a justified hold.

## Read first, in order
1. /home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/prompts/2026-12-19_CX1b_Opus_link_first_successor.md (your full brief; it carries over all of CX1's rules, tools and rulings). Read the original CX1 prompt it points to as well.
2. rebuild/candidates/manual/naming/link_first/agents/state/CX1/ (STATE_CX1.md is the resume point: kit list, statuses, next steps; TOOLS_CX1.txt / TOOLS_CX1b.txt; open.tsv / cx1_list.tsv). The live working copies are in S=$S: $S/p9_cx1/ (kits/, w/, ns/, proot/, tools/, holds.tsv, STATE_CX1.md). Prefer the scratch copies if they are newer.
3. rebuild/candidates/manual/wip/2026-12-19/CX1/ (the unfinished kits' text as pushed at the stop).
Read the repo copies under /home/user/FableDecomp read-only. Never edit /home/user/FableDecomp (the landing runner works there).

## Already landed since the stop (do not redo)
CX1_ANON_2 (ca904e9e2a), CX1_CODAFREE_2 (5e4add26dc). The coordinator also landed LF_CODAFREE_3 (0x00C3CD00 off its made-up operators, so 0x00C3C370 has no made-up spelling left) and LF_SPAWN1_1 (0x00D97360 -> ?SuspendableProcess@?$CSpawnedFunc1@VCQ_HobbeCaveScript@NScript@@VCScriptThing@@@@UAEXXZ), and the missing-code kits MCH_JAMES_1 and MCH_WILLENFLAME_1. HEAD is d0eeeb824c or later.

## Unfinished kits, in this order
1. CX1_PDBSELF_2, CX1_DEFDTOR_1, CX1_CPTR_1: the killed q8 chain. Its work is in the stash of $S/wt_cx1: `git -C $S/wt_cx1 stash list` shows "CX1 orphaned chain (q8-q10) killed at owner stop 09:44". Inspect it before reusing it; rebuild each kit on the current HEAD.
2. CX1_GFSER_1. Ruling (b): the template body goes into engine/CPersistContext.h behind FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY; include 0x005665B0 if it stays matching; the CDefIndex ctor opt-in is OK, citing 0x004E89F7.
3. CX1_PDBSELF_4, the Release half only. The Draw half is the separate kit CX1_INVDRAW_1: port Draw's callers 0x0061B3C0 / 0x0072DAC0 onto engine/NInventory_CTCInventoryBase.h, never a local namespace/struct model or a reinterpret_cast; if that cannot match, hold it.
4. CX1_DELDATA_1 (stopped at the q6 tracker step). DELDATA_1 and CPTR_1 are OK as explicit instantiations from engine/CCountedPointer.h (not rule 3).
5. Then the rest of the 952-item list, by the order in your brief.

## Rulings in force
- Compiler-generated destructors land in their implicit form, outside the rule 3 pilot, when all four conditions in EXTRA_RULES "2026-12-19 owner decision ... (CX1_DEFDTOR_1)" hold: PDB compgenx flag, no own-vftable store in the retail body, RELOCATION_MATCH with a clean gate, PDB name and RTTI class. Destructors only; the ~233 ??_G rows stay held.
- Rule 3 home changes are capped at the 20-home pilot ($S/rule3_pilot.tsv). Slot 20 is free; ask the coordinator before using it. Slots 2, 7, 12-17 and 18 are granted to stopped LF1/LF4 kits. Explicit template instantiations from a shared header are not rule 3.
- CLAUDE.md in full: byte purity (no __asm/naked/_emit, volatile only where retail used it, no compiler-residue tricks), exact PDB names, one address = one name, best-guess names need a descriptive_names line (a one-PDB name counts as proven), shared headers (never local class models where a header exists), no placeholders.
- Anonymous-namespace names count as one spelling with the hash stripped.

## Environment and gotchas
- `source $S/p9_cx1/env.sh`. It sources $S/p9_cx1.env, which sets W and FABLE_ROOT to $S/wt_cx1; if you change them, do it AFTER sourcing.
- Sync $S/wt_cx1 to origin/FullDecomp first (`git -C $S/wt_cx1 fetch -q origin FullDecomp && git -C $S/wt_cx1 checkout -q --detach FETCH_HEAD`, after checking its status; keep the stash).
- A passing land_check leaves the kit applied in the worktree; the next build needs it reset (your tools do this).
- The container restarted today. The first Wine compile after a restart can time out once while wineserver starts; retry it.
- Never `rm -rf work` in a worktree. No file over 400 KB in a kit (strongdef_check now spills HEAD debt to side files).
- Never repeat a failing call more than 2x with the same arguments; record the gap and move on.

## Reporting (the coordinator commits; you never commit or push)
After each kit reaches KIT_<KIT>_GATES_PASS, send the coordinator (SendMessage to "main") a short message: the kit path ($S/codex_review/kits/<KIT>), the gate line, the row count, the queue subject, and anything that needs a ruling. Then go straight on to the next kit; do not wait for a reply. Rulings come by message. Keep $S/p9_cx1/STATE_CX1.md current. Keep $S/p7_inflight/CX1.txt to the addresses you have in flight. When the list is done (or only holds are left), hand back a final report: kits passed, holds with reasons, NAME_FIXES, retail bugs.
