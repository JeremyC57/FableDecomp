// CAIStateGroup_TavernServer::IsRunnable() -- runnable while carrying a jug; otherwise, for a village member with a live pub (adopted from the creature's workplace when unset), a live bar (or one found), a serving point (or one found) and a jug: free the old points and drop the jug pointer
// Leaf: ?IsRunnable@CAIStateGroup_TavernServer@@MAE_NXZ
// Identity (P4A_E3C): self ?IsRunnable@CAIStateGroup_TavernServer@@MAE_NXZ (protected virtual), slot 11 of CAIStateGroup_TavernServer's
//   vftable 0x0128CD14, in the Ego_r.pdb and FableWin.pdb name sets; declared by the retail branch of engine/CAIStateGroup_TavernServer.h
//   (FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER, with _METHODS / _GETBAR / TAVERN_SERVER_REPLACE_PASS32 for the six callees, the same spellings
//   as the flat _FLAT_METHODS block). Was the row-local ?IsRunnable@CAIStateGroupTavernServerMethods@@QAE_NXZ; the members are read through
//   the row's pointer views as before (no callee spelling changes), the brain at +0x04 by offset.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90). Spellings unified: 0078b2a0: ?IS_THING_ALIVE_Pointer_0078b2a0@@YI_NABUCBaseIntelligentPointer@@@Z -> ?IS_THING_ALIVE_Pointer_0078b2a0@@YI_NABVCBaseIntelligentPointer@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00967650, length 336 bytes (+ int3 padding).
// Callees: IsCarryingJug @ 0x00966CF0, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x23 =
//          CTCVillageMember, bit 3 of +0x24 tested as a byte), CTCVillageMember::GetPVillage @ 0x007EE540,
//          CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor (temporary vtable 0x01244344; the creature's workplace
//          pointer at +0x170), IS_THING_ALIVE<CIntelligentPointer<...>> @ 0x0078B2A0 (__fastcall, PBar), GetBar
//          @ 0x00966AF0, GetServingPoint @ 0x00966DA0, FreeServingPoint @ 0x009670A0 / FreeBarPoint @ 0x00967110 (manifest
//          labels name CAIStateGroup_TavernKeeper, propagated), GetJug @ 0x00967180, CIntelligentPointer(CThing*)
//          @ 0x0065E133 and operator= @ 0x007B82C0 (out of line).
// Shape: masked HasTC + entry pick; the pub is adopted through a frame temporary with the named-item operator=; the
//          final jug reset is an implicit conversion from 0 into the out-of-line operator=.
// Layout: engine/CAIStateGroup_TavernServer.h (PJug +0x14, PBar +0x1c, PPub +0x34, ServingActionPointIndex +0x40);
//          PBrain is the first dword of the flattened base at +0x04.
#include "fable_compiler.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_METHODS
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_GETBAR
#define FABLE_RETAIL_TAVERN_SERVER_REPLACE_PASS32
#include "engine/C3DVector.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroup_TavernServer.h"

class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/CIntelligentPointer.h"

class CTCVillage;
class CTCVillageMember { public:                       // interface 0x23
    CTCVillage* GetPVillage() const;              // 0x007EE540
};

class CBaseObject;
struct CIntelligentPointerThing : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01244344
    virtual void v00();
    FABLE_FORCEINLINE CIntelligentPointerThing(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    FABLE_FORCEINLINE CIntelligentPointerThing& operator=(const CIntelligentPointerThing& other) { CThing* item = ((CThing*)other.GetPItem()); SetPItem((CBaseObject*)item); return *this; }
};
namespace N_0065e133 { namespace N_007b82c0 { struct CIntelligentPointerConstThing : CBaseIntelligentPointer {   // CIntelligentPointer<const CThing>
    CIntelligentPointerConstThing(CThing* item);    // 0x0065E133
    CIntelligentPointerConstThing& operator=(const CIntelligentPointerConstThing& other);   // 0x007B82C0
}; } using N_007b82c0::CIntelligentPointerConstThing; } using N_0065e133::CIntelligentPointerConstThing;
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CIntelligentPointerThing& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}
class CThingObject;
template<class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // IS_THING_ALIVE<CIntelligentPointer<CThingObject> > 0x0078B2A0 (FableWin 0x01DE6D80)

class CThingAICreature { public:
    unsigned char _pad[0x170];
    CBaseIntelligentPointer PWorkplace;         // +0x170 (descriptive)
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

static FABLE_FORCEINLINE CThing* GetCreature(const CAIStateGroup_TavernServer* group) { return (*(CAIBrain* const*)((const char*)group + 0x04))->PCreature; }
bool CAIStateGroup_TavernServer::IsRunnable()
{
    if (IsCarryingJug())
        return true;
    CTCVillageMember* member;
    if (GetCreature(this)->GetTC(TCI_VILLAGE_MEMBER, &member)) {
        CTCVillage* village = member->GetPVillage();
        if (!((CThing*)(*(CIntelligentPointerThing*)&PPub).GetPItem()))
            (*(CIntelligentPointerThing*)&PPub) = CIntelligentPointerThing(((CThing*)((CThingAICreature*)GetCreature(this))->PWorkplace.GetPItem()));
        if (IS_THING_ALIVE((*(CIntelligentPointerThing*)&PPub)) && village
            && (IS_THING_ALIVE<CIntelligentPointer<CThingObject> >((*(CIntelligentPointer<CThingObject>*)&PBar)) || GetBar())
            && (ServingActionPointIndex != -1 || GetServingPoint())) {
            FreeServingPoint();
            if (GetJug()) {
                FreeBarPoint();
                (*(CIntelligentPointerConstThing*)&PJug) = (CThing*)0;
                return true;
            }
        }
    }
    return false;
}