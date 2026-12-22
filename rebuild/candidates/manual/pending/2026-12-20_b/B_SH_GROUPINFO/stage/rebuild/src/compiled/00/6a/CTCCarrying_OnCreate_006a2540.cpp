// CTCCarrying::OnCreate() -- create one empty carry slot per slot type the thing's CCarryingDef makes available, then re-sort the slot map
// Leaf: ?OnCreate@CTCCarrying@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A2540, 312 bytes, plain `ret` (VC7.1 aligns the frame itself, `and esp,-8`,
//   for the 8-byte intelligent-pointer temporaries).
// Callees: CDefClassBase::GetSubDef<CCarryingDef>(CDefPointer*) @ 0x006A2FA0 (manifest "GetSubDef<CAICreatureWillPower
//   IndicatorDef>" is a byte-twin propagation), CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem
//   @ 0x00A01B90 / dtor @ 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C, held in edi), the slot vector's
//   _M_insert_overflow @ 0x006A3A70 (manifest "Vector_ReserveAndFill"), the slot sort @ 0x006A3F20 (first/last in ecx/edx,
//   the comparator by value: modelled `__fastcall`; manifest "Sound_MakePriorityHeap"), the def's virtual slot 1.
// Layout = Ego_r.pdb CTCCarrying: CarrySlots (CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess>: retail
//   12-byte vector, Compare +0xc, Dirty +0xd) +0x0c; CCarryingDef AvailableCarrySlots (vector<long>) +0x28; CThing PDef +0x70.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCARRYINGDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCCARRYING_ONCREATE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCarryingDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"

void CTCCarrying::OnCreate()
{
    CDefPointer<const CCarryingDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    for (unsigned long i = 0; i < def->AvailableCarrySlots.size(); ++i)
        CarrySlots.Insert(def->AvailableCarrySlots[i], CIntelligentPointer<CThing>(0));
    CarrySlots.Update();
}
