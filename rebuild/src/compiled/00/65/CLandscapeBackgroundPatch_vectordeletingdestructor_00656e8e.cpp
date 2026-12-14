//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Byte-exact reconstruction of CLandscapeBackgroundPatch::`vector_deleting_destructor'
//   retail 0x00656e8e, __fastcall(void*)(CLandscapeBackgroundPatch* this, unsigned int flags)
//   
//   Shape: scalar/vector deleting destructor.
//   push esi; mov esi,ecx
//   lea ecx,[esi+0x10]; call <member-dtor at +0x10>
//   test [esp+8],1 ; je +; push esi; call operator delete; pop ecx
//   mov eax,esi; pop esi; ret 4
//   member subobject destructor at this+0x10 (thiscall -> fastcall self in ecx)
//   operator delete (cdecl)
//   __fastcall: this in ecx, flags on stack. Model as fastcall with an edx dummy
//   so that 'flags' lands on the stack at [esp+8] like retail.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00656e8e (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??_GCQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z
// Flags: /O2 /Oy /W3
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

// Fidelity: scaffolding, not retail. Instantiate the shared counted-pointer
// deleter to request the compiler-generated destructor of this exact type.
template void __fastcall CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounter>::DeleteData(void*);
