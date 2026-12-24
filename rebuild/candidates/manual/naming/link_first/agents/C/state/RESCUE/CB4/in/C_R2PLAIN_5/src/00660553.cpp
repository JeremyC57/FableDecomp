// Leaf: ?push_back@?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCVillageTaskPatrol@@@@@Z
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00660539 of the same function)
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#define FABLE_RETAIL_HORN_TASKS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CVILLAGETASKHORN
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#include "engine/CThing.h"
#include "engine/CVillageDef.h"
#include "engine/CTCVillage.h"
#include "engine/CGameTimeManager.h"
#include "engine/CWorld.h"
#include "engine/CIsHornTaskWithThisHorn.h"
#include "stlport/fable_algorithm.h"
#pragma optimize("s", on)
#include "engine/CCountedPointer.h"
class CVillageTaskPatrol;
template void std::list<CCountedPointer<CVillageTaskPatrol>, std::allocator<CCountedPointer<CVillageTaskPatrol> > >::push_back(CCountedPointer<CVillageTaskPatrol> const&);
