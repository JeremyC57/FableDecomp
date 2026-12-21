// std::list<CCountedPointer<CVillageTaskHorn> >::push_back(value_type const&) -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ?push_back@?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCVillageTaskHorn@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00660539, 26 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_LIST_1; best evidence, one source): the retail caller(s) 0x0065BE6C (CTCVillage::UpdateHornTasks) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?ListPushFrontWrapper_00660539@ListWrapper_00660539@@QAEXK@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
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
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR   // R4b: the (T*) constructor is its own row 0x0065E29D (retail calls it); no copy here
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

template void std::list<CCountedPointer<CVillageTaskHorn>, std::allocator<CCountedPointer<CVillageTaskHorn> > >::push_back(CCountedPointer<CVillageTaskHorn> const&);
