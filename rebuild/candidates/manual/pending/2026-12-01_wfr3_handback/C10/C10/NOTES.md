# C10 (wfr3 closure pool, porter W3C10): notes

## Result
- 15 units probed: **2 ported** (u13, u14), 4 header_lane (u2, u3, u8, u15), 9 held (u1, u4, u5, u6, u7, u9, u10, u11, u12),
  0 not_naming (VERDICTS.tsv, one reason each).
- One land_scripted run dir, `batches/C10/`, 4 rows: 00ad75d0 (u14); 00a85360 + 00a85e40 (u13 binders) + 00a85010 (u13's owner, see
  below), all three with unit value 00a85360 in UNITS.tsv.
- FINAL tracker dry run (run 2, 4 rows; spec with the batch's own TABLE / HAND files via apply_tables and the relabel line; base then new
  in one session, both REPO_STABLE with the same stamp; `evidence/trkdiff_C10.txt`): 7 records move, exactly EXPECTED_MOVES.tsv (written
  before each run, `evidence/expected_written_before_run.txt`). Run 1 (3 rows, no relabel / apply_tables) gave the same 7 and is superseded.
  - 5 split_fixable -> agree_pdb: 0x00AD26D0, 0x00AD2730 (u14), 0x00A80B80, 0x00A83170 (u13 targets) and 0x00A83A30 (the third
    CNavigationLayer member copy, closed by the same rows).
  - 0x00AD75D0 agree_unverified -> agree_std, 0x00A85360 standin -> agree_std (the made-up / bare stand-in selves become the landed
    STLport `_Construct<T, T>` form). 0x00A85010 does not move (agree_pdb, self and table lines unchanged).
  - 0 new splits. At the final base: agree_pdb 32,920 -> 32,925; agree_std 5,359 -> 5,361; split_fixable 3,609 -> 3,604;
    standin 8,377 -> 8,376; agree_unverified 3,600 -> 3,599.
- **If 0x00A85010 is not accepted (RULINGS_NEEDED C10-R1)**, drop it from rows.txt / RESULTS / UNITS / SELF_SYMBOLS: it moves no record
  and witnesses no changed table line, so the other three rows and the 7 moves stand; 0x00A85360's pick-any copy of
  ??0CNavigationLayer@CNavQuadTree@@QAE@ABV01@@Z beside the NoDuplicates owner is then R-WFM2-DUP debt (HEAD 0x00A85E40 already carries
  that pair: run1 link_C10def HEAD 1 / new 1, the same symbol; evidence/run1/).

