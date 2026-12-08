# Run mapdesc (agent NFB14): the vector<CMapDesc> / set<long> family

**Serves:** account B's queue line acctB_b12a17 (0x0051AC70; it also clears B's RELOC_CONFLICT on row 0x00AE2E20).
It also serves coordinator ruling **R-NFB13-3**: 0x00512CE0 is `std::_Rb_tree<long,...>::operator=`, and its K binding is respelt to J.

**Rows (15):** 0051ac70 0051c470 0051c920 0051d030 0051d240 00517060 005171b0 00517430 00518f60 00518f30 00518f80 00514210 00512ce0 00517850 00ae76e0.

All 15 grade **RELOCATION_MATCH** in both modes (non-strict, and strict with LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1).
HEAD strict had LEAF_MISMATCH on six of them: 0051ac70, 00518f30, 00518f80, 00512ce0, 00517850, 00ae76e0.
0x00513700 is not in the run. Its source is unchanged, its self stays `??0?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@ABV01@@Z`, and strict stays LEAF_MISMATCH as at HEAD. See FLAGS.tsv: it is probably the `_Rb_tree<long>` copy ctor.

## Identity (evidence)
The element is `CStaticMapGenerationVisibiilityInfo::CMapDesc { std::set<long> VisibleMaps; }`, 12 bytes.
- Ego_r.pdb and FableWin.pdb both carry it, with retail's spelling `Visibiility`.
- Both PDB sets instantiate `vector<CMapDesc>`. No PDB set has a vector of `set<long>` or `set<unsigned long>`.
- The callers chain to 0x00507070, whose `Maps` is `CArray<CMapDesc>` (B models that class locally in its 0x00507070 draft).
- The trees call the long-keyed helpers: `_M_erase` 0x004A9CB0, `_M_copy` 0x005114F0 and `operator=` 0x00512CE0.
- The `set<unsigned long>` particle family (0x00AE76E0 / 0x00AE7880) calls the unsigned-long `_M_erase` 0x004CF810 instead.

So the HEAD `set<unsigned long>` spellings named the wrong instantiation.

Per-row identities:
- **0x00512CE0:** the J `_Rb_tree::operator=`. Its retail bytes are identical to the K one at 0x00AD3720, with relocations masked; the callees differ.
- **0x00514210:** `set<long>::operator=`. 0x00515660 is the byte-identical wrapper assigned to `CMapDesc::operator=`; the assignment rests on COMDAT adjacency (see FLAGS.tsv).
- **0x00517850:** `~CMapDesc`. This identity is inferred:
  - its only caller is 0x0051C920;
  - `??1CMapDesc` is out of line in both PDBs;
  - the J tree destructor is 0x004AC140.
