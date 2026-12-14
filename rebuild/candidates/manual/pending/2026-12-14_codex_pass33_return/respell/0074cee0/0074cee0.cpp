// Leaf: ??$__find@PAV?$CIntelligentPointer@VCThingCreatureBase@@@@V1@@std@@YIPAV?$CIntelligentPointer@VCThingCreatureBase@@@@PAV1@0ABV1@ABUrandom_access_iterator_tag@0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST

#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/targeting_algorithms.h"
class CThingCreatureBase;
typedef CIntelligentPointer<CThingCreatureBase> Handle;
template Handle* __fastcall std::__find(Handle*, Handle*, const Handle&, const std::random_access_iterator_tag&);