## Route (the landed 0x00ADC310 / 0x007AE0C0 recipe)
- 0x00AD75D0: the row-local First / Second char*-offset models -> `template void __fastcall std::_Construct<COptimisedSubMesh, COptimisedSubMesh>`
  on engine/COptimisedSubMesh.h (FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22) + engine/CArray.h + fable_containers.h
  (FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL, FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY). Identity: the two member copies it calls are the PDB-named
  vector copy constructors of COptimisedSubMesh's two arrays (+0 / +0xC, sizeof 0x18); FableWin.pdb holds the construct helper for this
  element (Dinkumware <T, const T&> arguments, so the STLport spelling is the landed <T, T> form, agree_std). TU-mate 0x00AD83D0.
  relabel.tsv `00ad75d0 std _Construct` (0x00A85360's label form; a `QuadricOptimiserInternals::` template argument in the name would break
  recheck.py's last-`::` split). Tested: applied to the sandbox catalog copies (ps1 Module + auto-re-candidates name only), strict
  new reads 4 / 4 PASS with no warning; without it 00ad75d0 warned STANDIN_LEAF (run1).
- 0x00A85360: the row-local N00a85360 vector / map / CNavigationLayer models -> `std::_Construct<CNavQuadTree::CNavigationLayer>` on
  engine/CNavQuadTree.h (FABLE_RETAIL_CNAVQUADTREE) + CArray.h + CVectorMap.h + fable_containers.h (same two opt-ins).
- 0x00A85E40: the row-local one-parameter std::list / vector / CArray / CVectorMap / CNavQuadTree models -> the header push_back, explicit
  instantiation, VECTOR_COPY_DECL_ONLY + VECTOR_OVERFLOW_DECL_ONLY (self unchanged).
- 0x00A85010 (owner, R-WFM2-DUP): its HEAD row is a row-local CNavQuadTree with an out-of-line (NoDuplicates) user copy ctor, while every
  user TU (HEAD 0x00A85E40 already, new 0x00A85360 too) emits the implicit copy ctor as a pick-any copy; retail's 0x00A85010 is that
  pick-any COMDAT. Ported onto engine/CNavQuadTree.h: the implicit copy ctor emitted (selection Any) through an anonymous-namespace
  placement-copy harness, the RN-WN3A-3 form (RULINGS_NEEDED C10-R1, DEBT C10-D2). An out-of-line header declaration cannot serve: retail
  expands this copy inside 0x00A85360 / 0x00A85E40. Leaf RAW_EQUAL 55/55; it also drops HEAD's two leaf-referenced NEQ vector-copy bodies.
- No header edit, no overlay, no test edit: the lander's pre stage grades HEAD as is.

## Gates (batches/C10/evidence; the final chain ran on a REBUILT sandbox after an unrelated landing moved the catalog / oracles)
- vland --recheck-landed HEAD and new: 4/4 RELOCATION_MATCH / PASS (vland/).
- Strict r449d: HEAD 00ad75d0 / 00a85360 warnings (RELOC_NAME, STANDIN_LEAF), 00a85e40 / 00a85010 HEADER_POLICY -> new 4 PASS, no warning.
- objcmp: every leaf RAW_EQUAL (31/31, 51/51, 105/105, 55/55) with relocation offsets equal; `.drectve` equal on all 4 (SUMMARY.txt).
  Every Leaf is a symbol its new object defines.
- name_gate: HEAD FAIL (7 / 13 / 14 / 3) -> new PASS on all 4 (name_gate/SUMMARY.txt).
- purity: genuine on both sides; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf on each new object: neq 0 (HEAD: 0, 0, 0, and 2 leaf-referenced NEQ in 00a85010's HEAD object, now gone). Every copy
  leafref n / reach n. All 79 defined names looked up in reloc_bindings / self_symbols / the tracker (HEAD after.json and the final dry
  run): 5 have an address; pk with `--addrs` (pk/addrs_all.tsv, pk/pk_n_*_addrs.txt) reads every one EQ (??2 0x00405C10,
  ~_List_base<C2DLineF> 0x005127A0, ??_G pair 0x00A81D60, ??0CNavigationLayer 0x00A85010; the 5th is 0x00A85E40's own self). DEBT C10-D3.
- Definer link (expected counts written first, link_C10_expected.txt; COMDAT selections read with tools/comdatsel.py):
  C10 HEAD 1 (the pre-existing ??0CNavigationLayer Any-v-NoDuplicates pair) -> new 0; C10plant HEAD 2 / new 1 (the planted HEAD owner);
  C10def (+ the HEAD objects of 0x00A81D60 / 0x005127A0) HEAD 1 -> new 0. All as stated.
- Callee pairs: differential (callee/*_diff.txt) and absolute against the FINAL dry-run records (callee_abs.txt: 12 SELF, 0 NOT_BOUND).
- Layout (laymove r3, layout/): 18 lines, all numeric, all SAME_OFFSET (Nodes, LineLists, SwitchableLineLists, its Compare / Dirty,
  sizeof 40; HEAD local v header class, the three CNavigationLayer rows). 0x00AD75D0's HEAD models no record (char* +0 / +0xC): the
  header record's Primitives +0 / Bones +0xC / sizeof 0x18 (its static assert) and the RAW_EQUAL leaf stand for it.
- Old-spelling census (oldspelling_census.tsv): every dropped token checked over all landed sources; every other source that can spell
  the abbreviated list token (00a85930, 0051bba0, 00517480, 0051bcd0) and the CNavigationLayer TU-mates compiled at HEAD
  (vland_census_head*.log, all RELOCATION_MATCH): no other emitter. Hence 7 deletes, no rewitness.
- Table: TABLE_CHANGES 7 delete (each new pair is already tabled under 0x00AD83D0 / 0x00A85010 / 0x00A85E40, NF517: no add); 0x00A85010's
  lines all reproduce. apply_table --dry on the rebuilt sandbox: misses 0; multi-target 21 -> 21. HAND_TABLE_CHANGES header only.
- T3 (T3_SCAN_full.txt, every column, with and without 0x, rows and relocation targets): 5 lines (917, 920, 1202, 1278, 1279), all
  close (T3_PULL.tsv); none names a batch row in column 2 / 3.
- land_check by import (land_check_shape.txt): screen OK, results OK (4), holds stops only on the open wfr3 claim (as C08).
- Hash-keyed lists: no HEAD sha1 hit (hash_lists.txt); no landed row includes a batch source. orig/ equals the repo for all 4 rows and
  the rebuilt sandbox copies equal the repo apart from the relabel line for 00ad75d0 (orig_cmp.txt, final run; sandbox since removed).
  HEAD descriptive_names.tsv lists none of the rows or targets, so DESCRIPTIVE.tsv is header only.
- Tests: none edited; the HEAD tests are self-contained mocks (DEBT C10-D1, R-WFB1-TEST).
- Superseded evidence: evidence/run1/ (3 rows, first sandbox), evidence/run2_stale_sandbox/ (4 rows on the pre-landing sandbox copies).

## Not ported (VERDICTS.tsv has one reason each)
- header_lane (4): u2 (CFireHeartPatternDef.h's out-of-line operator=), u3 (CHeroLogBook.h has no CQuestDesc body), u8
  (CKeyRedefiner.h has no Initialise), u15 (CEngineInternalPrimitiveGroup.h has no Update). FOLLOWUPS gives each declaration.
- held (9): HOLDS.tsv (u5: 0x0082A460 NF522), made-up / stand-in binder selves whose element identity is still open (u1's 0x00ADC120,
  u4's 0x00619950, u7, u12), research-sized whole-row STLport or escape-stand-in migrations (u6's 0x006DCA50, u9, u10, u11).
  Identity leads for the next round: C10-F4 (0x0047C250 = _Construct<CQuestDesc>), C10-F5 (0x006DBA30 = _Construct<CAttackHistoryCombo>),
  C10-F9 (0x0051BB80 / 0x0051D400 = the CNavigationLayerUpdate element).

## Process notes
- Every sandbox build, lock, orig/ copy, probe, census and the vland / strict / name_gate / tracker chains checked
  LANDING_IN_PROGRESS first (the scripts refuse on it); it was absent at every such check. An unrelated landing (CCodaEAX rows)
  landed between my two tracker runs: the sandbox copies were rebuilt and every compile gate re-run on them. The flag appeared during the
  final cleanup (after every gate): the lock release waited until it cleared (LOCKS.txt). That landing (wfm4 navqt) landed
  0x00A76640 / 0x00A78E20 / 0x00A7A570 (other CNavQuadTree TUs, not these rows or targets); afterwards orig/ still equals the repo for
  all 4 rows and CNavQuadTree.h / CArray.h / CVectorMap.h / COptimisedSubMesh.h / fable_containers.h are unchanged since before the
  batch, so no gate was re-run; the tracker numbers above are at the pre-landing base and the lander's pre / tracker stages re-grade.
- At most two compile jobs at once. Full tracker dumps one at a time (trkrun compacts and cleans); the two compact extracts (base / new,
  13 MB each) coexisted until the final cleanup. Compile dirs, the rsroot / trk sandboxes and both compact extracts removed with clean.py
  at the end; the C10 folder holds no tracker dump, catalog / oracle copy or hex run (whole-folder scan, 1.7 MB).
- Tools are C08's, copied with the folder name changed (tools/), plus tools/comdatsel.py (COMDAT selection of a symbol's section);
  trkrun.sh's compact now keeps self_leaf.
- **Operations slip (once):** one pk command line ended with a stray `rm -f /dev/null`; the harness refused the whole command and
  nothing ran; it was re-sent without it. No other rm, no sleep / kill, no git, no writes outside this folder.
- Cross-pool overlap: pools/C*.tsv name none of the 4 rows or 6 targets outside C10 (0x00A85010 appears in C10's pool only as a witness).
