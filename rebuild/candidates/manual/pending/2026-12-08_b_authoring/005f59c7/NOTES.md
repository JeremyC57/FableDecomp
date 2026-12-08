# 005f59c7 CTCInventoryAbilities::ConstructPCExpressionsList -- B12A run 3 (2026-12-08)
Lessons that apply (from wfB1 agents 1-12, codex pass26/31):
- Residue is pure c2 colouring: textBank (prio 56 = tail-block K 8 x cost 7) wins edi before const 0 (48). Retail needs a code-free
  colouring cut after the 4th category call (+ no GetTextBank inline-this, or a 2nd cut before categoryTitle's ctor).
- ~300 measured negatives (scopes, zero-code constructs, late-folded conditions, __assume, _ReadWriteBarrier, header opt-ins,
  pragmas, flags, try/catch (EH frame), arm duplication). Never repeat them.
- MSVC resolves stlport/fable_containers.h through the includer's directory: overlay copies are inert unless the row includes it first.

## Run 3 (B12A): 2 grades, bounded check of what is new since the twelfth agent
- Baseline on today's headers (after A's DEF58 CTCInventory landing): wfB1 differ (v/b0.cpp) and codex pass26 draft (v/c0.cpp)
  both DIFFER(2649v2652) hunks=174 -- unchanged.
- FableWin.exe bytes (now on the lane; agents 8-11 said only these could reopen the row): fwdis 0x01EC9345 len 0x1B37 (fw/fw.txt).
  Tail = exactly the draft's text: `const CDataBank& textBank = PeekComponent().GetTextBank();` (PeekComponent 0x02191560 ->
  GetTextBank 0x0187B450, stored in the reference local [ebp-88h]), `CWideString categoryTitle;` default ctor, 4x
  `categoryTitle = textBank.GetTextBySymbol(CCharString)` + ConstructPCExpressionCategoryList(categoryTitle, subList, vec, parent,
  CCharString ring, CCharString tag), `return subList;`, then scope-end dtors only: ~CWideString(categoryTitle), 3x
  ~CCountedPointer<CComponent> (title, positionDummy, itemsContainer), 5x ~vector<pair<long,long>> (stealth, alignment, renown,
  social, all), ~CDefPointer<const CUIMiscThingsDef>. No extra statement, helper, scope or branch between the 4th call and the
  dtors, so the debug build gives no source construct for the cut. The inline-this of GetTextBank is real (debug calls it through
  PeekComponent's result), so model A's "no #78" has no evidence either.
Decision: nothing new -> BLOCKED.md (technical, not policy).

# B12F (2026-12-08)
Lessons applied: (1) FableWin's WHOLE body, not only the tail, read statement by statement (rows 00879070 / 009552c0 fell to that);
(2) GOTCHAS 442 / B24 brief: FableWin opens both loops with `xor eax,eax ; je ; jmp after` = the VC6 for-scope macro
`#define for if (0) {} else for`, a code-free construct that moves c2 block structure -- not known to wfB1 agents 1-12 (lesson
dated 2026-11-19, their work 2026-11-15/16); (3) FableWin.pdb locals the draft lacks: tot_num_of_expressions (long, counted in
loop 1), pexpressions_list_component + pexpressions_list (both null-initialised first), `assigned_things` reference to
GetQuickAccessItems(), `long count` in loop 1, exp_type, psprite_in_child_real.
## B12F result: 7 grades, all the baseline's grade and hunk count -> TERMINAL.md
f1 (for-scope macro above the function), w1 (FableWin statement list: tot_num_of_expressions, long count, && test, exp_type block,
null-initialised two-step sub list, assigned_things reference, two-step sprite test), x1 / x2 / x3 (FableWin's assert positions as dead
release arms / empty if), g1 / g2 (for-scope macro before all includes, so the vector destructors' loop gets it): each
DIFFER(2649v2652) hunks=174. differ/005f59c7.cpp unchanged. FableWin.pdb local names are listed in TERMINAL.md.
## B12F follow-up: 14 more grades (21 of mine in all), every compiled function byte-identical to the baseline
d1/d2 (FableWin declaration order), m1-m4 (the two other for-scope spellings, above the function and before all includes) and a
re-grade of b0, f1, w1, x1, x2, x3, g1, g2: one hash for all 14 function dumps. FableWin line table read (3044..3214): one line
between the 4th category call and `return`. TERMINAL.md updated.
