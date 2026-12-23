# K_WIVES CTCHeroStats::GetWivesInMarriageState and its list: READY, 5 rows; graded and tested 2026-12-23 (SR29)

CTCHeroStats::GetWivesInMarriageState and the four functions of its parameter type `list<const CThingAICreature*>`. No header edit; nothing needed before it.

- **0057ae53** CTCHeroStats::GetWivesInMarriageState: takes `std::list<const CThingAICreature*>&` and `EMarriageState` now (Ego_r.pdb and FableWin.pdb), on the shared headers; the local CThingList is gone.
- **0057f5e1** = `_List_base<const CThingAICreature*>::clear`, **005805c9** = `push_back`, **0057fe01** = `insert`, **0057f525** = `_M_create_node`: instances of the shared stlport/fable_containers.h. No PDB holds them (both PDBs are Dinkumware builds); the element comes from 0057ae53's parameter, and each has only this chain of callers. Strong becomes pick-any.

List RS6 G002 for 0057ae53 (one line, the self name): done, in the same spelling. RS5 and RS6 have no other line for the row. The two calls of the private CThingList (clear, push_back) were not in the list and are cured too.

Copies: none that differs in the five rows. 00682810 binds the same names already and gets right with this kit.
Closes by OPEN.tsv: 0057f5e1.
Claimed by B: all five.

Rows (5):

- 0057ae53 `<plans>/src4/K_WIVES/0057ae53.cpp`: RELOCATION_MATCH; test PASS; new self ?GetWivesInMarriageState@CTCHeroStats@@QBEXAAV?$list@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@W4EMarriageState@@@Z
- 0057f5e1 `<plans>/src4/K_WIVES/0057f5e1.cpp`: RELOCATION_MATCH; test PASS; new self ?clear@?$_List_base@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@QAEXXZ
- 0057f525 `<plans>/src4/K_WIVES/0057f525.cpp`: RELOCATION_MATCH; test PASS; new self ?_M_create_node@?$list@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@IAEPAU?$_List_node@PBVCThingAICreature@@@2@ABQBVCThingAICreature@@@Z
- 0057fe01 `<plans>/src4/K_WIVES/0057fe01.cpp`: RELOCATION_MATCH; test PASS; new self ?insert@?$list@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@QAE?AU?$_List_iterator@PBVCThingAICreature@@U?$_Nonconst_traits@PBVCThingAICreature@@@std@@@2@U32@ABQBVCThingAICreature@@@Z
- 005805c9 `<plans>/src4/K_WIVES/005805c9.cpp`: RELOCATION_MATCH; test PASS; new self ?push_back@?$list@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@QAEXABQBVCThingAICreature@@@Z

Names that become equal to the original (5): 0057ae53 0057f525 0057f5e1 0057fe01 005805c9.

Lines table: `<plans>/K_WIVES_lines.tsv` (5 self, 5 source, 5 test, 4 call, 5 move). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
