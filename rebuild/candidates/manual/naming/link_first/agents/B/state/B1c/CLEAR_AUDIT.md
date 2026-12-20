# Clear-pair audit under A's batch-3 ruling (1) (B1c, 2026-12-20, origin/FullDecomp 113115990b)

Ruling (1) (EXTRA_RULES "B batch 3 rulings (advisor)"): the positive-witness rule covers tree clear() pairs; an order taken from one bound
pair whose bodies sit in different units (R-B1-4's 0x009AACE0 / 0x009EF320) is not a witness; member-run-decided pairs land with the
neighbours in the basis, others hold.

Witness test (the same as the tree-dtor member-run rule, applied as written): the body named `_Rb_tree::clear` must have a DIRECTLY adjacent
retail neighbour that is a non-stand-in, non-descriptive, non-split_unknown name of the same _Rb_tree instantiation, and the PDB sets +
census + Ego_r layouts must show no other container over the same tree arguments. A container-member neighbour of the other body alone
("~map side decided") is not enough (A log 2657).

Method. Adjacency is RETAIL function order, not the census row list: function starts = every 16-aligned address preceded by an int3 pad byte
(from Fable.exe) united with every NAMES.tsv row address (nb2.py / starts.py in this folder). Many band functions have no row yet, so a row
listed "next" in self_symbols is often not the retail neighbour (e.g. 0x009EF2A0, 0x00A61250, 0x00A61440, 0x00A2E190 are real, unrowed
functions). Status = naming_status.py at 113115990b (ns/NAMES.tsv). Other-container check: grep -F of `?$map@ / ?$multimap@ / ?$set@ /
?$multiset@` + the tree's key/value mangling in egor_pdb_names, fablewin_pdb_names, egod_carved_names, egod_pdb_names, self_symbols.tsv,
reloc_bindings.tsv, plus Ego_r struct layouts (struct_layouts_egor.tsv) for members of that container type: every tree below is map-only.

| Kit | Lower / higher | Tree (callee) | Retail neighbours (status) | Verdict | Witness or reason |
|---|---|---|---|---|---|
| B_RTREECLEAR_3 | 0x009EEF90 / 0x009EF2E0 | map<char, CCharString> (0x009EECC0) | lower: 0x009EEF50 standin (unproven _Rb_tree ctor) / 0x009EEFD0 standin; higher: 0x009EF2A0 no row (a node-create body) / 0x009EF320 agree_descriptive clear of ANOTHER tree (map<CCharString,CCharString>) | HOLD, WITHDRAWN | no adjacent member of this tree on either side; the other tree's clear is parallel adjacency, and descriptive |
| B_RTREECLEAR_4 | 0x00AD22C0 / 0x00AD2E80 | map<unsigned long, float> (0x00AD14E0) | lower: 0x00AD22B0 no row / 0x00AD2300 no row; higher: 0x00AD2E60 no row / 0x00AD2EC0 no row | HOLD, WITHDRAWN | all four neighbours unrowed |
| B_RTREECLEAR_5 | 0x009EFA10 / 0x009EFDB0 | map<CCharString, CCountedPointer<CConsoleInputBase> > (0x009EF6E0) | lower: 0x009EF9F0 no row / 0x009EFA50 split_unknown vector _M_insert_overflow (other container); higher: 0x009EFD90 no row / 0x009EFDF0 agree_pdb vector<CGenericVar>::push_back (other container) | HOLD, WITHDRAWN | no member of this tree adjacent (insert_unique 0x009EFB80 is two away from the lower body, behind split_unknown 0x009EFA50) |
| B_RTREECLEAR_6 | 0x00B964C0 / 0x00B96A10 | map<EEngineRenderLayer, CEngineSceneRenderStats> (0x00B95EE0) | lower: 0x00B964B0 no row / 0x00B96500 no row; higher: 0x00B969D0 no row / 0x00B96A50 no row | HOLD, WITHDRAWN | all four neighbours unrowed |
| B_RTREECLEAR_7 | 0x00AD5E90 / 0x00AD6560 | map<unsigned long, QuadricOptimiserInternals::CContractionReference> (0x00AD5240) | lower: 0x00AD5E70 no row / 0x00AD5ED0 agree_pdb CCountedPointer<CVertexPairContraction>::DeleteData (other type); higher: 0x00AD64C0 agree_pdb map<unsigned long,CContractionReference>::operator[] (a CONTAINER member of this map) / 0x00AD65A0 standin | HOLD, WITHDRAWN | no tree-member neighbour; the only real neighbour hint is a container member next to the HIGHER body, which leans to higher = map::clear, the reverse of the kit's order. A container-side neighbour alone is not a witness (log 2657), so no reversed kit either |
| B_RTREECLEAR_8 (held) | 0x00A61210 / 0x00A61400 | map<CWideString, CChecksumCacheFile::CEntry> (0x00A60A00) | lower: 0x00A611D0 standin (unproven _Rb_tree ctor) / 0x00A61250 no row (lower_bound-style wrapper calling _M_lower_bound 0x00A609C0); higher: 0x00A61360 agree_std ?insert_unique@?$_Rb_tree<CWideString,pair<const CWideString,CEntry>,...> / 0x00A61440 no row (a second wrapper over 0x00A609C0) | WITNESSED: stays, re-gated as B_RTREECLEAR_8_2 | 0x00A61400 directly follows insert_unique 0x00A61360 (agree_std, same instantiation) -> _Rb_tree::clear; map only over this tree (egor 1 / fablewin 3 ?$map@, no multimap/set; Ego_r CChecksumCacheFile::Entries map); 0x00A61210 is then map::clear. Same order as the R-B1-4 guess, now on the member-run basis (see R-B1c-1: the container side has no witness of its own) |
| B_RTREECLEAR_9 (held) | 0x009AABE0 / 0x009AB640 | map<CCharString, CBankFileManager::CBankInfo> (0x009AA7C0) | lower: 0x009AABA0 standin / 0x009AAC20 standin (unproven _Rb_tree ctors); higher: 0x009AB5D0 agree_std _M_find of ANOTHER tree (map<CCharString,CCharString>) / 0x009AB680 no row | HOLD, WITHDRAWN | this tree's _M_find 0x009AB560 is two below the higher body, behind the other tree's _M_find: parallel adjacency, not a witness |

Totals: 7 pairs; 1 witnessed (CLEAR_8 -> B_RTREECLEAR_8_2), 6 held (3, 4, 5, 6, 7, 9 -> WITHDRAWN.md in withdrawn/<kit>/).
No mixed kits (each kit holds one pair). Kits 3-7 are committed but not landed (all four addresses still `standin` at 113115990b).
Single-clear rows (B_RTREECLEAR_2, the clears in RTREEDTOR_16 / _19) are not pairs and are outside ruling (1).

## Status (pause, 2026-12-20 ~22:50Z)
- Step A done. CLEAR_8 decided (witnessed) -> B_RTREECLEAR_8_2 gated and handed back as REVIEW (R-B1c-1 answered (a) provisionally by main;
  0x00A61210 = remaining slot, no witness of its own). Kits 3, 4, 5, 6, 7, 9 held: WITHDRAWN.md files in $S/p9_b1c/withdrawn/<kit>/ for main to copy.
- Correction (main asked to note it): B1b's WITNESS_17_18_20.md said 0x00A61460 directly follows 0x00A61400; in retail order the unrowed
  0x00A61440 sits between (RTREEDTOR_18 is withdrawn anyway). Same for 19: 0x00A2E190 sits between 0x00A2DEF0 and 0x00A2E1B0
  (B_RTREEDTOR_19 withdrawn: $FABLE_KITS_OUT/B_RTREEDTOR_19/WITHDRAWN.md). The clear 0x00A2DEB0 fails the witness test (neighbours 0x00A2DE90
  vector resize, 0x00A2DEF0 split_unknown).
