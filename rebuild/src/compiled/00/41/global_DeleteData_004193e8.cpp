//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Swap in new data and destroy the old through its vtable slot 0 (flag arg 1).
//   __fastcall this=ecx, newData=stack (ret 4).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004193e8 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?reset@?$scoped_ptr@VCWorld@@@boost@@QAEXPAVCWorld@@@Z
// Flags: /O2 /Oy /W3 /Os
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#include "engine/CWorld.h"
#include "boost/scoped_ptr.h"

template void boost::scoped_ptr<CWorld>::reset(CWorld*);
