# runs/ss (DEF29, BRIEF_DEF29 scope 2): NUISystem::CList::SaveState 0x0053852B port (1 row; land after su, rs)

| row | kind | self |
|---|---|---|
| 0x0053852B SaveState | port (row-local CComponent / CList / std::list / pair / allocator models + the made-up global `?g_ListRegistry@@3V?$list@..U?$allocator..@A` -> engine/NUISystem_CList.h, NUISystem_CListState.h, stlport/fable_containers.h) | ?SaveState@CList@NUISystem@@UAE?AUCListState@2@XZ (unchanged; Ego_r + FableWin) |

- Body: `CListState state; for (reverse_iterator it(GetPreviousSelected().end()); it != reverse_iterator(GetPreviousSelected().begin()); ++it)
  state.Structure.push_back(pair<long,long>(list->GetSelectedChild(), list->GetCurrentStateIndex())); return state;` (slots 142 / 86).
  Existing opt-ins only: FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT (GetPreviousSelected), FABLE_RETAIL_ICON_REVERSE_ITERATOR_PASS29 +
  FABLE_RETAIL_STLP_FIND_IF_INPUT (std::reverse_iterator and the list iterator's traits; the shared list has no rbegin / rend, so the
  reverse_iterator is built from end() / begin(): same object code). No header change. A forward loop with a copied iterator swaps esi / edi
  (three spellings, held/savestate/DIFF.txt); an added `optimize("y", off)` keeps the leaf but makes the pick-any insert 38 v 37.
- Grades: strict headers + leaf RELOCATION_MATCH PASS; warnings: 2 RELOC_NAME (the callee catalog stand-ins `List_Sentinel_Init` 0x0053C94A
  and `std::list<T_0053c965>::~list` 0x0053C965 v the STLport ??0 / ??1 _List_base spellings: NAME_FIXES). cmpfn 50 v 50 equal (one
  normalizer blank).
- pk_all v HEAD (evidence/PK.txt, SYMEQ.txt): 3 gained pick-any copies, none leaf-referenced: `_M_incr` (7 v 7) and `??9` (18 v 22) with the
  def27_lr / def28_cs waiver hashes fcaef948326e / 032155c953b9 (NF532-4), and **`?_M_decr@_List_iterator_base@std@@QAEXXZ` 8 v 8 NEQ
  (598abaa1849c: `mov eax,[eax+4]` where retail 0x0041C7B0 uses edx)**, for which no identical HEAD copy was found (4 candidate objects
  scanned): RULINGS_NEEDED R29-2. The insert copy is now EQ (the leaf-referenced one).
- TABLE_CHANGES: 5 deletes (HEAD's struct-allocator list<pair<long,long> > ctor / copy ctor / dtor / insert spellings and the made-up
  g_ListRegistry std form, all witnessed by 0x0053852B; census evidence/CENSUS.txt: no other landed source emits them) + 3 adds (insert
  0x0053CA7B, copy ctor 0x0053CB20, ~_List_base 0x0053C965; the _List_base ctor at 0x0053C94A is already bound). GPreviousSelected is bound.
- relsym 0 problems; no vftable. ppcheck same. EXPECTED_MOVES (after su + rs): 1 move. land_check pre PASS after the claim check.
- Catalog flags; no relabel; HEAD's test (PASS).
