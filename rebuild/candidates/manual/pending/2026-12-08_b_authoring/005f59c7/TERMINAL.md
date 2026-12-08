# TERMINAL classification: 0x005F59C7 CTCInventoryAbilities::ConstructPCExpressionsList -- DIFFER(2649v2652), 174 hunks
Agent B12F, 2026-12-08. My grades: 7 (f1, w1, x1, x2, x3, g1, g2; one SRC_FAIL not counted; count_grades.py shows 9 = these + B12A's 2). Row history: ~300 grades
(acctC wfB1 agents 1-12), B12A 2. Best source: $W/differ/005f59c7.cpp (unchanged; every variant below has the same grade, hunk count and leading hunks as it).
This is NOT the mechanical 50-grade terminal: I stopped at 7 because every FableWin-evidenced source difference that earlier agents
had not measured is now measured and none moves the grade or the hunk count. The coordinator may reopen it; the list below says what is left.

## Residue (unchanged, pure register colouring)
Ours: const 0 in ebx for the whole function, textBank in edi in the tail, -1 never enregistered (`push -1`).
Retail: const 0 in edi for the whole function (0x005F5A5A), ebx = inventory piece early, the slot in loop 2, and the -1 piece from the
end of loop 2 to the end (`or ebx,-1` at the loop bottom 0x005F60F8 and on the loop-skip edge 0x005F6122); textBank only in memory
[ebp+5Ch] (stored 0x005F619C, reloaded before each of the four GetTextBySymbol calls). 3 bytes = displacement encodings.

## New this run: the WHOLE FableWin body (0x01EC9345) and FableWin.pdb module 259 read against the draft
FableWin has, and the draft lacked (all now measured):
1. the VC6 for-scope macro in front of both loops (`xor eax,eax ; je ; jmp after` at 0x01EC946F and 0x01EC9966);
2. `long tot_num_of_expressions = 0;` before loop 1, incremented after the switch, never read;
3. loop 1 counter `long count` (PDB), compared unsigned against items.size(); loop 2 counter `unsigned long count`;
4. loop 1 test as one `if (pthing_def->GetSubDef(&sub) && GetDefinitionManager().GetDef(sub->..., &def))`, `EExpressionInventoryType
   exp_type` in its own block, an ASSERT on the first GetDef's result;
5. `CComponent* pexpressions_list_component = 0; CList* pexpressions_list = 0;` then CreateComponent and GFDebugPDynamicCast;
6. `std::vector<long>& assigned_things = ptc_inventory->GetQuickAccessItems();` used for size() and every element read;
7. the sprite arm as `if (psprite_in_child) { CSprite* psprite_in_child_real = GFDebugPDynamicCast(...); if (real && assigned_things[count] != 0) ... }`;
8. accessors GetParentThing(), GetItemsMenuEntries(), GetAssignedIcons(), `.Get()` on the counted pointers.
The tail (rTextBank reference, `CWideString menuparam;`, 4 x assign + category call, `return pexpressions_list;`, scope-end dtors) is
the draft's text, as B12A found.
PDB local names (one PDB set) for whoever lands this later: ptop_list, pframe, items, expressions_catA..D, rTextBank, pmanager,
pexpressions_list_component, pexpressions_list, tot_num_of_expressions, pdummy_bottom_left, ptitle, ptc_inventory, assigned_things,
pmiscthingsdef, pexpressions_container, menuparam, count, pthing_def, pexpression_def, pexpression_sub_def, exp_type,
pexpression_containment, name, paction_observe, paction_observe_dropped_event, paction_assign_expression, pchild, psprite_in_child,
psprite_in_child_real, paction_on_nowhere, paction_draggable_observe, paction_set_expression_to_assign.

## Hypotheses tested this run (each DIFFER(2649v2652), 174 hunks, the baseline's result; bytes not compared one by one)
- f1: for-scope macro `#define for if(0) { } else for` defined just above the function (GOTCHAS 442; unknown to wfB1 agents).
- w1: f1 + items 2-7 above (existing opt-in FABLE_RETAIL_INVENTORY_EXPRESSIONS_PASS26 for GetQuickAccessItems).
- x2: w1 + the loop-1 GetDef assert as the release dead arm (FABLE_RETAIL_ASSERT_DEAD_ARM) at FableWin's position.
- x1: x2 + FABLE_RETAIL_GFDEBUGPDYNAMICCAST_ASSERT (the two debug casts' assert arms).
- x3: w1 + an empty `if (!GetDef(...)) { }` on the loop-1 result.
- g1 / g2: the for-scope macro defined BEFORE every include (landed-row placement), so header loops get the dead `if` too -- in
  particular the `for` of the vector destructors' __destroy_aux, which sits exactly where the earlier agents' model needs a code-free
  cut (after the 4th category call, before the vector frees). On the draft (g1) and on w1 (g2).
Earlier negatives (not repeated; wfB1 NOTES): scopes, zero-code constructs, late-folded conditions, __assume, _ReadWriteBarrier,
header opt-ins, pragmas, flags, k unused locals, dead asserts at five tail positions, GetTextBank respellings, arm duplication.

## What retail would need (earlier agents' c2 priority traces, not re-measured by me)
Tail block: textBank priority 56 beats const 0 (48). Retail's colouring is reproduced exactly only with a block boundary after the
4th category call that leaves no code (plus no inline-`this` temporary for GetTextBank, or a second boundary right after the
textBank declaration). The only constructs that give it are a real diagnostic branch or a try/catch (EH frame); neither is in
FableWin's code and neither is acceptable.

## Follow-up pass (coordinator request, same day): 14 more grades, nothing moves
Byte comparison: the baseline and every variant were graded one at a time and the compiled function (the leaf's COMDAT section from
the grader's object, relocation fields as emitted) was dumped and hashed after each grade. All 14 dumps are IDENTICAL (same 865
instructions, same bytes): b0, f1, w1, x1, x2, x3, g1, g2 and the new d1, d2, m1, m2, m3, m4. So the earlier "same grade and hunk
count" results were exact byte identity, and no colouring change is hidden. (Own dump tool; cmpcopy.py / copydiff.py exist only in
other rows' folders and were not used.)
- d1 / d2: FableWin's declaration order as text (pmanager, pframe, pmiscthingsdef, then the inventory pointer) on the draft / on w1.
- m1 / m2: `#define for if (0) ; else for` above the function / before every include.
- m3 / m4: `#define for if (false) {} else for` above the function / before every include.
Line records: no Ego_d line-record tool is on the lane; FableWin.pdb's line table for this function (module 259, llvm-pdbutil -l,
source lines 3044..3214 of tc_inventory_abilities.cpp, 108 records) was read instead. Tail: 3197 rTextBank, 3199 menuparam,
3201/3202, 3204/3205, 3207/3208, 3210/3211 (assign + category call, one blank line between pairs), 3213 `return`, 3214 `}`. There
is exactly one line (3212) between the 4th category call and the return, the same single-line gap as between the other pairs: no
room for a hidden statement, scope or macro line at the place the colouring model needs a cut.

## Not tested (what is left for anyone who reopens it)
- Ego_d's own line records (FableWin's were read; both are VC10 debug builds of the same source).
- Compiling the row inside its real translation-unit order (not available to an agent; the object-order build mode is closed).
Classification: compiler-internal colouring block structure with no source spelling known after ~325 recorded grades and a full FableWin
statement-level comparison. No policy question, no other account's work involved.
