# runs/me (DEF55): 0x00592BCE respelt to the STLport `_M_erase`, with its binders 0x00593235 (respelt `clear`) and 0x00625ED0 (PRIORITY def53)

| row | old self | new self | how |
|---|---|---|---|
| 0x00592BCE | made-up `?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z` | `?_M_erase@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@...AAEXPAU?$_Rb_tree_node@...@Z` | stlport/fable_map.h + explicit instantiation, `/Os` pragma (as before); new test |
| 0x00593235 | made-up `?OnKill@@YIXPAUAutoTinyOwnedList@@@Z` (callee the made-up `?AutoTinyFreeListAllocation_00592bce@@YGXPAX@Z`) | `?clear@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@...QAEXXZ` (already bound here, witness 0x005F4C8F) | fable_map.h + MERASE_DECL_ONLY + explicit instantiation, `/Os`; new test |
| 0x00625ED0 | made-up non-virtual `?GlobalUpdate@CTCQuickAccessMenu@@QAEX_N@Z` | `?GlobalUpdate@CTCQuickAccessMenu@@UAEX_N@Z` (Ego_r 0x0066A7B0 + FableWin 0x02119F70) | the binder: row-local CRbTree / SRbNode -> fable_map.h `std::map<long, NUISystem::CComponent*>` (CTCInventory::ItemsMenuEntries / AssignedIcons, Ego_r names), MERASE_DECL_ONLY; GlobalUpdate virtual (row-local CTCBase declares the virtual `?GlobalUpdate@CTCBase@@UAEX_N@Z`, both PDBs; the explicit `__vftable` member becomes the vfptr, same +0) |

- Identity: 0x00592BCE's callers are 0x00593235 (clear), 0x00625ED0 (x2) and 0x00628000 (x2) only (retail scan of every `call 0x592bce`), all on
  the two CTCInventory maps. pk_all with the after tables: the `_M_erase` copy is EQ at 0x00592BCE in 0x005F519F, 0x00628000, 0x00627BE0
  (OBJECT_GATE_MERASE.txt). No PDB name set carves std:: names (0 `_M_erase` lines in egor / fablewin / egod): two DESCRIPTIVE_NAMES lines
  (00592bce best-evidence:template-instance-pk-eq; 00593235 one-source:caller-binding). No T3_PORT_QUEUE line names any of the three rows.
- 0x00625ED0's clear: the shared inline clear made the TU emit an `/O2` clear COMDAT (51 bytes), a NEW NEQ at 0x00593235. Fixed (attempt 2)
  by the explicit `/Os` specialisation of clear the landed 0x00628000 uses; its copy is now EQ at 0x00593235 and
  symeq 826bb8037d18 = 0x005F519F's copy. (Attempt 1, an `/Os` explicit instantiation or `/Os` around the include, does not change the
  instantiated copy: VC7.1 instantiates at the end of the TU.)
- relabel.tsv: 0x00592BCE / 0x00593235 catalog names -> the `std::_Rb_tree<long,std::pair<long const,NUISystem::CComponent*>,...>` class,
  `_M_erase` / `clear` (the catalog "LTextTreeWalkThrough::BuildTreeArray" / "_global::RbTree_Clear_00593235" were propagated; STANDIN_LEAF
  WARN on 0x00592BCE until applied).
- TABLE_CHANGES: delete `?_M_erase@CRbTree@@QAEXPAUSRbNode@@@Z 00592bce 00625ed0`; add the STLport `_M_erase` line at 00592bce with
  witness 00593235 (the witness stage's derived HAND_TABLE_CHANGES_1.tsv line).

## Gates (evidence/)
- Grades: RELOCATION_MATCH PASS non-strict HEAD and new. Strict: HEAD 0x00592BCE / 0x00593235 LEAF_MISMATCH (the made-up leaves), 0x00625ED0
  HEADER_POLICY; new 0x00592BCE / 0x00593235 strict RELOCATION_MATCH PASS, 0x00625ED0 HEADER_POLICY (the same 7 SHARED_HEADER_AVAILABLE
  classes as HEAD: R57-3 / Q52-1 parity; the full port is the PRIORITY def51 campaign item).
- relsym 3 objects, 0 problems. ppcheck 5 same. vtgate2 / vtmi GATE2 OK HEAD and new.
- pk_all v HEAD: 0x00592BCE 2 NOADDR (the instantiation's `deallocate` / `_Destroy` COMDATs, unbound); 0x00593235 no other symbol;
  0x00625ED0 1 EQ / 18 NOADDR -> 2 EQ / 18 NOADDR (gains the clear copy, EQ). No NEQ. PK_MAIN.txt: identical against the main repo.
- Object-level gate (OBJECT_GATE_MERASE.txt; census of 203 sources, CENSUS_me.txt: the include closure of engine/CTCInventory.h (the one
  header declaring the map) plus every source naming the map / pair type or including CTCInventoryTrade.h; 0 CLFAIL): every landed definer of the `_M_erase` /
  `clear` spellings (0x005F519F, 0x00628000, 0x00627BE0) and the new objects: all EQ. Nothing exempt; no RETAIL_DISCARDED line.
- Link (LINK_R52_*.txt): the three new objects with 0x00628000 / 0x00627BE0 / 0x005F519F, both orders: the same 4 LNK2005 as HEAD (the
  0x00628000 / 0x00627BE0 same-TU rows); nothing new.
- Tracker (TRACKER_trkrun_me.txt, with the descriptive_names lines simulated): exactly 2 moves, 0x00592BCE split_unknown -> agree_descriptive,
  0x00625ED0 agree_unverified -> agree_pdb. 0x00593235 stays split_unknown (its other binder, 0x00593AC7's made-up `?helper13@@YIXPAUCActiveFile@@@Z`;
  NAME_FIXES).
- Witness (rerun after the add line): reproduced 2 / 2 table lines; no missing pair; no derived add line. land_check pre: screen OK,
  stops at the claim line; lcrest PASS.
