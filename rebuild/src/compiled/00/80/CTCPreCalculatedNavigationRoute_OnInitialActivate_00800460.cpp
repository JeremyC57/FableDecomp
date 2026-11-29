// CTCPreCalculatedNavigationRoute::OnInitialActivate() -- when a target UID was saved, resolve it to the thing and point PThingToCalculateRouteTo at it
// Leaf: OnInitialActivate
// Retail: Fable.exe (TLC, VC7.1) @ 0x00800460, 97 bytes. CTCPreCalculatedNavigationRoute vtable 0x01242444 slot 6 (OnInitialActivate).
// Callees: CTCBase::GetThingManager @ 0x00686AE0, CThingManager::GetThingByUID(unsigned __int64) @ 0x0051ED80 (catalog
//   "CStopWatch::GetTicks" in older rows), CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 / GetPItem 0x00A01B50 /
//   dtor 0x00A01C10; the temporary's vtable 0x01237F1C is CIntelligentPointer<CThing const>.
// Layout: PDB CTCPreCalculatedNavigationRoute: PThingToCalculateRouteTo +0x0c, ThingToCalculateRouteToUID +0x18 (ulong64), Route +0x20.
// Shape: `if (uid)` on the 64-bit value (`or edx,ecx ; je`); `P = CIntelligentPointer<const CThing>(GetThingManager()->
//   GetThingByUID(uid))` -- the UID pushes precede the manager call, the temporary is built in the frame, assigned through the
//   inline operator= (SetPItem(GetPItem())) and destroyed.
class CThing;
class CBaseObject;
struct CBaseIntelligentPointer {                // 8 bytes: vptr + the pointed-to item
    CBaseObject* m_pItem;                       // +4 (after the vptr)
    CBaseIntelligentPointer();                  // 0x00A01B10
    virtual ~CBaseIntelligentPointer();         // 0x00A01C10
    CBaseObject* GetPItem() const;              // 0x00A01B50
    void SetPItem(CBaseObject* item);           // 0x00A01B90
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); return *this; }
};
class CThingManager { public:
    CThing* GetPThingWithUID(unsigned __int64 uid);   // 0x0051ED80; NF296: PDB name, was GetThingByUID
};
// NF486 class port (2026-11-29, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCPreCalculatedNavigationRoute stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCPreCalculatedNavigationRoute : public CTCBase { public:
    CIntelligentPointer<const CThing> PThingToCalculateRouteTo;   // +0x0c
    unsigned __int64 ThingToCalculateRouteToUID;// +0x18
    void OnInitialActivate();
};

void CTCPreCalculatedNavigationRoute::OnInitialActivate()
{
    if (ThingToCalculateRouteToUID)
        PThingToCalculateRouteTo = CIntelligentPointer<const CThing>(GetThingManager().GetPThingWithUID(ThingToCalculateRouteToUID));
}