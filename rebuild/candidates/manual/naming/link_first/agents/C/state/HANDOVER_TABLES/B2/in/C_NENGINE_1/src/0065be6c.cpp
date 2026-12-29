// CTCVillage::UpdateHornTasks -- add missing horn tasks at curfew, remove them afterward.
// Inline-budget: /d2inlS10 expands the original implicit predicate copy; S20 also expands its owning constructor.
// Retail: 0065be6c,336 bytes.
// Leaf: ?UpdateHornTasks@CTCVillage@@AAEXXZ
// Caller edit (LF6_CPCALL_1, ruling R4b): FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR declares the counted-pointer (T*) constructor only, so this
//   TU calls the home row 0x0065E29D (as retail does) and no longer emits its own pick-any copy of it (65 bytes: this frame-pointer
//   TU's `optimize("y", off)` gave the copy a push ebp / mov ebp,esp frame; retail's home is the 62-byte FPO body). The leaf is unchanged.
// Flags: /d2inlS10
// Copies: _M_create_node and insert of list<CCountedPointer<CVillageTaskHorn> > are declared `extern template`: they are the rows 0x0065F37A and
//   0x0065FD39. A copy written here has a frame pointer, because this file is compiled with `optimize("y", off)`; the homes have none.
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
#define FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS
#define FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33   // CVillageTaskBase: the constructor and the destructor in the class
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_CISHORNTASKWITHTHISHORN_CTOR_OUTOFLINE   // the constructor is the row 0x0065F0FA
#define FABLE_RETAIL_CISHORNTASKWITHTHISHORN_CALL_OUTOFLINE   // operator() is the row 0x0065F116
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#include "engine/CThing.h"
// The deleting destructors of the two smart pointers are speed code (0x004A9710, 0x0048A4F0); the templates written at the end of this file are size code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#pragma optimize("s", on)   // the constructor 0x0065EDBA and the destructor functions of the task are size code
#include "engine/CVillageTaskHorn.h"
#pragma optimize("", on)
#include "engine/CVillageDef.h"
#include "engine/CTCVillage.h"
#include "engine/CGameTimeManager.h"
#include "engine/CWorld.h"
#include "engine/CIsHornTaskWithThisHorn.h"
#include "stlport/fable_algorithm.h"
extern template CIntelligentPointer<CThing>::CIntelligentPointer(CThing*);   // 0x004A96F0
extern template std::_List_node<CCountedPointer<CVillageTaskHorn> >* std::list<CCountedPointer<CVillageTaskHorn> >::_M_create_node(const CCountedPointer<CVillageTaskHorn>&);   // 0x0065F37A
extern template std::list<CCountedPointer<CVillageTaskHorn> >::iterator std::list<CCountedPointer<CVillageTaskHorn> >::insert(std::list<CCountedPointer<CVillageTaskHorn> >::iterator, const CCountedPointer<CVillageTaskHorn>&);   // 0x0065FD39
#pragma optimize("y",off)
#pragma optimize("s",on)
void CTCVillage::UpdateHornTasks()
{
 if(PeekWorld().PeekGameTimeManager().IsTimeBetween(GetPDef()->CurfewStartTime,GetPDef()->CurfewFinishTime)) {
  if(!HornTasksAdded) {
   for(std::list<CIntelligentPointer<CThing> >::iterator horn_it=VillageHorns.begin();horn_it!=VillageHorns.end();++horn_it) {
    CIntelligentPointer<CThing>&p_horn=*horn_it;
    std::list<CCountedPointer<CVillageTaskHorn> >::const_iterator task_it=std::find_if(HornTasks.begin(),HornTasks.end(),CIsHornTaskWithThisHorn(p_horn));
    if(task_it==HornTasks.end())HornTasks.push_back(CCountedPointer<CVillageTaskHorn>(new CVillageTaskHorn(*p_horn)));
   }
   HornTasksAdded=true;
  }
 } else if(HornTasksAdded) {
  for(std::list<CIntelligentPointer<CThing> >::iterator horn_it=VillageHorns.begin();horn_it!=VillageHorns.end();++horn_it)
   RemoveThingFromAllTasks(*horn_it->Get());
  HornTasksAdded=false;
 }
}
#pragma optimize("y", on)   // the templates written at the end of the file have no frame pointer
