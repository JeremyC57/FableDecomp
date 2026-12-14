//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00656873 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??_GCQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z
// Flags: /O2 /Oy /W3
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

// Fidelity: scaffolding, not retail. Instantiate the shared counted-pointer
// deleter to request the compiler-generated destructor of this exact type.
template void __fastcall CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar>::DeleteData(void*);
