# wfm4 NAVQT gates (2026-12-02, porter WM4NAVQT; current HEAD = after the wfr3 C07 and C08 landings)

Scope: NEW 0x00A79B30 `CNavQuadTreeNode::Initialise` and one run dir `UNITS/NAVQT` with three landed co-rows, each its own unit:
0x00A7A570 (CNavQuadTreeNode ctor, binder, F-M2P2-1), 0x00A78E20 (CNavQuadTree::IsAreaClear, owner, R-WFM2-DUP) and 0x00A76640
(CNavQuadTreeNode::GoToHigherDetail, owner; added by this porter: the tracker showed NEW opens a split against its stand-in self).
Landing order: UNITS/NAVQT (land_all; HEADERS_NAVQT.diff first), then NEW (verify_and_land). Every NEW grade below was taken with
the unit's header overlay (`FABLE_HDR_OVERLAY=UNITS/NAVQT/HEADERS/rebuild/include`), and the name_gate / tracker runs used a sandbox
with the unit applied, so the NEW row's gates hold on top of the unit.

No landing marker during any counted grade. Two earlier runs that overlapped the wfr3 C07 / C08 markers (link v2, objeq) were thrown
away and re-taken (work/link/*_void_marker.txt, not counted). The final regrade (work/final.log, 02:47-02:48 UTC) is of the final
sources (hashes in work/final_hashes.txt); `find -newer` on rebuild/include, src, tests, oracles and build_candidates.ps1 shows only
the C07 / C08 rows (none of this unit's files or headers) changed since the predecessor's first grade.

| gate | NEW 0x00A79B30 | 0x00A7A570 | 0x00A78E20 | 0x00A76640 |
|---|---|---|---|---|
| vland non-strict | RELOCATION_MATCH PASS | HEAD RM PASS, new RM PASS | HEAD RM PASS, new RM PASS | HEAD RM PASS, new RM PASS |
| vland strict (HEADERS+LEAF+RELOCS) | RELOCATION_MATCH PASS | HEAD **HEADER_POLICY**, new RM PASS | HEAD RM PASS, new RM PASS | HEAD **HEADER_POLICY**, new RM PASS |
| test | PASS; mutation (`QuadTreeLevel < 5` -> `< 4` in the pasted body) FAIL | PASS (new test, 38 constructions); mutation header `BRNode(this)` FAIL | PASS (HEAD test, unchanged) | PASS (new test, 765 cases); mutation `<` -> `<=` FAIL |
| test pastes the row verbatim | yes (checked mechanically) | yes | (HEAD model test, F-NAVQT-4) | yes |
| leaf HEAD v new | - | raw bytes EQUAL 98 B; 1 relocation respelled (+88: Initialise U -> V); NoDuplicates -> Any | raw EQUAL 1042 B, relocations EQUAL; NoDuplicates -> Any | raw EQUAL 289 B, relocations EQUAL; NoDuplicates kept |
| `.drectve` | - | EQUAL | EQUAL | EQUAL |
| name_gate | PASS (2 DEBT: 0x0129DCAC, 0x013D2D2C) | HEAD FAIL (7) -> PASS | HEAD FAIL (1) -> FAIL (1), the same 0x00617370 line (D-NAVQT-1) | HEAD FAIL (8) -> PASS |
| purity (crawl/purity.py) | genuine (row, test) | genuine (row, test) | genuine | genuine (row, test); header genuine |
| pk_all `--leaf` | 18 EQ, 2 EQ_AMBIG (one `??_G` symbol, equal lengths), 69 NOADDR, 0 NEQ | 2 EQ, 2 EQ_AMBIG, 4 NOADDR, 0 NEQ (HEAD had 2 NEQ_AMBIG `??_GCANavQuadTreeNode`) | 15 EQ, 56 NOADDR, 0 NEQ | 2 EQ, 4 NOADDR, 0 NEQ |
| laymove r3 | - | 13 lines SAME_OFFSET | (no model change) | 16 lines SAME_OFFSET |

- `LEVEL_SIZE` appears in none of the NEW / unit objects (llvm-nm); `g_QuadTreeLevelSizes` is the one spelling (R-WFM4-3), and no
  object emits the old `U?$vector@_KU` spelling.
- pk: every leaf-referenced copy is EQ: `IsAreaClear` 1042 B at 0x00A78E20, `IsAreaBlockedByLines` 0x00A76F30, both
  `_M_insert_overflow` 0x00A81590 / 0x00617370, `??0CANavQuadTreeNode` 0x00A76370. The header ctor copy reads EQ at 0x00A7A570 with
  `--addrs` (NEW/evidence/pk_addrs.tsv). No NOADDR copy is leaf-referenced.
- The 0x00A76640 object's new NOADDR copies are `??0C2DVector@@QAE@MM@Z`, `??0C2DBoxF@@QAE@MMMM@Z` and `vector<C2DBoxF>::begin/end`
  (pick-any, n/n). Its HEAD object had the made-up `?Contains@C2DBoxF@@QBE_NMM@Z`; that symbol is gone.

## Definer link (evidence/link/EXPECT_v2.txt written first, v2.txt, v2p.txt)
- Owner census (definers.py on the four final objects): the same 17 landed definers as the predecessor's v0 / v1.
- set 0 = 16 HEAD owner objects + HEAD 0x00A78E20, 0x00A7A570, 0x00A76640. set 1 = the owners + the three unit objects + NEW.
- **added by set 1: 0.** Set 1 also drops HEAD's `_M_insert_overflow<list const*>` pair (0x00A81590 v HEAD 0x00A78E20's NoDuplicates copy).
- Planted control v2p (set 1 + HEAD 0x00A78E20.obj): added exactly 3, `IsAreaClear`, `_M_insert_overflow<unsigned __int64>` and
  `_M_insert_overflow<list const*>`. EXPECT_v2.txt first said 2; the correction (third symbol = the pair set 1 removed) was written
  before the counted re-run and is in the same file.
- The duplicates in set 1 are all Any-beside-NoDuplicates pairs HEAD already carries (D-NAVQT-4, D-NAVQT-5) plus `?MakeOne@@YAPAXXZ`
  (0x00A7D990 v 0x00A19C00, outside the unit, in every set).

## Header (HEADERS_NAVQT.diff: engine/CANavQuadTreeNode.h, +8 / -0)
- One nested opt-in `FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES` inside the PASS30 GetSize branch: `#ifdef` / comment /
  the g_QuadTreeLevelSizes body / `#else` / (the existing LEVEL_SIZE line) / `#endif` (RHP14-1 form, every includer proven equal).
  Users: NEW, 0x00A78E20, 0x00A76640 (and 0x00A7A570 does not need it). No HEAD row defines the macro.
- Includer closure (hclosure.py, conditions ignored): 78 rows. equiv_check HEAD v overlay: **0 / 78 differ**. Planted token (overlay +
  one typedef at file scope) flags 64 / 78 sources (15 tests); the other 14 never see the class body under their own opt-ins.
- Stratified objeq sample (VC7.1, HEAD headers v overlay, symcmp): 0x00A7AF60 LoadFromFile (LOADSLOTS, /Gr) 318 symbols RAW_EQUAL;
  0x0122AAD0 (the one PASS30 user) 6; 0x00A1C010 (GETSIZE_OUTOFLINE) 36; 0x00A76E00 12; 0x00A7B950 1. None gained or lost.
- No new header: RHP37-3 does not apply.

## Vftable slots (witness501s.obj_vftables, HEAD v new; resolved with rtti-vtables-full.tsv and the table's ??_7 lines)
- 0x00A7A570: HEAD emitted slot 0 of each table only (one-slot row-local models); the ported object emits the header's full
  ??_7CANavQuadTreeNode@@6B@ (23 slots) and ??_7CNavQuadTreeNode@@6B@ (23 slots). NEW emits the same two tables. 0x00A78E20 and
  0x00A76640 define no vftable. evidence/slots/slots_resolved.txt.
- Every ??_7CANavQuadTreeNode slot pair and slots 0-2, 4, 7-10 of ??_7CNavQuadTreeNode are already tabled (other witnesses: 0x00A76580,
  0x0122AAD0, 0x00A79930, 0x00418B7A; ??_E folded to ??_G).
- 15 slot pairs of ??_7CNavQuadTreeNode were untabled, all in PDB spellings:
  - 13 (slots 3, 5, 6, 11-19, 21) equal their target's landed self: HAND_TABLE_CHANGES.tsv adds (witness 0x00A7A570); tracker: no move.
  - slots 20 / 22 (AddToIndexTable -> 0x00A789F0, ConvertIndexesToPointers -> 0x00A77CA0): the owners' landed selves are row-local
    `map` stand-ins (rtti_conflict, 1 spelling). With the adds the tracker moves both to split_fixable (2 spellings)
    (evidence/slots/tracker_with_15_adds.diff), so they stay untabled: D-NAVQT-6, F-NAVQT-7. (R495-2 counts: 1 now, 2 if tabled.)
- verify_and_land records leaf relocations only (reloc_identity.record_bindings), so NEW's landing tables no slot pair.

## Other definers (text census, beyond self_symbols / Leaf lines)
- Out-of-line IsAreaClear / IsAreaBlockedByLines / GoToHigherDetail / Initialise / ~CANavQuadTreeNode: only 0x00A7A570, 0x00A76640,
  0x00A76F30, 0x00A78E20 (all in the link). `vector<unsigned __int64>::_M_insert_overflow`: 0x00617370 defines the stand-in
  `U?$allocator` spelling (llvm-nm), 0x006181A0 defines none; no clash with the V spelling.

## Table, census, tracker, T3
- Re-derive (evidence/xr/rederive.txt): 0x00A76640's line (g_QuadTreeLevelSizes) and 0x00A78E20's two lines reproduce; 0x00A7A570's
  `U` Initialise line is GONE and its `V` line is untabled -> TABLE_CHANGES: 1 delete + 1 add (witness 0x00A7A570). Hand lines: the 13
  slot adds above.
- `apply_table --dry` (after C08): TABLE_CHANGES `{'delete': 1, 'add': 1} misses 0`; HAND_TABLE_CHANGES `{'add': 13} misses 0`;
  multi-target 21 -> 21 for each.
- Old-spelling census (evidence/census_old_spelling.txt): only HEAD 0x00A7A570 can emit the `U?$vector@_KU` spelling (the one source
  with a row-local `struct vector` that names Initialise); the `C2DBoxFVector` stand-in self is untabled and only in 0x00A76640.
- Tracker at the current HEAD (base agree_pdb 32,920), catalog lines first, EXPECTED_MOVES written before the run:
  - Stage UNITS: exactly the 3 expected moves, 0x00A76640 agree_unverified -> agree_pdb, 0x00A79B30 agree_std -> agree_pdb (landed n),
    0x00A7A570 agree_std -> agree_pdb. agree_pdb 32,920 -> 32,923, agree_std 5,358 -> 5,356, agree_unverified 3,600 -> 3,599.
  - With the 13 slot hand lines as well: no further move (the tracker run with all 15 adds differs from stage NEW only at 0x00A789F0 /
    0x00A77CA0, the two lines left out).
  - Stage NEW on top: no status move; 0x00A79B30 landed n -> y. **0 new splits** (split_fixable 3,609 and split_unknown 6,158 at every
    stage). 0x0129DCAC stays agree_descriptive (1 spelling), 0x013D2D2C agree_unverified (1), 0x00617370 split_unknown (3), 0x0099A2F0
    split_fixable (3): unchanged.
  - An earlier run of the predecessor's design (without 0x00A76640) showed 0x00A76640 agree_unverified -> split_fixable (NEW's PDB call
    v the landed stand-in self): that is why 0x00A76640 is in the unit.
- T3 (re-grepped after C08, with the slot targets too): one line, nf285 line 21 (0x0099A2F0, a relocation target of 0x00A7A570): UNITS/NAVQT/T3_PULL.tsv. No line names a unit row, NEW
  or any other relocation target.
- No hash-keyed list or open claim names a unit address (COORDINATION_CLAIMS: the wfm2 lines are claimed / done). Locks on the three
  co-rows were held by WM4NAVQT while editing and are released (owner files read `released`).
- Nothing outside work/ holds an oracle, object, link output or file over 300 KB.
