//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Byte-exact reconstruction of CLandscapeBackgroundPatch scalar deleting destructor @ 0x00656e6f
//   __fastcall(this, unsigned int flags) -> void*
//   push esi; mov esi,ecx
//   lea ecx,[esi+0x10]; call 0x440c40   (inner member dtor)
//   test byte ptr[esp+8],1; if set push esi; call operator delete; pop ecx
//   mov eax,esi; pop esi; ret 4
//   Inner member at +0x10 has a __fastcall destructor (0x440c40).
//   scalar deleting destructor: run inner dtor, optionally free
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00656e6f (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??_GCQuestInfoElementTimer@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z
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
template void __fastcall CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElementTimer>::DeleteData(void*);
