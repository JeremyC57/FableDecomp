// Leaf: ??$__uninitialized_fill_n@PAV?$CIntelligentPointer@VCThingObject@@@@IV1@@std@@YIPAV?$CIntelligentPointer@VCThingObject@@@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // 0x0065D7BA as in Fable.exe
#include "engine/CThingObject.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

namespace std {
template CIntelligentPointer<CThingObject>* __fastcall __uninitialized_fill_n(
    CIntelligentPointer<CThingObject>*, unsigned int, const CIntelligentPointer<CThingObject>&, const __false_type&);
}
