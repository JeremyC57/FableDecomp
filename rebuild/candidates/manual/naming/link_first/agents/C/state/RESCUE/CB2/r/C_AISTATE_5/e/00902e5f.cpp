// CAIStateGroup_HoverWanderAroundThing::Alloc() -- the AI state-group factory: new CAIStateGroup_HoverWanderAroundThing (operator new 0x00BFEA1A, 0x24 bytes), then a tail jump to the out-of-line default constructor 0x00902907 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_HoverWanderAroundThing@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902E5F, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_HoverWanderAroundThing@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_HoverWanderAroundThing) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_HoverWanderAroundThing@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00902907.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_PURE_ISCOMBATSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_INLINE_DTOR
// The deleting destructor of CIntelligentPointer<const CThingGameObject> is speed-mode code in Fable.exe (0x0069BAF0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#include "rebuild_abi.h"
class CThingGameObject;
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThingGameObject
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_HoverWanderAroundThing.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_HoverWanderAroundThing::Alloc()
{
    return new CAIStateGroup_HoverWanderAroundThing;
}