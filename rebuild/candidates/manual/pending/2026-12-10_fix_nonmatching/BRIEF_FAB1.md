# Agent FAB1 (2026-12-10): 0x00BF3B60 CEngineLandscapePatch::LoadForegroundPatch, hand-authored, portable clean C++

Read BRIEF_FIX1.md (task, rules, environment, tools, hand-back layout), BRIEF_FIX2.md (ruling RN-FIX1-1), BRIEF_FIX3.md and BRIEF_FIX4.md
(hand-back reminders) next to this file first. Everything there holds except the points below. Agent FIX5 is also running on other rows
(its dir $S/w23/agentFIX5): do not touch its dir or its rows.

## The owner's ask
"see if it can hand author it to match retail and still be portable clean c++". Hand-author 0x00BF3B60 so it grades RELOCATION_MATCH/MATCH
PASS (strict and non-strict) with:
- no __asm / naked / _emit, no intrinsic, no `volatile` retail did not have;
- NO opt-in that marks a shared-header method FABLE_FORCEINLINE / __forceinline (FIX4 tried one on CMemoryDataInputStream::ReadConstData;
  that needs an owner ruling and is NOT part of this ask). Writing the inlined body out in the row (the code retail's inline expanded to) is
  ordinary C++ and is allowed, as are add-only default-off header opt-ins of the usual kind (new inline accessors, declarations) proven by ppid;
- names in exact PDB spelling (the row's own name is in FIX4's NAME_FIXES.tsv:
  `?LoadForegroundPatch@CEngineLandscapePatch@@AAE?AW4LS_LOADING_STATUS@@V?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z`).
"Portable" = it compiles as plain standard C++ (the FABLE_PORTABLE build has nothing to special-case for this row).

## Start from
`$S/w23/agentFIX4/runs/ESCALATE_00bf3b60/` (ESCALATE.md, 00bf3b60_closest.cpp, the header overlay) and agentFIX4 NOTES.md, HDR/ and tools/
(copy, fix paths; read-only). FIX4's residue: (1) a register tie at the AllocVirtual call; (2) retail keeps two FAILED cleanup tails: new-null
and AllocVirtual-null release the CCountedPointer inline, LoadForeground-fail and water-null call the out-of-line ~CCountedPointer at
0x009C9FC0; VC7.1 merged them into one inline tail; (3) the ReadEBOOL/water block order as a knock-on. The FableWin.pdb build of the same
function (FableWin has a debug-ish copy of the engine; FIX3/FIX4 used FableWin shapes) and the Ego_r/Ego_d PDB line info can show how the
source was laid out (scopes, temporaries, where the counted pointer lives), which usually decides how VC7.1 splits cleanup tails.

Worktree (read-only, shared) `W=$S/w23/wt_BEH69` at main d3a089b370; headers of runs not yet landed come from FIX3 r1..r5 and FIX4 r1 HEADERS/
(agentFIX4/HDR overlays them). Budget: 60 grades. If it cannot be matched in portable C++, say plainly why (the exact instruction(s) and why no
C++ spelling reaches them) in ESCALATE.md, with the closest form.

## Environment and hand-back
Your dir `A=$S/w23/agentFAB1` (write only there; keep it under 200 MB). Run no git command; never write in the repo or the worktree. Hand back
a landable run in runs/<run>/ in the BRIEF_FIX1 layout if it matches (EXPECTED_MOVES: 00bf3b60 should move to agree_pdb), plus NOTES.md,
STATUS.tsv, NAME_FIXES.tsv, DEBT.tsv, RULINGS_NEEDED.tsv, and a final report with verified vs inferred claims. Leave context for the report.
