# runs/tb (DEF56): the binder 0x00589C55 (CTCInventory::~CTCInventory) onto the shared std::map; HELD by T3 nf334 (ruling Q56-1)

| row | self | change |
|---|---|---|
| 0x00589C55 | `??1CTCInventory@@UAE@XZ` (unchanged) | ItemsMenuEntries (+0x1FC) / AssignedIcons (+0x208) become stlport/fable_map.h `std::map<long, NUISystem::CComponent*>` (Ego_r.pdb member types; engine/CTCInventory.h spells them the same), replacing the row-local `CComponentByLongMap` with the made-up `??1CComponentByLongMap@@QAE@XZ`. Nothing else in the row changes. Test reworked: `FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY` in the test only, with a logging `~_Rb_tree` specialisation (order M8, M7 as HEAD); the row does not take that opt-in |

**Lands after ta** (the add line's target spelling is ta's self). **Held:** land_check holds(rows) `00589c55 T3 nf334` (the line below).
This run does not answer it (the class port onto engine/CTCInventory.h and the binders' `??_G` stand-ins), so it is not a T3_PULL: see
RULINGS_NEEDED Q56-1. The exact queue line:
`nf334	0x00589C55	port	00589c55 destructor family: binders call X_Destruct / ??_G row-stub stand-ins for the PDB destructor; flat shared header (vm=0); class port (NF334 D1)`

- VC7.1 on the shared header: the implicit `~map` expands and the TU calls `~_Rb_tree` out of line at the two retail call sites
  (0x00589C7C AssignedIcons, 0x00589C87 ItemsMenuEntries); the leaf bytes are unchanged (RELOCATION_MATCH PASS non-strict, as HEAD).
- TABLE_CHANGES: delete `??1CComponentByLongMap@@QAE@XZ 00593ac7 00589c55`; add the STLport `~_Rb_tree` line at 00593ac7, witness 00589c55.
  The add is the leaf relocation; the witness stage reproduces it (rows with a missing pair: 0 of 2, add lines derived: 0).
- No header change. No `// Flags:` change (catalog CompilerFlags unchanged).

## Gates (evidence/)
- Grades: non-strict RELOCATION_MATCH PASS HEAD and new. Strict HEADER_POLICY HEAD and new, with the same 3 SHARED_HEADER_AVAILABLE classes
  (CFadeInFadeOutBase, CRightHandedSet, CTCInventory): Q52-1 / Q55-1 parity.
- relsym: 1 problem, the same at HEAD (`??_GCBase@NHeroInformationScreens@@UAEPAXI@Z` undefined: the inline CBase vftable). ppcheck 2 same.
  vtgate2 / vtmi GATE2 BAD HEAD and new, output identical (CBase `??_E` slot and the two MI vftables: pre-existing).
- pk_all v HEAD: 6 NOADDR -> 3 EQ / 12 NOADDR. EQ: `_M_erase` at 0x00592BCE, `clear` at 0x00593235, `~_Rb_tree` at 0x00593AC7 (leaf relocation).
  Gained NOADDR: `_Destroy`, `~_Rb_tree_base`, `~_STLP_alloc_proxy`, `~allocator`, `~map` (the 0x00593EE9 stub shape, unlanded), `deallocate`.
  No NEQ. Symeq (SYMEQ_ta_tb.txt): every COMDAT tb shares with ta is identical, relocations included; clear's hash 826bb8037d18 is the one DEF55
  recorded for 0x005F519F's EQ copy. PK_MAIN.txt: identical against the main repo's bindings (main-repo pk sees `~_Rb_tree` through the
  leaf relocation, so it is EQ there too).
- Object-level gate (CENSUS_tb*.txt, 126 sources, 0 CLFAIL): no landed object defines `~_Rb_tree` / `~map` of this map; with ta and tb the
  definers are those two objects, both EQ at 0x00593AC7. No RETAIL_DISCARDED.
- Link: the ta and tb objects together, and HEAD's pair: 0 LNK2005 (LINK_*.txt).
- Tracker (TRACKER_trkrun_ta_tb.txt, ta + tb stacked): 0x00593235 split_unknown -> agree_descriptive (ta), 0x00593AC7 split_unknown ->
  agree_descriptive (tb). 0x00589C55 does not move.
- Witness (ta + tb): reproduced 7 / 7 table lines; no missing pair; no derived add line. Three HP26 slot lines derived, all `??_E` of
  CTCInventory / CBase vftables the object emits as at HEAD (WITNESS_SLOT_TABLE_CHANGES_derived_not_applied.tsv); not applied, as landing practice.
- Open in the row, not this run's: the made-up binders `??1CEditBoxList@@QAE@XZ` (0x005931F5), `??1CRetailHandleVector@@QAE@XZ` (0x00440C40)
  and `?ClearCachedDefs_005d9320@CTCInventory@@QAEXXZ` (0x005D9320): the witness stage's other-spelling pairs (NAME_FIXES).
- land_check pre: screen OK, stops at the claim line; lcrest: holds(rows) T3 nf334 (above).
