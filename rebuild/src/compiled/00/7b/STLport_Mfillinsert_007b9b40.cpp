// Leaf: ?_M_fill_insert@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThingObject@@@@IABV3@@Z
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
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CThingObject.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

namespace std {
template void vector<CIntelligentPointer<CThingObject> >::_M_fill_insert(CIntelligentPointer<CThingObject>*,
                                                                             unsigned int,
                                                                             const CIntelligentPointer<CThingObject>&);
}