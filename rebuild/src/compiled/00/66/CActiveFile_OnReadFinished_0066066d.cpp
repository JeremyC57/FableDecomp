//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0066066d (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#pragma optimize("s", on)
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

template std::_List_base<CCountedPointer<CVillageTaskCarryCrate>,std::allocator<CCountedPointer<CVillageTaskCarryCrate> > >::~_List_base();
