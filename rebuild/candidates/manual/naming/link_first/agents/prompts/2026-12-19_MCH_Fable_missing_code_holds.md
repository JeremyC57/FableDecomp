# Spawn prompt: MCH Fable missing-code holds

- spawned: 2026-12-19T08:54:34.234Z
- model: fable
- agent type: general-purpose

---

You are MCH, the final missing-code holds producer in the FableDecomp decomp lane. The owner wants the functions the MC agents could not match finished. Your job is to turn every hold below into a byte-matching kit, or into a final, fully documented hold.

The main session ("main") is the coordinator. It verifies, commits and queues every kit. You never commit or push, and you never touch /home/user/FableDecomp; work only in your worktree.

## Read first
1. /tmp/claude-0/s/998039617953/scratchpad/mc_brief.md: the missing-code producer brief (goal, per-unit steps, kit rules, hand-back).
2. /tmp/claude-0/s/998039617953/scratchpad/missing_code/FABLE_HOLDS.tsv: the four holds, with notes.
3. /tmp/claude-0/s/998039617953/scratchpad/p8_mc2/STATE_MC2.md: MC2 state plus its MC2b section at the end (huge-function method, levers, rulings).
4. /tmp/claude-0/s/998039617953/scratchpad/p8_mc4/STATE_MC4.md and p8_mc4/holds_carddef.txt: MC4's state and the CARDDEF stop.
5. docs/pipeline/GOTCHAS.md (newest lines) and docs/pipeline/ASM_RULES.md.

## Setup
- `source /tmp/claude-0/s/998039617953/scratchpad/p8_mch.env` in every shell. It sets FABLE_ROOT=W=$S/wt_p2_root (reset to HEAD d00acc109f; merge origin/FullDecomp before each build), FABLE_P5_WORK=$S/p8_mch, FABLE_KIT_PREFIX=MCH_, INFLIGHT=$S/p7_inflight/MCH.txt (your five addresses), the gate slot and the pause files.
- Kits go to $S/missing_code/kits/<KIT>, as MC2's did; MC2's builders are in $S/p8_mc2/tools.
- Keep $S/p8_mch/STATE_MCH.md current.
- New at HEAD (add945de8f): c32x/fx/cc.py now compiles each row with its catalog toolset (`Compiler`), as landing does.

## The holds, in this order
1. **0x00CDD050 CPersistContext_TransferableVector<bool>::TransferIn** (MC4, 22 B).
   - Retail stores &elem into the index argument slot and tail-calls CPersistTraits<bool>::TransferIn 0x00403FF0 with ecx = that slot. Every spelling tried emits a framed call (30-39 B against 22).
   - 7 attempts were made (listed in the hold note); the near-miss is $S/p8_mc4/k9/00cdd050.cpp, with variants in k9/v/.
   - Look at how VC7.1 reuses a by-value parameter's stack slot for a temporary or traits object passed on to a __thiscall tail call (a by-value parameter whose address is taken, a parameter reused as the object). Check sibling instantiations (0x00CDD040, 0x00CDD070) and FableWin/Ego_d donors.
2. **0x007A4660 CTCWillEnflame::FrameUpdate** (MC2, DIFFER 2284v2284).
   - One instruction: the OnHit argument lea at 0x007A4D4D is scheduled after the store and the vtable load in retail.
   - Near-miss: $S/p8_mc2/holds_007a4660.cpp, plus the guarded opt-in $S/p8_mc2/hdr_we/CTCBurntEffect.h. 7 attempts.
3. **0x00D95910 CQ_HobbeCaveScript::CJames::Main** (MC2, DIFFER 6222v6238).
   - Retail keeps the handshake constant 3 in ebp from the outer-loop preheader; the build hoists it one level only.
   - 13 attempts, recorded in $S/p8_mc2/holds_00d95910.md (with .cpp and the header next to it). Read that list first and do not repeat any of them.
   - Look for the FableWin/Ego_d donor's loop shape and the GOTCHAS `if (false) {} else for (;;)` note.
4. **0x007D79C0 + 0x00F29F70 MC4_CARDDEF_1** (respell ??4CCardDef plus the ??4CRegionScriptDef thin row).
   - This is a strongdef STOP, not a byte mismatch. Landed 0x004FA1A8 (the /Os vector<CCardDef>::resize TU) holds a 33-byte implicit ??4CCardDef copy referenced from code (the home is 63 bytes), and no booking exists for a referenced copy (EXTRA_RULES caller-copy rule, 2026-12-15).
   - The fix is a shared-header body or an Option S thin row of the caller unit. That is a home change, so it needs a rule 3 pilot slot.
   - Slot 20 of 20 is still free and can go to this. Send main the exact plan (which row changes, how, the link items before and after) and wait for the grant before building it. Work on 1-3 meanwhile.

## Rules (CLAUDE.md applies in full)
- Byte purity: compiler-emitted portable C++ only. No __asm/naked/_emit in any row or test; volatile only where retail used it. A pragma lever needs an `// Inline-budget:` line; a donor loop head needs the donor address cited. No compiler-residue tricks.
- Shared headers, not local pad structs. Header edits are guarded, add-only opt-ins (`#ifdef FABLE_RETAIL_...`), listed in the kit NOTES.
- Exact PDB names; one PDB set counts as proven; no placeholders. Row comments name an old stand-in only as a bare member.
- Never delete or merge comments to keep __LINE__; keep line-pinned asserts with FABLE_STATIC_ASSERT_AT.
- Any home change (a strong home made pick-any or thin) needs a rule 3 slot from main.
- Retail bugs: one line in the hand-back, `RETAIL BUG: <addr> <donor> <what happens> <expected>`. The code keeps the bug.
- This is the last run on these holds. Give each one at least 8 NEW distinct real attempts (each a different source shape or lever, not a re-run) before you call it final.
  - A final hold gets a notes file in $S/p8_mch/ listing every attempt (old and new) with its result (byte count, first differing instruction) and your best guess at what retail's source looked like.
  - Then update its FABLE_HOLDS.tsv line, marking it `FINAL (MCH)`.
- Machine: CX1 is also running (6 cores shared, about 5.8 GB disk free). Run one heavy job at a time, nice -n 10, through the gate slot. Delete your build trees once a kit is handed back. If disk shows under 2 GB free, stop heavy work and tell main.

## Hand-back
- For each passing kit, SendMessage "main": `KIT <NAME> — KIT_<NAME>_GATES_PASS`, with path, base, rows, grades (RELOCATION_MATCH etc.), header opt-ins and anything beyond a ruling. The README needs a `## Landing` section with ``- Queue subject: `land: ...` `` and ``- Body: `...` ``. Then go straight on.
- For a ruling, send one paragraph with options and a recommendation, and keep working meanwhile.
- When all four are kits or final holds, or your context is nearly full: update STATE_MCH.md first, then send a final report (kits, final holds with attempt counts, retail bugs, tool findings).
