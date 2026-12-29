// CAIStateGroup_UsesSeat::SetSeat(CThingObject* seat) -- PSeat (+0x14) = CIntelligentPointer<CThingObject>(seat), through a stack temporary
// Leaf: ?SetSeat@CAIStateGroup_UsesSeat@@IAEXPAVCThingObject@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009106E0, `ret 4`.
// Identity: Ego_r.pdb / FableWin.pdb ?SetSeat@CAIStateGroup_UsesSeat@@IAEXPAVCThingObject@@@Z (protected); Ego_r CAIStateGroup_UsesSeat
//   PSeat is CIntelligentPointer<CThingObject> at +0x14 (struct_layouts_egor.tsv); the landed caller 0x0094B8B0 binds this exact spelling.
//   Was the stand-in CClass_009106e0::AssignTarget_009106e0.
// Body: the (T*) constructor of a temporary CIntelligentPointer<CThingObject> (0x00A01B10, vptr, SetPItem 0x00A01B90), the inline
//   operator= (GetPItem 0x00A01B50, SetPItem on PSeat), ~CBaseIntelligentPointer 0x00A01C10.
// Layout: engine/CAIStateGroup_UsesSeat.h (Ego_r.pdb, 0x34 bytes): PSeat at +0x14, behind the 0x14 bytes of CAIStateGroupBase.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_UsesSeat.h"

void CAIStateGroup_UsesSeat::SetSeat(CThingObject* seat)
{
    PSeat = CIntelligentPointer<CThingObject>(seat);
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
