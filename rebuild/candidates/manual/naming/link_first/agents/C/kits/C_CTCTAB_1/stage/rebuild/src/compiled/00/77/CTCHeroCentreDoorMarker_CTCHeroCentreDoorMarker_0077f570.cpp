// CTCHeroCentreDoorMarker::CTCHeroCentreDoorMarker(CThing&) -- CTCBase(thing), the door-marker vtable, radius 1.0, door type 0, hero-inside flag set, and the two intelligent pointers (PParticle +0x15, PHeroCentre +0x1d)
// Leaf: ??0CTCHeroCentreDoorMarker@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCHeroCentreDoorMarker@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077F570, length 77 bytes (+ int3 padding). Manifest label "CTCHero::CTCHero" is
// propagated; vtable 0x0126B044 = CTCHeroCentreDoorMarker (rtti-vtables.tsv).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (twice, each
// followed by the CIntelligentPointer<CThing> vtable 0x01238C6C).
// Shape: Ego_r.pdb layout (0x28 bytes): Radius +0xc, DoorType +0x10, HeroInsideRadius +0x14, PParticle +0x15 and PHeroCentre
// +0x1d (UNALIGNED 8-byte intelligent pointers: pack(1) on the pointer classes). The scalars are immediate stores
// (0x3F800000, 0, 1) scheduled after the vtable store and before the first pointer constructor.
// Local model: no engine header exists for CTCHeroCentreDoorMarker; engine/CTCBase.h is a flattened POD (vptr as a data [superseded 2026-11-16: the header's FABLE_RETAIL_CTCBASE branch is polymorphic; see the Ported note]
// member), so the polymorphic CTCBase is modelled locally.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;

#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma pack(pop)

enum EHeroCentreDoorType { HERO_CENTRE_DOOR_TYPE_0 };

struct CTCHeroCentreDoorMarker : CTCBase {   // vtable 0x0126B044
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCHeroCentreDoorMarker();   // 0x0077F5C0, called by the deleting destructor 0x0077FED0
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    float Radius;                                           // +0x0c
    EHeroCentreDoorType DoorType;                           // +0x10
    bool HeroInsideRadius;                                  // +0x14
    CIntelligentPointer<CThing> PParticle;                          // +0x15
    CIntelligentPointer<CThing> PHeroCentre;                        // +0x1d
    CTCHeroCentreDoorMarker(CThing& thing);
};

CTCHeroCentreDoorMarker::CTCHeroCentreDoorMarker(CThing& thing)
    : CTCBase(thing), Radius(1.0f), DoorType(HERO_CENTRE_DOOR_TYPE_0), HeroInsideRadius(true)
{
}