- **0x00AE76E0:** the `set<unsigned long>*` `__destroy_aux` (B's row 0x00AE2E20 references it).

## Sources
- No header changes and no HEADERS/ overlay. No `CStaticMapGenerationVisibiilityInfo` shared header exists, so the rows model CMapDesc locally inside their existing local STLport models, as B's 0x00507070 draft does. A shared header is listed in DEBT.tsv.
- 0x005171B0 and 0x00517430 use the shared stlport/fable_containers.h and fable_map.h.
- 0x00518F30 and 0x00518F80 are rewritten as the STLport `__uninitialized_copy` / `uninitialized_fill_n` with a minimal local `set<long>`.
- 0x0051D240: the local `less` is a struct, not a class (STLport `U?$less`).
- No `// Flags:` line changed. The tests are self-contained and unchanged, so the run has no tests/ directory.

## reloc_bindings (TABLE_CHANGES.tsv: 15 deletes, 13 adds; witnesses all in the run)
Deleted:
- `?Copy@CRetailTree_005114f0@@...` 005114f0 (witness 00512ce0)
- `?Erase@CRetailTree_005114f0@@...` 004a9cb0 (witness 00512ce0)
- `??4?$_Rb_tree@KKU?$_Identity@K@...` 00512ce0 (witness 00517060): **the R-NFB13-3 line**
- K `__destroy_aux<set<unsigned long>*>` 0051ac70 (witness 0051c470)
- K `__uninitialized_copy` 00518f30 (witness 0051c470)
- `??0?$set@K...@ABV01@@Z` 00513700 (witness 0051c470)
- `??0CElement12_00513700@@QAE@ABU0@@Z` 00513700 (witness 00518f30)
- K `__copy` 005171b0 (witness 0051d030)
- K `_M_fill_insert` 0051c920 (witness 0051d030)
- K `__copy_backward` 00517430 (witness 00518f60)
- K `fill` 00517060 (witness 0051c920)
- K `uninitialized_fill_n` 00518f80 (witness 0051c920)
- `??1?$_Rb_tree@KK...` 00517850 (witness 0051c920)
- K `_M_insert_overflow` 0051c470 (witness 0051c920)
- V-less `resize(n, x)` 0051d030 (witness 0051d240)

Added (the CMapDesc / J spellings):
- `__destroy_aux` 0051ac70 (witness 0051c470)
- `__uninitialized_copy` 00518f30 (witness 0051c470)
- `??0?$set@J` copy 00513700 (witness 0051c470)
- `__copy_backward` 00517430 (witness 0051c920)
- `fill` 00517060 (witness 0051c920)
- `uninitialized_fill_n` 00518f80 (witness 0051c920)
- `??1CMapDesc` 00517850 (witness 0051c920)
- `_M_insert_overflow` 0051c470 (witness 0051c920)
- `__copy` 005171b0 (witness 0051d030)
- `_M_fill_insert` 0051c920 (witness 0051d030)
- `resize(n, x)` 0051d030 (witness 0051d240)
- `??4?$_Rb_tree@JJ` 00512ce0 (witness 00517060)
- `?_M_copy@?$_Rb_tree@JJ` 005114f0 (witness 00512ce0)

HAND_TABLE_CHANGES.tsv adds one line, `??$__destroy_aux@PAV?$set@KU?$less@K@...` → 00ae76e0, witnessed by B's landed row 0x00AE2E20, which is not in the run.
- At HEAD that symbol was bound to 0x0051AC70, which was B's RELOC_CONFLICT. After this run it is bound to 0x00AE76E0, whose self now carries this spelling.

## R-NFB13-3: lines naming the K `??4?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAEAAV01@ABV01@@Z` at 0x00512CE0
- HEAD (and main): one line, reloc_bindings.tsv line 15413, `<K> 00512ce0 00517060`. This run deletes it.
- After this run: **none**. That covers the after-table (x/trk_mapdesc after sandbox), the selves, and the 15 run objects; no run object emits the K spelling.
- The only binding of 0x00512CE0 left is `??4?$_Rb_tree@JJ...` 00512ce0 00517060, and the self is the same J spelling (both PDB sets: the J and K instantiations both exist as STLport templates; the PDBs carry vector<CMapDesc> -> set<long>).
- NFB13's run rbt (K → 0x00AD3720) can land after this one.

## Gates (evidence/)
- GRADE_head_ns/st and GRADE_new_ns/st: all new grades are RELOCATION_MATCH.
- GRADE_after_ns/st: the after-land recheck. STANDIN_LEAF warnings name the catalog's old labels; relabel.tsv fixes them.
- pk_new_*.tsv: no new NEQ.
- SYMEQ.txt:
  - The gained `??_G?$set@K` in the 0x00AE76E0 object is identical to its landed owner 0x00AE67D0.
  - `??_GCMapDesc` is NOADDR: no owner, and it is not referenced by a leaf.
- RELSYM.txt: one problem, the J `_M_copy` UNDEF; the add line above resolves it.
- PPCHECK: 15 same. VTGATE2: all OK. PURITY: genuine x15.
- TRACKER_moves.txt: the 9 moves in EXPECTED_MOVES.tsv.
- WITNESS_summary.txt / WITNESS_PAIRS.tsv: 13 table lines, all reproduced at the leaf.
  - Four other_spelling pairs name the J `_M_erase` → 0x004A9CB0, whose self is still the made-up `?FreeTree_CTreeOwner_004a9cb0@...` (split_unknown).
  - That respelling is out of scope and is listed in FLAGS.tsv.
- land_check_pre.txt: it stops at the claim (the coordinator sets claim NFB14 to done).
- land_check_rest.txt: PASS after the claim check, and no T3 line names any row, so there is no T3_PULL.

## Catalog
relabel.tsv has 15 labels. There are no CATALOG_CHANGES beyond relabel, and no DESCRIPTIVE_NAMES: every new self is an STLport or PDB spelling.
