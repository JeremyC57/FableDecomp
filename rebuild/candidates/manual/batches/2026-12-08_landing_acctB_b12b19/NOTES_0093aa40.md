# 0x0093AA40 CAIStateGroup_BanditSitRoundCampfire::InitCreaturePosition -- MATCHED (b1208 run 19, 3 grades + 2 SRC_FAIL)
What made it match (symptom -> source form):
- Old local-model drafts (306v298): the copied list's sentinel re-read instead of kept in esi. The shared STLport list
  (FABLE_RETAIL_STLP_LIST, out-of-line clear) + the FableWin 0x02B7D360 statement form (nested ifs: IsRunnable, PeekTC, GetPVillage,
  copy of PeekVillageCampfires, size test, begin, n = GFRandom(size, GetPWorldSeed()), for loop ++it, IS_THING_ALIVE, return
  AutoPlaceNear((*it)->GetPos(), 6.0f)) gives retail's registers on the first compile.
- Defines / includes as the landed same-class GetPNearCampfire 0x0093AB70, minus the search-tool / action-point headers it does not
  use (a1 with them, a2 without, a3 also without their defines: all RELOCATION_MATCH; a3 kept).
Self-check: vt PASS; vland strict RELOCATION_MATCH PASS; 1 WARN RELOC_NAME, explained below.
- WARN RELOC_NAME ?size@?$list@V?$CIntelligentPointer@VCThing@@@@...@QBEIXZ -> 0x00615220 labelled CGuiControlTreePane::SortTreeRecursively:
  the label is wrong. 0x00615220 is a 24-byte STLport list::size (node-count loop); the row's emitted size copy is byte-identical to it
  (pk.py EQ, 24 bytes), and the nf391 hand-back (prior/2026-11-24_nf391_handback__NOTES.md) already lists 0x00615220 among the
  ICF-folded list::size bodies mislabelled SortTreeRecursively. No landed row binds 0x00615220; the coordinator decides the label (NAME_FIXES.tsv).
Pick-any: pass26 checker 12/12 bound copies EQ (new, LowerBound 0x004365B0, clear 0x004B8050, ~list 0x004B8940, _M_insert_dispatch
0x00618100, IS_THING_ALIVE 0x004CC340, HasTC 0x004118C0, bitset test 0x00410DE0, CIntelligentPointer copy ctor 0x004A9730, list
iterator base 0x0041C780 / 0x0041C7A0 / 0x0041C7C0). Leaf-referenced unbound copies checked by hand: list::size EQ 0x00615220, list copy
ctor EQ 0x00618DA0. No NEQ copy.
