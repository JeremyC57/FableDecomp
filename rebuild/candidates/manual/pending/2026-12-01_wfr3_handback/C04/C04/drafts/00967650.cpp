// CAIStateGroup_TavernServer::IsRunnable() -- runnable while carrying a jug; otherwise, for a village member with a live pub (adopted from the creature's workplace when unset), a live bar (or one found), a serving point (or one found) and a jug: free the old points and drop the jug pointer
// Leaf: ?IsRunnable@CAIStateGroupTavernServerMethods@@QAE_NXZ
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
// wfr3 C04 (u12, 2026-12-01): the jug pointer's stand-in N_0065e133::N_007b82c0::CIntelligentPointerConstThing(CThing*) / operator= replaced
//   by engine/CIntelligentPointer.h's CIntelligentPointer<CThingObject> with its out-of-line (T*) ctor and operator= (opt-ins
//   declaration-only explicit specializations for that instantiation); the pub pointer's row-local CIntelligentPointerThing model
//   also gives way to the header's CIntelligentPointer<CThing> (FORCEINLINE_CTOR / ASSIGN / ASSIGN_FORCEINLINE): Ego_r.pdb ??0?$CIntelligentPointer@VCThingObject@@@@QAE@PAVCThingObject@@@Z
//   (the landed 0x0065E133 self) and ??4?$CIntelligentPointer@VCThingObject@@@@QAEAAV0@ABV0@@Z (0x007B82C0's PDB spelling, which
//   0x008D5300 already binds); PJug is the CIntelligentPointer<CThingObject> of CAIStateGroup_TavernServer (Ego_r.pdb).
// Layout: engine/CAIStateGroup_TavernServer.h (PJug +0x14, PBar +0x1c, PPub +0x34, ServingActionPointIndex +0x40);
//          PBrain is the first dword of the flattened base at +0x04.
#include "fable_compiler.h"
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_FLAT_METHODS   // NF285: the six callees as the PDB members of the real class (was declared on the Methods stand-in)
#include "engine/CAIStateGroup_TavernServer.h"

class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR   // wfr3 C04 u12: the pub temporary's (T*) ctor expanded in place
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN             // wfr3 C04 u12: the GetPItem / SetPItem assignment
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE // wfr3 C04 u12: expanded in place for the pub
#include "engine/CIntelligentPointer.h"

class CTCVillage;
class CTCVillageMember { public:                       // interface 0x23
    CTCVillage* GetPVillage() const;              // 0x007EE540
};

class CBaseObject;
class CThingObject;
// wfr3 C04 u12: the jug's CIntelligentPointer<CThingObject> (T*) ctor 0x0065E133 and operator= 0x007B82C0 are called out of line in
// retail: declaration-only explicit specializations keep them out of line for that instantiation only (the pub's CThing one expands).
template<> CIntelligentPointer<CThingObject>::CIntelligentPointer(CThingObject* pointer);                                   // 0x0065E133
template<> CIntelligentPointer<CThingObject>& CIntelligentPointer<CThingObject>::operator=(const CIntelligentPointer<CThingObject>& other);   // 0x007B82C0
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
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

struct CAIStateGroupTavernServerMethods : CAIStateGroup_TavernServer {
    CAIBrain* Brain() const { return *(CAIBrain* const*)_pad_0x04; }
    CThing* GetCreature() const { return Brain()->PCreature; }
    CIntelligentPointer<CThingObject>& Jug() { return *(CIntelligentPointer<CThingObject>*)PJug; }
    CIntelligentPointer<CThingObject>& Bar() { return *(CIntelligentPointer<CThingObject>*)PBar; }
    CIntelligentPointer<CThing>& Pub() { return *(CIntelligentPointer<CThing>*)PPub; }
    bool IsRunnable();
};

bool CAIStateGroupTavernServerMethods::IsRunnable()
{
    if (IsCarryingJug())
        return true;
    CTCVillageMember* member;
    if (GetCreature()->GetTC(TCI_VILLAGE_MEMBER, &member)) {
        CTCVillage* village = member->GetPVillage();
        if (!((CThing*)Pub().GetPItem()))
            Pub() = CIntelligentPointer<CThing>(((CThing*)((CThingAICreature*)GetCreature())->PWorkplace.GetPItem()));
        if (IS_THING_ALIVE(Pub()) && village
            && (IS_THING_ALIVE<CIntelligentPointer<CThingObject> >(Bar()) || GetBar())
            && (ServingActionPointIndex != -1 || GetServingPoint())) {
            FreeServingPoint();
            if (GetJug()) {
                FreeBarPoint();
                Jug() = (CThingObject*)0;
                return true;
            }
        }
    }
    return false;
}