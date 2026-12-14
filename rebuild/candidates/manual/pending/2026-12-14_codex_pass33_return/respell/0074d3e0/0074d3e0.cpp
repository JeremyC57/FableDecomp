// Leaf: ?erase@?$vector@V?$CIntelligentPointer@VCThingCreatureBase@@@@V?$allocator@V?$CIntelligentPointer@VCThingCreatureBase@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@VCThingCreatureBase@@@@PAV3@0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN

#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
class CThingCreatureBase;
typedef CIntelligentPointer<CThingCreatureBase> Handle;
template Handle* std::vector<Handle>::erase(Handle*, Handle*);
