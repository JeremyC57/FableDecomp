//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   _Destroy_range<std::allocator<NCreatureHitNotification::std>>
//   Retail 0x005b26e9: __fastcall(first, last, alloc*, tag)
//   Loops [first,last) stride 4 calling first->Dtor(0) via __fastcall.
//   one int arg (the retail 'push 0'): scalar-deleting-destructor style.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00580a0b (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__destroy_aux@PAV?$CDefPointer@$$CBVCTattooDef@@@@@std@@YIXPAV?$CDefPointer@$$CBVCTattooDef@@@@0ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#pragma optimize("s",on)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTattooDef.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroMorph.h"

namespace std {
template void __destroy_aux<CDefPointer<const CTattooDef>*>(CDefPointer<const CTattooDef>*,CDefPointer<const CTattooDef>*,const __false_type&);
}
