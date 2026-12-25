// CAIStateGroup_StayNearSchool::Update() -- during school hours, keep walking back to within 15 units of the (alive)
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// school while the kid's village school is open; terminate when any of that stops holding.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00916910, length 300 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the +0x170 school pointer), IsInSchoolHours @ 0x00916790,
// CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x23 = CTCVillager; the bitset test's bool materialised
// to a frame byte), GFGetPVillageInterface @ 0x007EE540 (x2), CTCVillage::IsSchoolTime @ 0x00658A35,
// AIAction_MoveToThingProximity @ 0x0097E380 (by-value CIntelligentPointer<const CThing> built in its slot, vtable
// 0x01237F1C), Terminate @ 0x008FCF40.
// Shape: `do { if (!valid) { Terminate(); return; } r = Move(...); } while (r == 4);` (the exits tail-merge with the
// outer Terminate); the move target is a named pointer read before the argument pushes.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
class CTCBase;
class CWorld;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound (this TU's copy) -- the inlined
// GetInterface<T>() shape of the landed AI bodies (hit path: lookup result; miss path: the never-written slot).
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class C3DVector;
#define FABLE_RETAIL_CDEFPOINTER
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CDefPointer.h"

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

struct CIntelligentPointerThing : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>
    virtual void v00();
    CIntelligentPointerThing(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CIntelligentPointerThing& operator=(const CIntelligentPointerThing& other) { SetPItem((CBaseObject*)(((CThing*)other.GetPItem()))); return *this; }
};

// IS_THING_ALIVE(ptr): the pointer is set and the thing's dead bit (+0x91 bit 0) is clear (inlined).
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThing*)p.GetPItem())->IsDead()))
            return true;
    }
    return false;
}

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

long __fastcall GFGetCurrentFrame();            // 0x0049D870
unsigned long __fastcall GFROR13(unsigned long value);   // 0x00497890

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();               // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Cleanup();                     // slot 9  (+0x24)
    virtual void OnReplace();                   // slot 10 (+0x28)
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    virtual void Update();                      // slot 12 (+0x30)
    virtual void v13();
    virtual long GetTimeToInitiate();           // slot 14 (+0x38)
    virtual void v15(); virtual void v16(); virtual void v17();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    unsigned long* GetPWorldSeed();             // 0x008FCFD0
    // the landed GetRandomObject random step: seed = ror13(seed*0x24A1 + 0x24DF), r = seed % range
    unsigned long Random(unsigned long range)
    {
        unsigned long* seed = GetPWorldSeed();
        unsigned long next = *seed * 0x24A1U + 0x24DFU;
        *seed = next;
        unsigned long rotated = GFROR13(next);
        *seed = rotated;
        return rotated % range;
    }
public:
    void Terminate();   // 0x008FCF40
};

// vtable padding helpers: V4/V16 declare 4/16 placeholder virtual slots
#define V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
class C2DVector { public:
    float x, y;
    float GetLengthSquared() const { return x * x + y * y; }
};
struct CRefCounted {                            // reference count base at +4 of a def
    long Count;
    void DecRef() { --Count; }
    long GetRefCount() const { return Count; }
};
class CMaterialDef { public:
    virtual void v00();
    virtual void Destroy();                     // slot 1 (+0x04)
    CRefCounted Ref;                            // +0x04
    unsigned char _pad08[0x3c - 0x08];
    unsigned long Flags;                        // +0x3c (bit 2: a school building)
    FABLE_FORCEINLINE void ReleaseTemporary() { Ref.DecRef(); if (Ref.GetRefCount() == 0) Destroy(); }
};
struct CThingPos : CThing {
};
// Name fix (agentNF26, 2026-11-12): CTCVillage::IsSchoolTime 0x00658A35 is ?IsSchoolTime@CTCVillage@@QBE_NXZ (Ego_r.pdb + FableWin.pdb; body
//   IsTimeBetween over CVillageDef SchoolStartTimes +0x54 / SchoolDuration +0x60); was IsCookTime on a CTCVillageS stand-in; now the shared
//   engine/CTCVillage.h (flattened view, SCHOOLSTORYTIME opt-in).
struct CTCVillager;
#define FABLE_RETAIL_CTCVILLAGE_SCHOOLSTORYTIME      // hdr overlay (agentNF26): flattened engine/CTCVillage.h declares IsSchoolTime const
#include "engine/CTCVillage.h"
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)
struct CThingSchoolKid : CThing {
    unsigned char _pad94[0x170 - 0x94];
    CBaseIntelligentPointer PSchool;            // +0x170 CIntelligentPointer<CThingBuilding>
};
// the kid is within 20 units (XY) of the school: the delta kept on the FPU, squared length against 400
FABLE_FORCEINLINE bool IsNearSchool(CThingBuilding* school, CThingPos* kid)
{
    const C3DVector& schoolPos = school->GetPos();
    const C3DVector& kidPos = kid->GetPos();
    C2DVector delta;
    delta.x = kidPos.x - schoolPos.x;
    delta.y = kidPos.y - schoolPos.y;
    return delta.GetLengthSquared() < 400.0f;
}
struct CAIStateGroup_StayNearSchool : CAIStateGroupBase {
    CThingSchoolKid* GetCreature() const { return (CThingSchoolKid*)PBrain->PCreature; }
    bool IsInSchoolHours();                     // 0x00916790
    bool IsRunnable();
    virtual void Update();
};
struct CIntelligentPointerConstThing : CBaseIntelligentPointer {     // CIntelligentPointer<const CThing>
    virtual void v00();
    CIntelligentPointerConstThing(const CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)((CThing*)item)); }
};
struct CAIStateGroup_StayNearSchoolU : CAIStateGroup_StayNearSchool {
    long AIAction_MoveToThingProximity(long repeat, CIntelligentPointerConstThing target, float distance, bool* reached,
        long movement, bool a, bool b, bool c, bool d, float speed);         // 0x0097E380
};

void CAIStateGroup_StayNearSchool::Update()
{
    CAIStateGroup_StayNearSchoolU* self = (CAIStateGroup_StayNearSchoolU*)this;
    CThing* school = ((CThing*)GetCreature()->PSchool.GetPItem());
    if (school && !(school->IsDead()) && IsInSchoolHours()) {
        long result;
        do {
            CThing* current = ((CThing*)GetCreature()->PSchool.GetPItem());
            CTCVillager* villager;
            if (!current || (current->IsDead()) || !GetCreature()->GetInterfaceT(&villager, 0x23)
                    || !((CTCVillageMember*)villager)->GetPVillage()
                    || !((CTCVillageMember*)villager)->GetPVillage()->IsSchoolTime()) {
                self->Terminate();
                return;
            }
            CThing* target = ((CThing*)GetCreature()->PSchool.GetPItem());
            bool reached;
            result = self->AIAction_MoveToThingProximity(2, target, 15.0f, &reached, 3, true, false, true, true, 0.0f);
        } while (result == 4);
        return;
    }
    self->Terminate();
}