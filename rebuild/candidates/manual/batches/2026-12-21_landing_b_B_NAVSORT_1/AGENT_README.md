# B_NAVSORT_1: the CVectorMap<unsigned __int64, bool / CANavQuadTreeNode*> sort chain (10 STLport helpers) moves onto the shared STLport header

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_NAVSORT_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ad98352e96. Gated at 4294e9d769: `KIT_B_NAVSORT_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** The two navigation CVectorMap sorts (pair<unsigned __int64, bool>: CNavSwitchableLeafNode's UniqueIDsOpen; pair<unsigned
__int64, CANavQuadTreeNode*>: CNavQuadTree's SwitchableNodes) call std::__introsort_loop 0x00A83AB0 / 0x00A83BC0, which bind (and emit
as pick-any COMDATs) the STLport helpers with `struct std::pair` (U) spellings. The helper rows were row-local models: __unguarded_partition
/ __partial_sort / __make_heap spelt pair as a class (V), __adjust_heap was a `FableHeap_<addr>::_Adjust_heap` stand-in calling a
`_Push_heap` stand-in, and __push_heap was a local `N<addr>` model. So the callers resolved to their own copies and the rows were dead
(split_unknown); the two __make_heap rows were agree_std only because the V-spelt __partial_sort rows bound them.

**Rows (10).** Each is one explicit instantiation of the shared stlport/fable_containers.h template (+ engine/CVectorMap.h for
CKeyPairCompareLess), with existing header opt-ins only; no row-local model is left. Every pick-any COMDAT a row emits that 0x00A83AB0 /
0x00A83BC0 (compiled at the tip with its // Flags: /Gr) also emits was checked comdat_cmp IDENTICAL.
- __unguarded_partition 0x00A7FBA0 (bool) / 0x00A7FCB0 (node*): FABLE_RETAIL_STLP_SORT_INTERNALS. MATCH. 3 / 3 shared IDENTICAL.
- __partial_sort 0x00A828C0 / 0x00A829E0: FABLE_RETAIL_STLP_PARTIAL_SORT_BODY + _INLINE_MAKE_HEAP + FABLE_RETAIL_STLP_HEAP. RELOCATION_MATCH.
  3 / 3 shared IDENTICAL. (Without _INLINE_MAKE_HEAP: DIFFER 156 v 160.)
- __make_heap 0x00A80000 / 0x00A80080: FABLE_RETAIL_STLP_HEAP + _MAKE_HEAP_BODY. RELOCATION_MATCH. 2 / 2 shared IDENTICAL. Carried
  because the kit respells their only binders (the __partial_sort rows): left alone they would turn split.
- __adjust_heap 0x00A7F0F0 / 0x00A7F1A0: FABLE_RETAIL_STLP_DECAL_HEAP under the rows' own `// Flags: /Gr` (unchanged). RELOCATION_MATCH.
  4 / 4 shared IDENTICAL (with the __push_heap copy).
- __push_heap 0x00A7D6F0 / 0x00A7D7A0 (in band, not on B_LIST, in no pause file): FABLE_RETAIL_STLP_DECAL_HEAP, `// Flags: /Gr`
  (unchanged). MATCH. 2 / 2 shared IDENTICAL. Carried because __adjust_heap now binds their STLport spelling.

**Proof.** leafeq for every row (LEAFEQ.tsv); HAND.tsv maps each callee relocation whose spelling changes (V -> U pair spelling, or
stand-in -> STLport) to its retail target: __make_heap 0x00A80000 / 0x00A80080, __adjust_heap 0x00A7F0F0 / 0x00A7F1A0, sort_heap
0x00A81D90 / 0x00A81E80, __push_heap 0x00A7D6F0 / 0x00A7D7A0. Only those relocations change; all other bytes equal.

**Names.** No new self spelling is in a PDB name set (egor / fablewin / egod_carved, grep -F on the full mangled name: 0 each).
DESCRIPTIVE.tsv adds all ten with basis `one-source:caller-binding` (STLport 4.6 _algo.c / _heap.c; caller named). Old self spellings:
every binder is a row of this kit (A rule 2657); the stand-in spellings have no other definer.

**Headers.** None changed. **Flags.** None changed (the __adjust_heap / __push_heap rows keep their HEAD /Gr).

**Link items cleared (group 2 wrong binding).** 0x00A7FBA0, 0x00A7FCB0, 0x00A828C0, 0x00A829E0, 0x00A7F0F0, 0x00A7F1A0 (on B_LIST), 0x00A7D6F0, 0x00A7D7A0 (in band, not on B_LIST), and 0x00A81D90 / 0x00A81E80 (sort_heap, split_fixable, not on B_LIST, NOT in B3a rem_fix; rows not edited: their only V-spelt binders were the __partial_sort rows).

**Home changes.** Each row becomes the pick-any home of its instance; the introsort callers' copies stay (IDENTICAL). No copy retired.

**Rows touched that are in band, not on B_LIST.** 0x00A80000, 0x00A80080 (agree_std, kept agreeing), 0x00A7D6F0, 0x00A7D7A0 (reasons
above). Not edited but moving: 0x00A81D90, 0x00A81E80 (sort_heap; see above). Out of band: none.

**Moves.** EXPECTED_MOVES.tsv: 12. Ten selves to agree_descriptive (eight from split_unknown; 0x00A80000 / 0x00A80080 from agree_std, now carrying their DESCRIPTIVE line); 0x00A81D90 / 0x00A81E80 split_fixable -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: the CVectorMap<unsigned __int64, bool / CANavQuadTreeNode*> sort chain (__unguarded_partition, __partial_sort, __make_heap, __adjust_heap, __push_heap, 10 rows) moves onto the shared STLport header with its introsort callers' spellings`
- Body: `Link-first group 2 (account B, B2): the ten helpers were row-local models (class-spelt pair, FableHeap stand-ins) while std::__introsort_loop 0x00A83AB0 / 0x00A83BC0 bind and emit the struct-pair STLport instances. Each row now explicitly instantiates the shared fable_containers.h template with existing opt-ins (MATCH / RELOCATION_MATCH, leafeq with HAND callee pairs), comdat_cmp IDENTICAL to the callers' copies; no header, no flag; ten descriptive one-source:caller-binding names. Built at ad98352e96.`
