//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CCountedPointer_00656e3e::CCountedPointer_00656e3e(T*) -- adopt the object: null-checked count block with the per-type destroy function
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00656F2F, oracle length 62 bytes.
//   Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//   13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//   
//   Retail bytes:  mov eax,[esp+4] ; test eax,eax ; push esi ; mov esi,ecx ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; Z: mov dword ptr [esi+4],0 ; mov eax,esi ; pop esi ; ret 4
//   Constructor of the intrusive-count smart pointer {object, count block}: stores the object,
//   then for a non-null object allocates the 12-byte block {1, destroy fn 0x00656E3E, object}
//   (operator new @ 0x00BFEA1A, null-checked), else leaves the block pointer null. Named like the
//   Reset family (unique manifest label, else the destroy function). One of 15 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00656f2f (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$CCountedPointer@VCQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@@@QAE@PAVCQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_QUEST_BAR_DTOR_PASS33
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

template CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar>::CCountedPointer(NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar*);
