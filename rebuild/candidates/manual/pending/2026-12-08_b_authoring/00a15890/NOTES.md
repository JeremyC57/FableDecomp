# 0x00A15890 CNavigatorManager::OutputWorld -- open (B12B run 3), best DIFFER(1983v1973) (recorded draft, regraded b0), 2 grades

Lessons that apply: inline budget decides the pre-loop push_back expansions (MATCHING_PLAYBOOK "callee-body visibility"); tail merging
(cross-jumping) needs identical arg setups; FableWin debug-only error messages leave their test's calls in release.

## FableWin map (new this run; FableWin 0x031C7810, ret 8 at 0x031C86E0; fw.txt, names via ../00816410/tools/fwnames.py fw.txt)
- first node: `if (node->IsSwitchable())` area + fprintf(4) + open.push_back; `else if (node->IsNavigable())` (retail: inline !Blocked
  test [esi+0xf]) area, then `switch (node->GetPreferabilityCost()) { case 0: fprintf(0); case 0x80: fprintf(2); default:
  if (node->GetPreferabilityCost() != 0x40) <debug error message: DoErrorMessage with "..." + GFIntToCharString(cost), line 0x14E>;
  fprintf(3); }` then open.push_back; else GFDebugPDynamicCast<const CNavBlockedQuadTreeNode*>(node) + copy ctor + both push_backs.
- RETAIL keeps the default arm's second virtual call (0x00A159D4 `call [eax+20h]`, result unused): the error message vanished in
  release but its `if (cost != 0x40)` test's call did not. The old draft fakes this with `return node->GetPreferabilityCost() ? 3 : 3`
  in an invented helper GetOutputType (not landable). The evidenced form is the FableWin switch with an empty-bodied if
  (`// Inferred:` line), v/s1.cpp.
- in-loop: the same switch WITHOUT the 0x40 test (FableWin 0x031C8349..0x031C84C2); retail keeps three per-case arg setups joined at
  the fprintf call (0x00A15D0A..0x00A15DEF), i.e. the FableWin switch.
- retail first-node: the three cases are cross-jumped right after `push K` (one shared fld/fstp setup, file in edi).

## Grades
- b0 (recorded draft, unchanged): DIFFER(1983v1973), 129 hunks.
- s1 (FableWin switch in both places + inferred 0x40 test): DIFFER(2335v1973): +93 insns. The in-loop now has retail's three
  per-case setups, but the first-node switch is NOT cross-jumped in ours (three full setups) and the first open.push_back is still
  expanded inline (retail calls 0x00A17400 at all three pre-loop sites). Both are inline-budget / register effects of the rest.
- Not done: moving off the local `#define CNavigatorManager CNavigatorManagerLayout` device to engine/CNavigatorManager.h (it already
  declares OutputWorld / GetNextNeighbour under FABLE_RETAIL_NAV_WIDTH_PASS30; GetNodeAt needs an add-only opt-in). Needed before landing.
