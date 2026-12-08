# Landing nfb14_lsize (2026-12-08): 0x00615220 list<CIntelligentPointer<CThing>>::size (B's acctB_b12b19 line 14470)

Agent NFB14 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB14.md`), coordinator account A. Agent README: AGENT_README.md.

## No fold (RN-NFB14-1, coordinator: closed as "no fold")
- Retail has no ICF here: the same 24 bytes sit at 54 separate addresses.
- 0x00615220 has exactly one caller, 0x0093AADF, whose FableWin twin calls `list<CIntelligentPointer<CThing> >::size`.
- The self already carried that FableWin spelling (agree_pdb). Only the catalog label changes: from the CGuiControlTreePane::SortTreeRecursively
  stand-in to `std::list<CIntelligentPointer<CThing>, ...>::size`.
- No fold_list lines, no table change, no tracker move.

## Landing
Lander: 1 landed, 0 held. Multi-target lines: 21 -> 21. Strict MATCH. pk: no NEQ.
