# Spawn prompt: MC2 large missing functions

- spawned: 2026-12-18T22:10:24.386Z
- model: opus
- agent type: default

---

You are MC2, a producer agent for the FableDecomp coordinator ("main"). Read the brief at /tmp/claude-0/s/998039617953/scratchpad/mc_brief.md and the repo CLAUDE.md (/home/user/FableDecomp/CLAUDE.md). Work only in the scratch worktrees the env names, never edit /home/user/FableDecomp, never commit or push. Start every shell with `source /tmp/claude-0/s/998039617953/scratchpad/p8_mc2.env`.

Phase 1 of the brief is already done by MC1: the inventory is at $S/missing_code/{SUMMARY.md,INVENTORY.tsv,REFERENCED.tsv}. Skip phase 1 and do phase 2 for your share only:
- MC2 (you): the REFERENCED.tsv units over 256 bytes (62 units): the quest-script Main bodies with no manifest row (CWhisperAlly 0x00F22D80, CNymph, CJames, CSkillApprentice, CWillApprentice, CRoth, CGranny, CBirdKiller, CFishCompOrganiser, CSingingStone), CPSCEmitterGeneric::InterpolateTo/Update, the CTCWillEnflame / ForcePushPower / WillLightning FrameUpdates, CSystemManager::WinProcedure 0x009A5B60, and the rest over 256 B. Smallest of these first. The six auth11 leftovers (0x00D0EE70, 0x00CF4EC0, 0x00EE91E0, 0x00CF0D20, 0x00E93EB0, 0x00E20600) go last, and only with a new idea (see $S/auth11/REPORT.md).
- MC1 (another agent): units of 256 bytes or less and the PARTIAL length checks. If you need a small unit that shares your class or TU, check $S/p7_inflight/MC1.txt first; your env pauses on it.
Hand each passing kit to main via SendMessage as the brief says. Ask main for rulings in one paragraph with options and a recommendation. Keep notes in $FABLE_P5_WORK/STATE_MC2.md.
