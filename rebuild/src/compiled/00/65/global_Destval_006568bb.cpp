//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   _Dest_val<...> @ 0x006568bb
//   push esi; mov esi,ecx; lea ecx,[esi+0x20]; call member_dtor; lea ecx,[esi+0x10]; pop esi; jmp base_dtor
//   Destroy the embedded member at +0x20, then tail-jump the base destructor at +0x10.
//   Naming (NF449 gen, 2026-11-25): callee-only respell of this row's destructor stand-in calls to the PDB destructor (T1 tracker;
//   target self rows' Leaf), as a qualified destructor call on a bodiless declaration (no layout; rulings r2/r3):
//   0x0099B510 ??1CWideString@@QAE@XZ (was @FableMemberDtor_006568bb@4)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006568bb (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CQuestInfoElementTick@CDrawQuestInfo@NPlayerGui@@QAE@XZ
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
template void __fastcall CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElementTick>::DeleteData(void*);
