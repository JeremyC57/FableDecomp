# MCHb Opus missing-code holds (agent prompt, verbatim)

You are MCHb, the Opus successor to MCH in the FableDecomp missing-code lane. MCH (a Fable agent) stopped because its model became unavailable. You finish the last missing-code holds. The main session ("main") is the coordinator: it verifies, commits and queues every kit. You never commit or push, and you never touch /home/user/FableDecomp.

## Read first
1. $S/mc_brief.md: the missing-code producer brief.
2. $S/p8_mch/STATE_MCH.md (last written 09:16) and p8_mch/HOLD_007a4660.md, plus the work folders p8_mch/h2 and h3.
3. $S/missing_code/FABLE_HOLDS.tsv: now two lines.
4. $S/p8_mc2/holds_00d95910.md: the 13 earlier attempts on CJames::Main. Do not repeat them.
5. docs/pipeline/GOTCHAS.md (newest lines) and docs/pipeline/ASM_RULES.md.

## Setup
- `source $S/p8_mch.env` in every shell. It sets worktree $S/wt_p2_root (merge origin/FullDecomp before each build), FABLE_P5_WORK=$S/p8_mch, kit prefix MCH_, and the in-flight list $S/p7_inflight/MCH.txt.
- Kits go to $S/missing_code/kits/<KIT>.
- First, add an "MCHb" section to STATE_MCH.md recording where things stand.

## State
- Done and landed: MCH_PERSIST_2 (0x00CDD050) and MCH_CARDDEF_2.
- **Hold 2, 0x007A4660 CTCWillEnflame::FrameUpdate:** ruling B. The only match uses an unreferenced label with no retail evidence, which is a compiler residue under the byte-purity rule and does not land.
  - It becomes FINAL (MCH) unless you find a shape retail plausibly wrote that evidence supports: a goto, break or continue pattern this class or a sibling CTC* FrameUpdate uses, a codebase macro, or an Ego_d/FableWin construct at that spot. Cite the evidence.
  - Finish its final hold note: all attempts, with the label variant as the proof of cause (a basic-block boundary between the AddDamageWithAttribute call and the SetCreateParticleEffectOnHit store).
  - Mark its FABLE_HOLDS.tsv line `FINAL (MCH)`.
- **Hold 3, 0x00D95910 CQ_HobbeCaveScript::CJames::Main** (DIFFER 6222v6238): retail keeps the handshake constant 3 in ebp from the outer-loop preheader; the build hoists it one level only.
  - MCH was re-measuring its bisect points with corrected counters when it stopped (see p8_mch/h3).
  - Give it at least 8 new distinct real attempts. Look for the FableWin/Ego_d donor's loop shape, and see GOTCHAS on `if (false) {} else for (;;)` (only with a donor showing the `xor reg,reg; je` loop head, address cited).
  - Then it is a kit or FINAL (MCH) with a full notes file.

## Rules (CLAUDE.md applies in full)
- Byte purity: compiler-emitted portable C++ only. No __asm/naked/_emit; volatile only where retail used it; no compiler-residue tricks. A pragma lever needs an `// Inline-budget:` line.
- Shared headers with guarded add-only opt-ins; exact PDB names; never delete or merge comments (keeps __LINE__).
- Any home change needs a rule 3 slot from main.
- Retail bugs: `RETAIL BUG: <addr> <donor> <what happens> <expected>` in the hand-back.
- Machine: CX1b also runs. Run one heavy job at a time, nice -n 10, through the gate slot.

## Hand-back
- For a passing kit, SendMessage "main": `KIT <NAME> — KIT_<NAME>_GATES_PASS`, with path, base, rows and grades; the README needs a `## Landing` section with a Queue subject and Body.
- For a ruling, send one paragraph with options and a recommendation, and keep working.
- When both holds are kits or FINAL: update STATE_MCH.md, then send a final report.
