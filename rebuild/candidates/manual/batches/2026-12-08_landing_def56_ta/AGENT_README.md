# runs/ta (DEF56): 0x00593AC7 respelt to the STLport map<long, NUISystem::CComponent*> tree destructor (PRIORITY def56)

| row | old self | new self | how |
|---|---|---|---|
| 0x00593AC7 | made-up free `?OnReadFinished_13@@YIXPAUCActiveFile@@@Z` (catalog `StdList_Dtor_00593ac7`), calling clear by the made-up `?helper13@@YIXPAUCActiveFile@@@Z` | `??1?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@...@std@@QAE@XZ` | stlport/fable_map.h, explicit instantiation of `~_Rb_tree`, `FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE` (clear declared only: the call goes to 0x00593235's COMDAT), `/Os` as before; new test (`// Pass: 00593ac7_TEST PASS`) |

- Identity (two sources):
  1. Compiled on the shared stlport/fable_map.h `std::map<long, NUISystem::CComponent*>` (Ego_r.pdb CTCInventory::ItemsMenuEntries /
     AssignedIcons), the landed caller CTCInventory::~CTCInventory 0x00589C55 calls this spelling at 0x00589C7C / 0x00589C87 (retail
     `call 0x00593AC7` x2) and emits it as a COMDAT that pk_all reports EQ at 0x00593AC7 (run tb, evidence there).
  2. Retail structure: the implicit `~map` that object emits is `jmp ~_Rb_tree`, and retail has exactly that unreferenced stub at
     0x00593EE9 (`jmp 0x00593AC7`). The same pair exists for the set<EWeaponClass> tree destructor 0x00451B07 and its `jmp` 0x0045358B.
  Retail callers of 0x00593AC7 (scan of every call / jmp): 0x00589C7C, 0x00589C87 (0x00589C55) and the stub 0x00593EE9. No data reference.
- Name: STLport 4.6.2 `_Rb_tree::~_Rb_tree` (`_tree.h`, `~_Rb_tree() { clear(); }`, base `~_Rb_tree_base` inlined); in no PDB name set (std::
  names are not carved): DESCRIPTIVE_NAMES.tsv (basis best-evidence:template-instance-pk-eq). relabel.tsv: the catalog label
  `_global::StdList_Dtor_00593ac7` -> the tree class, `~_Rb_tree`.
- TABLE_CHANGES: delete `?helper13@@YIXPAUCActiveFile@@@Z 00593235 00593ac7` (the respelt self calls the STLport clear, already bound at
  0x00593235 with witness 0x005F4C8F). The 0x00589C55 binder line (`??1CComponentByLongMap@@QAE@XZ 00593ac7 00589c55`) is run tb's.
- The made-up `?OnReadFinished_13@@YIXPAUCActiveFile@@@Z` stays the self of 0x004DD56C (another address; NAME_FIXES open line).
- No T3_PORT_QUEUE line names 0x00593AC7. No header change. No `// Flags:` change (none before or after; catalog CompilerFlags unchanged).

## Gates (evidence/)
- Grades: non-strict RELOCATION_MATCH PASS HEAD and new. Strict: HEAD HEADER_POLICY (row-local CActiveFile; engine/CActiveFile.h
  available), new RELOCATION_MATCH PASS.
- relsym 0 problems. ppcheck 2 same. vtgate2 / vtmi GATE2 OK HEAD and new.
- pk_all v HEAD: new object 4 NOADDR (~_Rb_tree_base, ~_STLP_alloc_proxy, ~allocator, allocator::deallocate: unbound instantiation
  COMDATs), no NEQ. Symeq: each is identical, relocations included, to run tb's object's copy (tb/evidence/SYMEQ_ta_tb.txt).
  PK_MAIN.txt: identical against the main repo's bindings.
- Object-level gate for the new spelling: tb/evidence/CENSUS_tb.txt (126 sources: DEF55's map census, the engine/CTCInventory.h
  includers, every source naming the map / pair type or the made-up spellings; 0 CLFAIL): no landed object defines or references
  `??1?$_Rb_tree@J...CComponent...@QAE@XZ` or `??1?$map@J...` at HEAD. The only definers are ta's and tb's new objects: EQ at 0x00593AC7 (tb's
  pk via its leaf relocation; ta's is the graded leaf). No RETAIL_DISCARDED.
- Tracker (TRACKER_trkrun_ta.txt, descriptive_names line simulated): exactly 1 move, 0x00593235 split_unknown -> agree_descriptive (its last
  made-up binder line goes). 0x00593AC7 stays split_unknown until run tb lands.
- Witness (WITNESS_*_ta): no missing pair, no derived add line, no slot line. land_check pre: screen OK, stops at the claim line; lcrest PASS.
