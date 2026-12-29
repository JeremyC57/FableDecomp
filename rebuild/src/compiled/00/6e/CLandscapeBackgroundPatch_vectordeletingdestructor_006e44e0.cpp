// NSpeechGainManager::CActiveDialogueInfo::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (ThingSpeaking at +0), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCActiveDialogueInfo@NSpeechGainManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E44E0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable); compiler-generated. No call, jump or
//   reference reaches it: a pick-any copy that the linker kept.
// Name: compiler-made, in no PDB; the class follows from the object. The function stands in the tail of tc_talk.obj (NSpeechGainManager and CTCTalk functions on both sides; the copy constructor of the same class
//   is 0x006E4900). The class is the only one of tc_talk.obj in FableWin.pdb that is not polymorphic and has an intelligent pointer at +0 (symbol 41, public
//   ??1CActiveDialogueInfo@NSpeechGainManager@@QAE@XZ; Ego_r.pdb: CIntelligentPointer<CThing> ThingSpeaking +0).
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10, operator delete 0x00BFE9BC.
// Was the generated stand-in ?ScalarDeletingDestructor_006e44e0@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#define FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO
class CThing;
#include "engine/NSpeechGainManager.h"

namespace {
void EmitCActiveDialogueInfoDeletingDestructor(NSpeechGainManager::CActiveDialogueInfo* p)
{
    p->~CActiveDialogueInfo();
}
}
