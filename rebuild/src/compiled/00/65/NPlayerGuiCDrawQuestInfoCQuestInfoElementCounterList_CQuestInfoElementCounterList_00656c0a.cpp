#pragma optimize("s", on)
// NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounterList::CQuestInfoElementCounterList(long graphic, long maxValue, float scale) -- base element(scale), the graphic and the maximum stored around a zeroed Value, own vtable
// Leaf: ??0CQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656C0A; size-optimised TU as before (`and dword ptr [..],0` zero stores; the row's pragma is HEAD's).
// Callees: CQuestInfoElement::CQuestInfoElement(float) ??0CQuestInfoElement@CDrawQuestInfo@NPlayerGui@@QAE@M@Z @ 0x00656795 (float pushed
//   as a copy: `fld [esp+0Ch] ; push ecx ; fstp [esp]`).
// Names (P4A_VFT1, PLAN4 ruling R3): the constructor is Ego_r.pdb (0x0069907D) / FableWin.pdb (0x020EAA8E) public ??0CQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z, and the
//   table already binds that spelling here (witness 0x0064FA77). The class scope is NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounterList in both PDBs'
//   type records (TPI unique name VCQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@) and in retail RTTI .?AVCQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@
//   (vftable 0x0125A504), so the vftable is ??_7CQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@6B@.
// Vftable slots (rtti-vtables-full.tsv, all landed under these names): slot 0 DrawAt 0x00650C1D, slot 1 CQuestInfoElement::Update 0x006567B8, slot 2 CQuestInfoElement::Clear 0x00644FE5, slot 3 GetType 0x00656C38.
// Layout and members: engine/NPlayerGui_CDrawQuestInfo.h (Ego_r member names; the base element is 0x1c bytes in retail).
// Was a local model (struct CQuestInfoElement / CQuestInfoElementCounterList with a placeholder v00 and descriptive members) emitting
//   ??0CQuestInfoElementCounterList@NPlayerGui@@QAE@JJM@Z and ??_7CQuestInfoElementCounterList@NPlayerGui@@6B@.
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTERLIST_CTOR
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#include "engine/EGameAction.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElementCounterList::CQuestInfoElementCounterList(long graphic, long maxValue, float scale)
    : CQuestInfoElement(scale), Graphic(graphic), Value(0), MaxValue(maxValue)
{
}
}
