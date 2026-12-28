// Leaf: ?_M_fill_insert@?$vector@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXPAV?$CIntelligentPointer@VCThingAICreature@@@@IABV3@@Z
// Flags: /Gr
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32   // 0x004D6931 as in Fable.exe
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

template void std::vector<CIntelligentPointer<CThingAICreature> >::_M_fill_insert(CIntelligentPointer<CThingAICreature>*, unsigned int, const CIntelligentPointer<CThingAICreature>&);
