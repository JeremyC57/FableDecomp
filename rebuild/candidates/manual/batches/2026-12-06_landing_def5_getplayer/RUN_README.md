# runs/getplayer (agent DEF, 2026-12-06): 0x0049D850 respelt to CWorld::GetPlayer(unsigned long) (NAME_FIXES_QUEUE c610 / land1011bu)

land_scripted run dir, 1 row. Worktree 3006a707b0 for compiles.
- **Row:** HEAD defined the stand-in `?_Cons_val_pair_EHeroMorphType_CEntry@@YIXPAX@Z` (a __fastcall forwarder to sub_4498c0).
  rows/0049d850.cpp defines `?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z` (Ego_r.pdb, protected) on engine/CWorld.h (FABLE_RETAIL_CWORLD +
  _EVENTACTIONS, PlayerManager +0x0C) and engine/CPlayerManager.h (FABLE_RETAIL_CPLAYERMANAGER, GetPlayer(long) returns CPlayer&):
  `return &PlayerManager->GetPlayer(number);` -- VC7.1 keeps retail's tail call (`mov ecx,[ecx+0Ch] ; jmp`, the number left in the
  caller's slot). No header edit. tests/0049d850_test.cpp: a self-contained behaviour test (HEAD's test linked the stand-in names).
- **Table:** one delete, `?sub_4498c0@@YIXPAX@Z` 0x004498C0 (witness 0x0049D850, the only emitter); the new callee
  `?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z` 0x004498C0 is already bound (witness 0x00449B20).
- **Binders:** the 23 landed callers and the table line (witness 0x00629240) already use the new spelling.
- **Catalog:** relabel.tsv 0x0049D850 -> CWorld / GetPlayer. **Tracker:** split_fixable -> agree_pdb.
- Note: rebuild/compile-gate/retail-parity.tsv still names the old leaf `?_Cons_val_pair_EHeroMorphType_CEntry@@YIXPAX@Z` for this
  address (a generated file; regenerate at landing).
- **.drectve:** head and new equal (evidence/drectve_*.txt).
- apply_table --dry on the repo root: 0 misses, 0 new multi-target (evidence/apply_table_dry.txt).
