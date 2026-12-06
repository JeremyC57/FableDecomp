# runs/deletecomponents (agent DEF, 2026-12-06, round six): 0x0059C8AE respelt to CTCInventoryTrade::DeleteComponents (NAME_FIXES PRIORITY def5)

land_scripted run dir, 1 row, worktree 478e3f6186. No header change (all opt-ins it uses are in the repo).
- **0x0059C8AE:** HEAD defined `?DeleteComponents@CTCInventoryTrade_Retail@@QAEXXZ` on a row-local model (written when engine/CTCInventoryTrade.h
  sat 0x50 above retail; its retail branch now has PCurrentOpenTradeMenu at +0x224). Ported onto the headers: CTCInventoryTrade.h
  (FABLE_RETAIL_CTCINVENTORYTRADE + _CLOSEINVENTORY, which declares DeleteComponents) with FABLE_RETAIL_CTCINVENTORYBASE (the typed
  Components vector at +0x0C; pop_back = `add dword ptr [esi+10h],-4`), NUISystem_CComponent.h (virtual destructor: `push 1 ; call [eax]`),
  NUISystem_CManager.h (GetInstance 0x0041E5F2; the two virtual calls are slot 37 ClearBastardChild (+0x94) and slot 29 ClearActionParams
  (+0x74) by the header's vtable order, proven by the byte match) and NUISystem_CList.h (FABLE_RETAIL_CLIST: the static
  NUISystem::CList::GPreviousSelected 0x013B8A98, cleared through the out-of-line STLport _List_base::clear 0x004855A3, a tail jump, as
  CList::ClearPreviousSelected 0x0048573D). Size-optimised TU, as HEAD.
- **Grades:** strict HEAD HEADER_POLICY -> RELOCATION_MATCH PASS, 0 WARN (HEAD's RELOC_NAME on the made-up global is gone). Every
  relocation is bound (evidence/relocs_0059c8ae.tsv).
- **Table:** TABLE_CHANGES deletes `?clear@CNodeList@@QAEXXZ 004855a3` (witness 0x0059C8AE, the only emitter). HAND_TABLE_CHANGES
  rewitnesses `?g_frontEndNodeList@@3UCNodeList@@A 013b8a98` from 0x0059C8AE to 0x00621C80: CTCInventoryQuests::CloseInventory 0x00621C80 and
  CloseInventoryPC 0x00621720 still emit that made-up spelling (NAME_FIXES.tsv 0x013B8A98 asks for their respell).
- **Binders:** 0x005AE972, 0x005AC0FE, 0x0059E2C7 and runs/opensell 0x005AC0EE already bind the new spelling (table line witness 0x005AE972).
- **Test:** unchanged (HEAD's self-contained behaviour test). **Catalog:** unchanged.
