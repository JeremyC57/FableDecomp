// CAIStateGroup_TavernServer::InitStateGroup(const CWorld&, CThingAICreature&) -- cache the creature's walk speed and clear the jug/bar/table/pub/tankard pointers and the serving, bar and action point indices
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00966930, length 352 bytes (`ret 8`, an `and esp,-8` aligned frame).
// Callees: the creature's virtual slot 79 (+0x13c, a float speed for a direction vector), CBaseIntelligentPointer
//          ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10 (temporaries: CIntelligentPointer<
//          CThingObject> vtable 0x0125A858 held in edi, CIntelligentPointer<CThingBuilding> vtable 0x01244344).
// Shape: a function-scope zero C3DVector (its own slot) passed by reference; each pointer reset is `P = CIntelligentPointer<T>(0)` through
//          one 8-byte frame temporary (the aligned frame comes from the 8-byte temporaries); the three indices take one
//          `or eax,-1`.
// Layout: engine/CAIStateGroup_TavernServer.h (PJug +0x14, PBar +0x1c, PTable +0x24, PTankard +0x2c, PPub +0x34,
//          ServingActionPointIndex +0x40, BarActionPointIndex +0x68, ActionPointIndex +0x90, AverageWalkSpeed +0x98).
// Leaf: ?InitStateGroup@CAIStateGroupTavernServerMethods@@QAEXABVCWorld@@AAVCThingAICreature@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#include "fable_compiler.h"
#include "engine/CAIStateGroup_TavernServer.h"

#include "engine/C3DVector.h"
class CThing;
class CWorld;
class CThingAICreature;
#define V16(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); \
    virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); \
    virtual void n##9(); virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d(); \
    virtual void n##e(); virtual void n##f();
struct CThingCreatureSpeed {                    // the brain's creature
    V16(a) V16(b) V16(c) V16(d)
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4();
    virtual void e5(); virtual void e6(); virtual void e7(); virtual void e8(); virtual void e9();
    virtual void ea(); virtual void eb(); virtual void ec(); virtual void ed(); virtual void ee();
    virtual float GetWalkSpeed(const C3DVector& direction);   // slot 79 (+0x13c, descriptive)
};

class CBaseObject;
class CThingBuilding;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#include "engine/CIntelligentPointer.h"
// The (T*) constructor of CIntelligentPointer<CThingBuilding> (ctor 0x0050F380, expanded in place here) on the incomplete CThingBuilding:
// the header's body static_casts to CBaseObject, so the row supplies the same body (base ctor, vptr 0x01244344, SetPItem).
template<> FABLE_FORCEINLINE CIntelligentPointer<CThingBuilding>::CIntelligentPointer(CThingBuilding* pointer) { SetPItem((CBaseObject*)pointer); }
struct CIntelligentPointerObject : CBaseIntelligentPointer {   // CIntelligentPointer<CThingObject>, vtable 0x0125A858
    virtual void v00();
    FABLE_FORCEINLINE CIntelligentPointerObject(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    FABLE_FORCEINLINE CIntelligentPointerObject& operator=(const CIntelligentPointerObject& other) { CThing* item = ((CThing*)other.GetPItem()); SetPItem((CBaseObject*)item); return *this; }
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureSpeed* PCreature;             // +0x18
};

struct CAIStateGroupTavernServerMethods : CAIStateGroup_TavernServer {
    CAIBrain* Brain() const { return *(CAIBrain* const*)_pad_0x04; }
    CIntelligentPointerObject& Jug() { return *(CIntelligentPointerObject*)PJug; }
    CIntelligentPointerObject& Bar() { return *(CIntelligentPointerObject*)PBar; }
    CIntelligentPointerObject& Table() { return *(CIntelligentPointerObject*)PTable; }
    CIntelligentPointerObject& Tankard() { return *(CIntelligentPointerObject*)PTankard; }
    CIntelligentPointer<CThingBuilding>& Pub() { return *(CIntelligentPointer<CThingBuilding>*)PPub; }   // vtable 0x01244344
    void InitStateGroup(const CWorld& world, CThingAICreature& creature);
};

void CAIStateGroupTavernServerMethods::InitStateGroup(const CWorld& world, CThingAICreature& creature)
{
    C3DVector direction(0.0f, 0.0f, 0.0f);
    AverageWalkSpeed = Brain()->PCreature->GetWalkSpeed(direction);
    Jug() = CIntelligentPointerObject(0);
    Bar() = CIntelligentPointerObject(0);
    Table() = CIntelligentPointerObject(0);
    Pub() = CIntelligentPointer<CThingBuilding>(0);
    Tankard() = CIntelligentPointerObject(0);
    ServingActionPointIndex = -1;
    BarActionPointIndex = -1;
    ActionPointIndex = -1;
}