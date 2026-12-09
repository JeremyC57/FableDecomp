# run hover6 (agent DEF66, 2026-12-09): the seven hover STL / helper rows 0x008EC1A0, 0x008EC070, 0x008EBA90, 0x008EBF30, 0x008EBF90, 0x008EBE90, 0x0073D630 onto engine/NCreatureMode_CModeHoverBase.h and the STLport headers (PRIORITY beh71 rest, D-DEF65-2)

HAND_TABLE_CHANGES is empty. No header change (HEADERS/ absent), no test change, no self respell, no table line. 7 rows, all ACCEPT. Independent of run stb7 and of every other run.

| row (self unchanged) | before | after |
|---|---|---|
| 0x008EC1A0 vector<CHoverState>::push_back | STLport instantiation over row-local CModeHoverBase / CRadialArea / CHoverState declarations | the same instantiation over the class header |
| 0x008EC070 vector<CHoverState>::_M_insert_overflow | row-local CCharString / CHoverState models and a whole row-local namespace std with same-TU __uninitialized_copy / __uninitialized_fill_n stand-ins | explicit instantiation of stlport/fable_containers.h's member (`FABLE_STLP_OUTOFLINE_UNINIT_COPY`, `FABLE_STLP_OUTOFLINE_UNINIT_FILL_N`) over the class header |
| 0x008EBA90 __uninitialized_copy<CHoverState*, CHoverState*> | row-local models and a row-local template | explicit instantiation of the header's `__fastcall` template (`FABLE_STLP_OUTOFLINE_UNINIT_COPY`) |
| 0x008EBF30 list<CCountedPointer<CHoverAnim>>::erase | row-local namespace std list | explicit instantiation (`FABLE_RETAIL_STLP_LIST`, `FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE`) |
| 0x008EBF90 list<CCountedPointer<CHoverAnim>>::push_back | row-local CCountedPointer and list models | explicit instantiation (`FABLE_RETAIL_STLP_LIST`), engine/CCountedPointer.h |
| 0x008EBE90 CCountedPointer<CHoverAnim>(T*) | shared CCountedPointer.h over a row-local forward declaration of the nested class | the same over the class header |
| 0x0073D630 ~CCountedPointer<CHoverAnim> | as above (`FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`) | the same over the class header |

All seven matched on the first compile. Each row keeps its header comment and gains one "Header port" line. The class-header preamble is hover4's
(FABLE_RETAIL_CCHARSTRING / CCLASS / BASE_OBJECT / CTCBASE / CTHING / CINTELLIGENTPOINTER / C3DVECTOR / CMODEBASE_VIRTUALS).

## Tables
- SELF_SYMBOLS: 2 lines, symbol unchanged, **leaf_given respelt to the full symbol** (RN65-1) for 0x008EC070 and 0x008EBA90: their `// Leaf:` lines were prefixes
  (`?_M_insert_overflow@?$vector@VCHoverState@CModeHoverBase@NCreatureMode@@`, `__uninitialized_copy`) and are now the full self symbols.
- 0x008EC1A0, 0x008EBF30, 0x008EBF90, 0x008EBE90, 0x0073D630 have no self_symbols line at HEAD (their `// Leaf:` lines are full symbols already); none added.
- TABLE_CHANGES / relabel / T3_PULL / CATALOG_CHANGES: none. No reloc_bindings line deleted or respelt.

## Gates (evidence/)
- Grades non-strict: HEAD, new, after tables: 7 RELOCATION_MATCH PASS. Strict: HEAD 4 PASS, 0x008EC070 / 0x008EBA90 LEAF_MISMATCH, 0x008EBF90 HEADER_POLICY ->
  new and after: 7 RELOCATION_MATCH PASS.
- relsym: 0 problems at HEAD, new and after.
- pk_all (worktree tables; main tables + run): no new NEQ. 0x008EC070 loses HEAD's NEQ (the same-TU stand-in) and its __uninitialized_copy / __uninitialized_fill_n
  copies are EQ at 0x008EBA90 / 0x008EBAE0; the gained STLport inline helpers are NOADDR. 0x008EBE90's `CCountedPointer<CHoverAnim>::DeleteData` copy is NEQ at
  0x008EBDD0 at HEAD and new alike (CHoverAnim is incomplete in that TU, at HEAD too; post sim: leafref, not a hold).
- Post simulation: 0 holds. ppcheck 7 same. purity genuine / genuine x7. passchk 0 bad. vtgate2 / vtmi OK x7.
- land_check pre: screen OK, stops at the claim check. lcrest PASS.
- Witness: control 4 / 4 reproduced, 0 rows with a missing pair, derive proposes 0 lines. Two same-witness other-spelling pairs, both at HEAD too, both the
  made-up selves of sister rows outside this run (root NAME_FIXES.tsv): 0x008EBDD0 `?DeleteObject@SCountedNamedRecord_008ebdd0@@SIXPAU1@@Z` (bound by
  0x008EBE90 as CCountedPointer<CHoverAnim>::DeleteData) and 0x008EBAE0 `??$__uninitialized_fill_n@PAUCHoverState@NCreatureMode@@IU12@@std@@...` (a struct
  CHoverState directly in NCreatureMode; bound by 0x008EC070 as the nested-class spelling).
- Tracker against main (fresh before) and at the worktree: no move.

## Queue notes
NAME_FIXES_QUEUE lines `land0611c 008ec1a0` and `s6w1 0x0073D630` name these rows; both selves already carry the STLport / CCountedPointer<CHoverAnim> spellings.
