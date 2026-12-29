// NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (thing at +0), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A2900, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable); compiler-generated. No call, jump or
//   reference reaches it: a pick-any copy that the linker kept.
// Name: FableWin.pdb has this spelling (object debug/tc_carrying.obj, symbol 209); one PDB set is enough. The function stands in the tail of tc_carrying.obj (between the
//   CTCCarrying functions and the CDefPointer<const CCarryingDef> functions), and the class is the only one of that object in FableWin.pdb that is not polymorphic
//   and has an intelligent pointer at +0 (Ego_r.pdb: CIntelligentPointer<CThing> thing +0, bool bypassSet +8). Its copy constructor stands near, 0x006A2BD0.
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10, operator delete 0x00BFE9BC.
// Was the generated stand-in ?ScalarDeletingDestructor_006a2900@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
#include "engine/CIntelligentPointer.h"
class CThing;
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
typedef NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser TSelf;

namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
