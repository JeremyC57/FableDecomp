// CTCTargetingBase::CTCTargetingBase(CThing& thing) -- nothing targeted, no definition yet
// Leaf: ??0CTCTargetingBase@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F58E0, 106 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x01271E74 (retail RTTI .?AVCTCTargetingBase@@), 40 slots.
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (four times).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CTARGETINGDEF_RELEASE_SIZE_BODY   // the copies of ~CDefPointer<const CTargetingDef> are size code, as 0x004D9947 and 0x004D6954
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingBase.h"

CTCTargetingBase::CTCTargetingBase(CThing& thing)
    : CTCBase(thing)
    , ScriptOverrideIgnoreEverything(false)
    , LookAtCamera(false)
{
}
