// CThingPhysical::CThingPhysical(unsigned long type) -- physical thing: the CThing base, an empty health-over-time list, null last/original creator pointers, CanComeBetweenCameraAndObservedThing = -1
// Leaf: ??0CThingPhysical@@QAE@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005296B0, length 106 bytes (+ int3 padding). Stores vftable 0x01244E84, so this TU also
//   emits ??_7CThingPhysical@@6B@ and its deleting destructor ??_GCThingPhysical@@UAEPAXI@Z (retail 0x005297D0, slot 0; Ego_r / FableWin
//   name it ??_ECThingPhysical, VC7.1's weak alias of ??_G).
// Callees: CThing::CThing(unsigned long) @ 0x004C9030 (Ego_r + FableWin ??0CThing@@IAE@K@Z, protected), malloc @ 0x00BFEA0E (the 0x10-byte
//   list sentinel, STLport 4.6 list ctor), CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10 (x2).
// Agent BEH20 (2026-12-06, PRIORITY beh20, the CThingPhysical cascade C; T3 nf374's named binder): off the local CThing / list /
//   CThingPhysical model onto engine/CThingPhysical.h: FABLE_RETAIL_CTHINGPHYSICAL_CTOR (Ego_r ??0CThingPhysical@@QAE@K@Z, public), the new
//   add-only _OVERRIDES (the eleven CThing-slot overrides and ~CThingPhysical, so ??_7CThingPhysical gates under ruling 9) and
//   _HEALTHOVERTIMEEFFECTS (HealthOverTimeEffects typed as Ego_r's list<CThingPhysical::CHealthOverTimeHelper>); CThing.h _CLASSTYPE_CTOR
//   (the base call now binds ??0CThing@@IAE@K@Z, was the QAE alias) and the new _OPERATORDELETE (??3CThing@@KIXPAX@Z 0x004C73B0, the
//   fastcall class delete the ??_G calls). Member-init order: list (head = 0, malloc, node links to itself, head = node), the two
//   CIntelligentPointer<CThingPhysical> (base ctor + vftable 0x01244DCC), CanComeBetweenCameraAndObservedThing = -1; Scale / health /
//   the flag byte are left unset, as retail.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CThingPhysical.h"

CThingPhysical::CThingPhysical(unsigned long type)
    : CThing(type)
    , CanComeBetweenCameraAndObservedThing(-1)
{
}
