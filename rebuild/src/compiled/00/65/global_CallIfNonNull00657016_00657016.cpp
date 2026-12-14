// DeleteData(CTarget*) -- `__fastcall`: calls the target's method @ 0x00656EAD with 1 when the pointer is non-null
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00657016, oracle length 12 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  test ecx, ecx ; je 0x657021 ; push 1 ; call 0x656ead ; ret 
// Tiny-body shape `CallIfNonNull` synthesised from the instruction pattern; the manifest label is
// propagated where it is a plain name, the other names are descriptive.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00657016 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteData@?$CCountedPointer@VCQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@@@SIXPAX@Z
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

template void __fastcall CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElementCounterList>::DeleteData(void*);
