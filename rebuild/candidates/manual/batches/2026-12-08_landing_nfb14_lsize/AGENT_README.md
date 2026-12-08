# Run lsize (agent NFB14): 0x00615220 is list<CIntelligentPointer<CThing> >::size. There is no fold.

**Serves:** account B's queue line acctB_b12b19, line 14470 (B's NAME_FIXES_0093aa40.tsv).

**Row (1):** 0x00615220, rebuild/src/compiled/00/61/CGuiControlTreePane_SortTreeRecursively_00615220.cpp. The source is unchanged: rows/ equals orig/.
- The self is already `?size@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QBEIXZ` (NF391).
  It is the FableWin.pdb spelling (0x020B1260). It is not in Ego_r or Ego_d: one PDB, used as proven.
- At HEAD the tracker already reads agree_pdb (pdb_sets = fablewin). The only stale item is the catalog label `CGuiControlTreePane::SortTreeRecursively`, a propagated stand-in.
- **This run changes:** relabel.tsv `00615220 std::list<CIntelligentPointer<CThing>, std::allocator<CIntelligentPointer<CThing>>> size`
  (reloc_identity.label_agrees: True). The lander may rename the file to match.
- **No table change** (the binding `?size@...CIntelligentPointer@VCThing...` 00615220 0093aa40 stays). No tracker move. No header change.

## The fold question: no fold_list line
B's line calls 0x00615220 "one of several ICF-folded STLport list::size instantiations". The evidence says retail folds nothing here:
- **Retail has no ICF.** See GOTCHAS, landing nf380 (a /DEBUG link with linker 7.10, /OPT:NOREF,NOICF).
- The same 24 bytes (`8b118b0a33c03bca740d8d9b000000008b09403bca75f9c3`) occur at **54 separate addresses** (evidence/TWINS_scan.txt).
  - Each twin is its own instantiation. evidence/TWINS.tsv lists each twin's self, catalog label and callers.
  - The landed twins include 0x005143E0 list<CThingAICreature*>, 0x004B87D0 list<CQuestManager::CBoast>, 0x006CD240 list<CNavWayPoint> and 0x00DA0ED0 list<CScriptThing>.
- **0x00615220 has exactly one caller**, 0x0093AADF in CAIStateGroup_BanditSitRoundCampfire::InitCreaturePosition 0x0093AA40 (`lea ecx,[esp+10h]`, its local list).
  - FableWin's InitCreaturePosition calls `?size@?$list@V?$CIntelligentPointer@VCThing@@@@...` on that local list (0x02B7D3E7 / 0x02B7D411).
  - So the only instantiation that reaches this address is list<CIntelligentPointer<CThing> >.
  - No other reference: the E8/E9 rel32 scan finds that one call, and a whole-file scan for the absolute dword 0x00615220 finds none (list::size is not virtual).
- PDB check:
  - FableWin names this instantiation once (0x020B1260).
  - Ego_r and the carved Ego_d have no list<CIntelligentPointer<CThing> >::size (inlined in the release build).
  - No PDB names a second instantiation for this address.

So one name, the current one. FOLD_LIST_ADDS.tsv (root) has no line. The "ICF-folded" premise goes to RULINGS_NEEDED.tsv as a note for B.

## Gates (evidence/)
- GRADE_head/new ns/st: MATCH in all four. The STANDIN_LEAF warning is the old catalog label; relabel.tsv fixes it.
- GRADE_after: as new. The after sandbox grades against the payload's catalog, so the warning remains there too.
- pk: 3 EQ, 6 NOADDR, both HEAD and new; no NEQ.
- RELSYM: 0 problems. PPCHECK: same. PURITY: genuine / genuine. VTGATE2 / vtmi: OK.
- Tracker: no move (TRACKER_moves.txt is empty). Witness: 0 table lines.
- land_check pre: stops only at the claim. lcrest: PASS. No T3 line, so there is no T3_PULL.
