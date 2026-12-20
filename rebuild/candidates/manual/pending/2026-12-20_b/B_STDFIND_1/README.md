# B_STDFIND_1: two STLport __find and two vector::_M_insert_overflow rows move onto the shared stlport headers with their callers' spellings, so each becomes the pick-any home of the copy its callers already emit

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_STDFIND_1.tsv`, `logs/edits.patch`). Built at c820c1a1f4. Gated at c1ff877167: `KIT_B_STDFIND_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Each row was a row-local model of an STLport template instance (a plain `Find_<addr>` function over `long*`, or a
vector over a `CUnprovenElement_<addr>*` placeholder), so it defined a stand-in spelling, while its callers spell the real STLport
instance and emit it as a pick-any COMDAT of their own: the callers resolved to their own copies (group 2 split_unknown,
W_nonrow_copy_pickany), and the row was dead.

**Rows (4).** All self respells onto shared headers; no row-local class model is left (forward declarations of the element class only).
Each row is an explicit instantiation of the header template, so its COMDAT is pick-any (selection 2) like the callers'; every pick-any
COMDAT the row emits that a caller also emits was checked comdat_cmp IDENTICAL (counts below; callers compiled at the tip with their
own // Flags). No home helper is needed. No compiler flag added (rows compile with the default flags, as at HEAD).
- 0x0091F680 `??$__find@PBQBVCThingObject@@PBV1@@std@@YIPBQBVCThingObject@@PBQBV1@0ABQBV1@ABUrandom_access_iterator_tag@0@@Z`,
  stlport/fable_algorithm.h (FABLE_RETAIL_STLP_FIND_NOINLINE_BODY + FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH, the caller's opt-ins). MATCH.
  1 shared COMDAT, IDENTICAL to caller CThingSearchTools::GetAllThingsInRoughArea<const CThingObject,...> 0x00920200's.
- 0x0091FFE0 `?_M_insert_overflow@?$vector@PBVCThingObject@@V?$allocator@PBVCThingObject@@@std@@@std@@IAEXPAPBVCThingObject@@ABQBV3@ABU__true_type@2@I_N@Z`,
  stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR + FABLE_RETAIL_STLP_VECTOR_INDEX_START, the callers' opt-ins). RELOCATION_MATCH.
  13 shared COMDATs, 13 IDENTICAL to 0x00920200's and 13 / 13 IDENTICAL to 0x00959380's.
- 0x00A7D0E0 `??$__find@PBQBVCANavQuadTreeNode@@PBV1@@std@@YIPBQBVCANavQuadTreeNode@@PBQBV1@0ABQBV1@ABUrandom_access_iterator_tag@0@@Z`,
  the same fable_algorithm.h opt-ins. MATCH. 1 shared COMDAT, IDENTICAL to CNavNavigableLeafNode::IsNeighbourOf 0x00A76C30's and
  CNavSwitchableLeafNode::IsNeighbourOf 0x00A76C70's (both /Gr; their own pre-existing local __find template is untouched).
- 0x00B389D0 `?_M_insert_overflow@?$vector@PAVCEngineScene@@V?$allocator@PAVCEngineScene@@@std@@@std@@IAEXPAPAVCEngineScene@@ABQAV3@ABU__true_type@2@I_N@Z`,
  the same fable_containers.h opt-ins. RELOCATION_MATCH. 13 shared COMDATs, 13 IDENTICAL to CEnginePrimitiveRenderer::CEnginePrimitiveRenderer 0x00B33B50's.

**Names.** None of the four spellings is in a PDB name set (egor / fablewin / egod_carved, grep -F on the full mangled name: 0 / 0 / 0
each). DESCRIPTIVE.tsv adds each with basis `one-source:caller-binding` (precedent 0x00593235, B_DEQUEAUX_2): the binders named above
bind the spelling (reloc_bindings) and STLport 4.6 (_algobase.c __find, _vector.h _M_insert_overflow) names the member.
ORACLE_EDITS.tsv: the two find rows' catalog names (`_global::Find_0091f680` / `_global::Find_00a7d0e0`, stand-in shaped) become the
std names, so the rows do not fall to catalog_standin.

**Old spellings (A rule 2657).** `?Find_0091f680@@YIPAJPAJ0ABJUCIteratorTag@@@Z` and the two `CUnprovenElement_<addr>` spellings have no
binder and no other definer. 0x00A7D0E0's old `??$__find@PAJJ@std@@YIPAJPAJ0ABJABUrandom_access_iterator_tag@0@@Z` binds to 0x0050E540
(its own self; binders 0x004FEDE0 ... 0x007FF190), not to 0x00A7D0E0, so no binder of 0x00A7D0E0's HEAD spelling exists; 0x0050E540 and
0x0040E170 keep defining it.

**Headers.** None changed.

**Link items cleared (4 addresses, group 2 wrong binding).** 0x0091F680, 0x0091FFE0, 0x00A7D0E0, 0x00B389D0.

**Home changes.** Each row becomes the pick-any home of its instance; the callers' copies stay (pick-any, comdat_cmp IDENTICAL). No copy
retired, no caller edited.

**Rows touched that are in band, not on B_LIST / out of band.** None (callers read, not edited).

**Moves.** EXPECTED_MOVES.tsv: the four selves split_unknown to agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: std::__find<const CThingObject* const*> / <const CANavQuadTreeNode* const*> and vector<const CThingObject*> / vector<CEngineScene*>::_M_insert_overflow move onto the shared stlport headers with their callers' spellings as pick-any homes, 4 rows, 4 tracker moves`
- Body: `Link-first group 2 (account B, B2): each row was a row-local stand-in model while its callers spelt the STLport instance and resolved to their own pick-any copies. The rows now explicitly instantiate the shared stlport/fable_algorithm.h / fable_containers.h templates (MATCH / RELOCATION_MATCH), comdat_cmp IDENTICAL to every caller copy; four descriptive one-source:caller-binding names (in no PDB set), two catalog names respelt. Built at c820c1a1f4.`
