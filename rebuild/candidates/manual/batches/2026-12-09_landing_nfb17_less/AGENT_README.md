# run less (agent NFB17, 2026-12-09): F-NFB16-3, 0x00AD9120 binder port onto stlport/fable_map.h (V?$less -> U?$less)

1 row, ACCEPT, binder-only (R-NFB11-3); the self is unchanged.

## What changed
0x00AD9120 (CVertexGroupBlockOptimiser::CountRemainingCurrentBlockSegments) had its own STLport model. That model declared `class less` and a
one-parameter iterator, so the row:
- called insert_unique as `?insert_unique@?$_Rb_tree@JJU?$_Identity@J@std@@V?$less@J@2@...V?$pair@U?$_Rb_tree_iterator@J@std@@_N@2@ABJ@Z`, bound by a
  one-off line (target 0x00512DA0, witness 0x00AD9120);
- referenced an unbound `?_M_erase@...V?$less...` (retail 0x004A9CB0).

The row now includes stlport/fable_map.h and defines FABLE_RETAIL_STLP_SET, an existing opt-in that provides set::size(). As a result:
- it calls the canonical `?insert_unique@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@std@@@std@@_N@2@ABJ@Z`
  (already bound at 0x00512DA0, witness 0x00514230);
- it emits the U?$less `_M_erase` pick-any, which is the self of 0x004A9CB0.

The 207-byte body is EQ against retail (4 relocs masked) before and after. No header changes; the test is unchanged.

## Census (evidence/CENSUS_vless.txt)
All 21 landed sources with a local `class less` were compiled (0 CLFAIL). The V?$less insert_unique spelling is referenced by 0x00AD9120 only.
No header models `class less` (CCodaEAX.h matches only in a comment).

## Tables
- TABLE_CHANGES:
  - delete the V?$less insert_unique line (00512da0, witness 00ad9120);
  - add the canonical U?$less spelling at 00512da0 with witness 00ad9120.
  - These are the only reloc_bindings lines touched.
- SELF_SYMBOLS / HAND_TABLE_CHANGES / relabel / T3_PULL / CATALOG_CHANGES: none.

## Grades and gates
- **Grades:**
  - HEAD, new and after tables: ns RELOCATION_MATCH PASS.
  - st: HEADER_POLICY at HEAD, new and after (engine/CVertexGroupBlockOptimiser.h is available and unused), so strict is unchanged.
- **relsym:**
  - HEAD has 1 problem: the unbound V?$less _M_erase.
  - new has 0.
- **pk:**
  - HEAD: 19 NOADDR.
  - new: 4 EQ and 23 NOADDR, no NEQ. The 4 EQ are set::insert 0x00514230, _M_erase 0x004A9CB0, ~_Rb_tree<long> 0x004AC140 and set<long>() 0x005157F0.
  - The gained NOADDR are the U?$less respellings of the same STLport members.
- **Other checks:**
  - witness: 0 rows missing a pair, 0 add lines.
  - ppcheck: same.
  - vtgate2: OK.
  - purity: genuine / genuine.
  - tracker: no move.
- **land_check:**
  - rest PASS; the row is named only by this agent's own claim.
  - POST_SIM: 0 holds.
