// NPlayerGui::CDrawQuestInfo::CQuestInfoElement::CQuestInfoElement(float) -- store the vtable, zero ID/ScriptID and the primitive-handle vector, keep
//   the scale argument at +0x0c.
// Leaf: ??0CQuestInfoElement@CDrawQuestInfo@NPlayerGui@@QAE@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00656795, length 35 bytes. No callees.
// Name: the body stores vtable 0x0125A2B4 = .?AVCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@ (slot 1 Update 0x006567B8, slot 2 0x00644FE5 walks the
//   +0x10/+0x14 vector); Ego_r.pdb/FableWin.pdb ctor ??0CQuestInfoElement@CDrawQuestInfo@NPlayerGui@@QAE@M@Z (one float). Layout from Ego_r.pdb: ID +4,
//   ScriptID +8, float Scale +0x0c, vector<CEnginePrimitiveHandle> PrimitiveHandles +0x10 (PDB 16 bytes, retail STLport 12: retail object 0x1c). The nine
//   callers are the derived element constructors (CQuestInfoElementBar 0x0064A450 / 0x00656B1B, ...). The catalog label "CVsyncCallbackTimerInfo" is
//   propagated.
// Shape: argument loaded into edx first, `mov eax,ecx ; xor ecx,ecx`, vtable, then members in order: a plain initialiser list.
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENT_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
namespace NPlayerGui {
CDrawQuestInfo::CQuestInfoElement::CQuestInfoElement(float scale)
    : ID(0), ScriptID(0), Scale(scale)
{
}
}
