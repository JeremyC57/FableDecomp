# LF2_QUESTCOUNTER_1: CDrawQuestInfo::AddCounter moves onto the shared quest-info header, so CCountedPointer<CQuestInfoElementCounter>::DeleteData lands

Link-first kit (LF2, HOLDS.tsv item 0x0065700A pickany_differ). 1 new row, 1 landed row ported in place, 1 shared header gets guarded
add-only opt-ins. Plain C++, no asm.

## Rows
| row | change | grade |
|---|---|---|
| 0x0064FA0F NPlayerGui::CDrawQuestInfo::AddCounter(const CCharString&, long, float) | retype: the local CDrawQuestInfo model (element classes with a virtual destructor) replaced by engine/NPlayerGui_CDrawQuestInfo.h | RELOCATION_MATCH, leaf unchanged |
| 0x0065700A CCountedPointer<CQuestInfoElementCounter>::DeleteData | new row (the MC1_DELDATA_1 draft held for this port), FableWin.pdb spelling | RELOCATION_MATCH, test PASS |

## Why
- The local model gave CQuestInfoElement a virtual destructor. So the pick-any DeleteData<CQuestInfoElementCounter> that 0x0064FA0F emits
  called vtable slot 0, while retail 0x0065700A calls ??_GCQuestInfoElementCounter 0x00656E8E directly (the PDB classes declare no destructor).
  On the shared header the copy is EQ.
- The TU's `optimize("y", off)` is now scoped to AddCounter. The ebp frame belongs only to the leaf; the pick-any copies the TU emits
  (??_G 0x00656E8E, DeleteData 0x0065700A, CCountedPointer<CQuestInfoElementCounter>(T*) 0x006570FA, the converting constructor 0x00654BC0)
  are frameless in retail.
- With the base-element counted pointer's destructor declared out of line (retail 0x0043E1C0, the header's existing specialization
  declaration), the TU no longer emits its differing inline copy.

## Pick-any copies of 0x0064FA0F (pk_all, HEAD -> kit)
- HEAD: NEQ 0x0065700A, 0x00654BC0, 0x006570FA, 0x0043E1C0.
- Kit: EQ 0x0065700A, 0x00654BC0, 0x006570FA, 0x00656E8E, 0x00654B94; NEQ none.
- That clears three pre-existing pick-any debts as well as the held collision.

## Header opt-in (engine/NPlayerGui_CDrawQuestInfo.h, guarded, add-only)
- `FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE`:
  - the PDB overload `?AddCounter@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z` (Ego_r + FableWin);
  - the element constructor `??0CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z` (when FABLE_RETAIL_QUEST_INFO_ADD_PASS33 is off);
  - the existing out-of-line `~CCountedPointer<CQuestInfoElement>` specialization declaration, whose guard widens to this opt-in too.
  - Declarations only; the default path is unchanged.

## Link items cleared
- collision: 0x0065700A (`C_pickany_differ`, the copy in 0x0064FA0F). HOLDS.tsv line 0x0065700A can be deleted.

## Landing
- Queue subject: `land: LF2_QUESTCOUNTER_1, CDrawQuestInfo::AddCounter moves onto the shared quest-info header and CCountedPointer<CQuestInfoElementCounter>::DeleteData gets its row, 1 row + 1 in-place port (link-first kit LF2_QUESTCOUNTER_1)`
- Body: `0x0064FA0F modelled CDrawQuestInfo locally with a virtual element destructor, so its pick-any DeleteData<CQuestInfoElementCounter> called a vtable slot where retail calls the counter's ??_G directly. It now uses engine/NPlayerGui_CDrawQuestInfo.h (one guarded opt-in: the PDB AddCounter overload, the element constructor and the out-of-line base counted-pointer destructor), with the frame-pointer pragma scoped to the leaf; every pick-any copy it emits is now EQ to retail (three earlier NEQ debts cleared). The held 0x0065700A DeleteData lands (FableWin spelling).`
