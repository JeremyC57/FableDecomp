#pragma optimize("s", on)
// NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounter::CQuestInfoElementCounter(long graphic, long maximum, float scale) -- base element(scale), no counter, the graphic and the maximum stored, Value zeroed, own vtable
// Leaf: ??0CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656BD8; size-optimised TU as before (`and dword ptr [..],0` zero stores; the row's pragma is HEAD's).
// Callees: CQuestInfoElement::CQuestInfoElement(float) ??0CQuestInfoElement@CDrawQuestInfo@NPlayerGui@@QAE@M@Z @ 0x00656795 (float pushed
//   as a copy: `fld [esp+0Ch] ; push ecx ; fstp [esp]`).
// Names (P4A_VFT1, PLAN4 ruling R3): the constructor is Ego_r.pdb (0x00699046) / FableWin.pdb (0x020EA94A) public ??0CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z, and the
//   table already binds that spelling here (witness 0x0064FA0F). The class scope is NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounter in both PDBs'
//   type records (TPI unique name VCQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@) and in retail RTTI .?AVCQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@
//   (vftable 0x0125A4F0), so the vftable is ??_7CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@6B@.
// Vftable slots (rtti-vtables-full.tsv, all landed under these names): slot 0 DrawAt 0x006509F8, slot 1 CQuestInfoElement::Update 0x006567B8, slot 2 CQuestInfoElement::Clear 0x00644FE5, slot 3 GetType 0x00656BD4.
// Layout and members: engine/NPlayerGui_CDrawQuestInfo.h (Ego_r member names; the base element is 0x1c bytes in retail).
// Was a local model (struct CQuestInfoElement / CQuestInfoElementCounter with a placeholder v00 and descriptive members) emitting
//   ??0CQuestInfoElementCounter@NPlayerGui@@QAE@KKM@Z (unsigned long, unsigned long, float; types were descriptive) and ??_7CQuestInfoElementCounter@NPlayerGui@@6B@.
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
CDrawQuestInfo::CQuestInfoElementCounter::CQuestInfoElementCounter(long graphic, long maximum, float scale)
    : CQuestInfoElement(scale), PCounter(0), Graphic(graphic), Value(0), MaxValue(maximum)
{
}
}
