# 00d6d080 header opt-ins -- touches T1B1-area header (engine/CQ_HangingTreeEvilScript.h)

`engine/CQ_HangingTreeEvilScript.h` = current repo header + one add-only section `FABLE_RETAIL_CQ_HANGINGTREEEVIL_INTRODUCTION`:
`void Introduction(); // 0x00D6D080` (declaration only, same form as the existing CHECKBANDITFOLLOWSTATUS / CONCLUSION sections).
Evidence: ?Introduction@CQ_HangingTreeEvilScript@NScript@@QAEXXZ in Ego_r.pdb (0x00D88D80) and FableWin.pdb (0x03779210); only caller
DoMission 0x00D6BFA0 (call at 0x00D6C1F8). The draft's chunk-831 define FABLE_RETAIL_CQ_HANGINGTREEEVILSCRIPT_INTRODUCTION is not in
today's header. pin_asserts: pinned 0 (no asserts added or moved).

Run 5 (2026-12-08): overlay rebuilt from the CURRENT repo header (keeps T1B1's FABLE_RETAIL_CQ_HANGINGTREEEVIL_WATCHFORMISSIONEND), with the
INTRODUCTION section added after CONCLUSION; pin_asserts pinned 0. p2 regraded RELOCATION_MATCH on it; strict vland PASS. The old overlay is
kept as ../hdr_old_CQ_HangingTreeEvilScript.h.bak. Link test beside the re-ported 0x00CD3DA4: see ../../00cd3da4/NOTES.md.
