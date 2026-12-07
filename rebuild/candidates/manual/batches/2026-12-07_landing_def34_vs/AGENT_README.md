# runs/vs (DEF34 scope 2): the vector<NUISystem::CComponent*> copy constructor 0x005D85DE and its _Vector_base 0x005D82F3, ported onto stlport/fable_containers.h

| row | old self | new self | grade |
|---|---|---|---|
| 0x005D82F3 (52 B, /Os, `ret 8`) | _Vector_base<NUISystem::CComponent*>(n, a) (row-local std model) | same symbol, shared header | strict RELOCATION_MATCH PASS |
| 0x005D85DE (52 B, /Os + frame, `ret 4`) | ??0?$vector@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z (row-local, also 0x00514160's self) | ??0?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@ABV01@@Z | strict RELOCATION_MATCH PASS |

- Identity (DEF33 NAME_FIXES, two sources): 0x005D85DE's only caller 0x005CE0C1 (in CTCInventoryStats::CreateExperienceSliders 0x005CDD86)
  copies the vector<NUISystem::CComponent*> that Ego_r.pdb + FableWin.pdb ?CreateExperienceSliders@CTCInventoryStats@@QAE?AV?$vector@PAVCComponent...
  returns; the landed 0x005CDD86 object already references this exact copy-constructor spelling (llvm-nm, bound at 0x005D85DE); 0x005D82F3's
  only caller is 0x005D85DE. The 4-byte element body cannot tell long from a pointer; the typed caller does.
- Sources: stlport/fable_containers.h (0x005D85DE with the existing FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE: STLport __copy_trivial
  0x00405BA0 out of line, `__fastcall`, PDB spelling) + engine/NUISystem_CComponent.h for the element; explicit instantiation of the one
  member (precedent 0x007ACEA0). No header change. 0x005D85DE's test: comment line only (element named).
- TABLE_CHANGES: delete the mis-bound `_Vector_base<long>(n,a)` -> 0x005D82F3 line (witness 0x005D85DE): R33-3's wrong-binder NEQ goes
  with it. No add: the new object calls 0x005D82F3's own self. T3_PULL nf345 (0x005D85DE / 0x00514160 defined one symbol): resolved by the
  respell (0x00514160 keeps the vector<long> copy constructor).
- Gates (evidence/): no warnings; relsym 0; ppcheck same x3; no ??_7. pk_all: 0x005D82F3 new 5 NOADDR, 0 NEQ. 0x005D85DE new 11 NOADDR +
  1 NEQ: the gained, leaf-referenced _Vector_base<CComponent*>(n,a) copy (51 v 52 at 0x005D82F3; this frame-pointer TU calls allocate out
  of line). DEBT.tsv: R-LINKORDER-1 like DEF33's he lines: owner 0x005D82F3 (landed; same hand-back) carries the EQ /Os copy; census of 804
  landed rows: it is the only carrier (SYMEQ_CENSUS.txt); a real VC7.1 3077 link in retail order keeps the owner's 52-byte copy, the
  reversed order keeps ours (LINK.txt). Retail's own TU had the same inline body (the header's).
- EXPECTED_MOVES (alone): 0x005D82F3 split_unknown -> agree_std, 0x005D85DE split_fixable -> agree_std. Land BEFORE runs/vl.
- RESULTS: 0x005D82F3 old == new (the self does not change; only the source moves onto the shared header). Comment-only edit to
  0x005D85DE after grading (the call-site sentence); preprocessed code unchanged. Catalog label of 0x005D85DE ("std::vector<long>::vector")
  is left to a coordinator relabel (NOTES).
