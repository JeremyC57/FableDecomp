// CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounter>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065700A, 12 bytes, `test ecx,ecx ; je ; push 1 ; call ??_G ; ret` (the element classes declare no destructor, so
//   delete calls the landed ??_GCQuestInfoElementCounter 0x00656E8E directly). A static __fastcall member (data in ecx): only its address is used, stored
//   as the count block's delete function by the landed 0x006570FA CCountedPointer<CQuestInfoElementCounter>(T*) (reloc_bindings binds it to 0x0065700A).
// New manifest row (missing-code inventory, MC1 draft held for the 0x0064FA0F port; kit LF2_QUESTCOUNTER_1). Name: FableWin.pdb public (one PDB set).
// Shape: engine/CCountedPointer.h DeleteData over engine/NPlayerGui_CDrawQuestInfo.h; size-mode TU, the text of the landed sibling
//   DeleteData<CQuestInfoElementCounterList> 0x00657016; the explicit instantiation emits the COMDAT.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"
template void __fastcall CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounter>::DeleteData(void*);
