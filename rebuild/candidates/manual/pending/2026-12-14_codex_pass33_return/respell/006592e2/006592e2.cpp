// Leaf: ?AddTorchToVillage@CTCVillage@@QAEXAAVCThing@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: expand HasTC but keep the retail bitset test call at +36.
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_VILLAGE_ADD_TORCH_PASS33
#include "engine/CTCVillage.h"
#include "engine/CThing.h"
#include "engine/CTCVillageMember.h"

#pragma optimize("s", on)
void CTCVillage::AddTorchToVillage(CThing& torch)
{
    CIntelligentPointer<CThing> pointer(&torch);
    VillageTorches.push_back(pointer);
    CTCVillageMember* member = 0;
    pointer.Get()->GetTC(&member);
    member->SetPVillage(this);
}
#pragma optimize("", on)
