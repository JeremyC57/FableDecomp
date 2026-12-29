// CTCTavernBar::HasEmptyJugSlot(CThing& user) -- probe the bar's jug slots for a free ACTION_POINT_BARMAN_0<n> action point whose slot has no jug or an empty jug (OnBar set, Fullness 0); release the point again and report whether one exists
// Leaf: ?HasEmptyJugSlot@CTCTavernBar@@QAE_NAAVCThing@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BA8C0, 489 bytes (+ int3 padding), `ret 4`, aligned (`and esp,-8`) frame.
// Callees: CVectorMap::LowerBound 0x0040F020 (interfaces 0x2E CTCNamedUserActionPoints, 0xBB CTCTavernJug), CBaseIntelligentPointer
//   GetPItem 0x00A01B50 / dtor 0x00A01C10, ctor 0x00A01B10, SetPItem 0x00A01B90 (vtable 0x0125A858); CCharString default 0x0099E4B0, literal 0x0099EBF0, copy 0x0099EC30, dtor
//   0x0099EAE0, operator+=(const char*) 0x0099F100, operator+=(const CCharString&) 0x0099F0A0; GFIntToCharString 0x0099F830;
//   CTCNamedUserActionPoints::GetFreeNamedActionPoint 0x007FF190 (name by value), CTCTavernBar::FreeSlot 0x007BA4F0 (frees the probed point).
// Layout: CTCTavernBar Jugs vector<CIntelligentPointer<CThingObject> > +0x0c; CTCTavernJug Fullness +0x0c and OnBar +0x10 (shared headers);
//   strings 0x0126DCC0/0x0126DCD4 + "_0".
// Shape: GetEmptyJugSlot's body over function-local pos/rh/pointIndex (C3DVector and CRightHandedSet without constructors)
//   and a register slot counter; on success the claimed point is handed straight back through FreeSlot.
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS
class CTCBase;
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#include "stlport/fable_containers.h"
#include "engine/CThingObject.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCNamedUserActionPoints.h"
#include "engine/CTCTavernJug.h"
CCharString __fastcall GFIntToCharString(long value);   // 0x0099F830

// Local: with engine/CTCTavernBar.h the expanded GetJug leaves a copy under the name of the strong home 0x007B9F60.
class CTCTavernBar : public CTCBase {
public:
    std::vector<CIntelligentPointer<CThingObject> > Jugs;                   // +0x0c
    FABLE_FORCEINLINE CIntelligentPointer<CThingObject> GetJug(long index) const
    {
        if ((unsigned long)index >= Jugs.size())
            return CIntelligentPointer<CThingObject>((CThingObject*)0);
        return Jugs[index];
    }
    void FreeSlot(long index);                                              // 0x007BA4F0
    bool HasEmptyJugSlot(CThing& user);
};

bool CTCTavernBar::HasEmptyJugSlot(CThing& user)
{
    CTCNamedUserActionPoints* points;
    if (ParentThing->HasTC(TCI_NAMED_USER_ACTION_POINTS))
        points = ((CTCNamedUserActionPoints*)&ParentThing->GetTC(TCI_NAMED_USER_ACTION_POINTS));
    C3DVector pos;
    CRightHandedSet rh;
    long pointIndex;
    for (long slot = 0; (unsigned long)slot < Jugs.size(); ++slot) {
        CIntelligentPointer<CThingObject> jug = GetJug(slot);
        if (jug.GetPItem()) {
            CThingObject* item = jug.Get();
            if (!item->HasTC(TCI_TAVERN_JUG))
                continue;
            CTCTavernJug* tc = ((CTCTavernJug*)&item->GetTC(TCI_TAVERN_JUG));
            if (!tc->OnBar || tc->Fullness)
                continue;
        }
        CCharString unused;
        CCharString name("ACTION_POINT_BARMAN");
        name += "_0";
        name += GFIntToCharString(slot + 1);
        if (points->GetFreeNamedActionPoint(user, pos, rh, name, pointIndex, 0, true)) {
            FreeSlot(pointIndex);
            return true;
        }
    }
    return false;
}