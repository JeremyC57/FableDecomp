# BLOCKED (technical, not policy): 005f59c7 CTCInventoryAbilities::ConstructPCExpressionsList -- DIFFER(2649v2652)
Agent B12A run 3, 2026-12-08. Grades this run: 2 (count_grades.py). Best source: $W/differ/005f59c7.cpp (= wfB1 draft; codex pass26
draft grades identically).

Honest classification: no policy ruling and no other account's work holds this row. It is held by a compiler-internal colouring
block structure with no known source spelling. Agents 8-12 of acctC wfB1 (~300 grades, rebuild/candidates/manual/pending/
2026-11-16_acctC_open/wfB1/NOTES.md) asked the coordinator to classify it "blocked: compiler-internal block structure" unless
FableWin.exe / Ego_r donor bytes turned up; that request was never answered.

What I checked today (what was new since the twelfth agent):
1. Today's headers (after A's DEF58 CTCInventory landing): both drafts regrade DIFFER(2649v2652), 174 hunks, unchanged.
2. FableWin.exe bytes (now on the lane): the debug body 0x01EC9345 has exactly the draft's tail text (textBank reference local from
   PeekComponent().GetTextBank(), default-built categoryTitle, 4x assign + ConstructPCExpressionCategoryList, return subList, then
   only scope-end dtors in reverse declaration order). No extra statement, scope or branch exists where retail's colouring needs a
   code-free cut (after the 4th category call, before the vector frees). So the debug build gives no source construct either.
Residue (unchanged): ours textBank takes edi (prio 56 = tail block K 8 x cost 7) before const 0 (48); retail const 0 edi, the -1
tail piece ebx (`or ebx,-1` x2, 6 push -1), textBank homed in [ebp+5Ch]. Reproduced exactly only by a diagnostic real branch or a
try/catch (EH frame) after the 4th call -- neither acceptable.

Ask: either (a) classify the row blocked/terminal as compiler-internal (agents 8-12's request), or (b) route it straight to B12F
without the 50-grade burn. I did not spend grades re-measuring ~300 recorded negatives.
