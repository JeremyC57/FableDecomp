// NPlayerGui::CDrawQuestInfo::CQuestInfoElementTick::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x006568BB, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCQuestInfoElementTick@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656ECC, 28 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: Ego_r.pdb and FableWin.pdb have this spelling (object debug/player_gui_draw_modules.obj, symbol 604, release/player_gui_draw_modules.obj,
//   symbol 337). No other deleting destructor calls that destructor.
// Callees: ??1CQuestInfoElementTick@CDrawQuestInfo@NPlayerGui@@QAE@XZ 0x006568BB, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"

namespace {
void EmitCQuestInfoElementTickDeletingDestructor(NPlayerGui::CDrawQuestInfo::CQuestInfoElementTick* p)
{
    p->~CQuestInfoElementTick();
}
}
