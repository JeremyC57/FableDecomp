// Leaf: ??$remove_copy@PAV?$CIntelligentPointer@VCThingCreatureBase@@@@PAV1@V1@@std@@YIPAV?$CIntelligentPointer@VCThingCreatureBase@@@@PAV1@00ABV1@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST

#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/targeting_algorithms.h"
class CThingCreatureBase;
typedef CIntelligentPointer<CThingCreatureBase> Handle;
template Handle* __fastcall std::remove_copy(Handle*, Handle*, Handle*, const Handle&);
