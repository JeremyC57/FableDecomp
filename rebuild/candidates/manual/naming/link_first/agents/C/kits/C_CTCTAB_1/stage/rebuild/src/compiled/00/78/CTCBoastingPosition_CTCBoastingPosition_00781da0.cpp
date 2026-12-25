// CTCBoastingPosition::CTCBoastingPosition(CThing& owner) -- CTCBase(owner), this class's vtable, the podium pointer at +0xc, three cleared flags, the particle-effect pointer at +0x2e
// Leaf: ??0CTCBoastingPosition@@QAE@AAVCThing@@@Z
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCBoastingPosition@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCBoastingPosition@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//
// Retail 0x00781DA0, 70 bytes (`ret 4`). Callees: CTCBase::CTCBase(CThing*) @ 0x00686800 (the chunk
// label "CEngineSubPrimitive2DClockSprite" is propagated; the landed 0x00686800 source is CTCBase),
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (twice). Vtables: 0x0126B24C =
// CTCBoastingPosition (rtti-vtables.tsv), 0x01238C6C = CIntelligentPointer<CThing>.
// Shape: the derived vtable store sits right after the base constructor (MSVC sets the vptr before
// member initialisation), then the members in declaration order: PBoastingPodium (+0x0c, an
// inline CIntelligentPointer<CThing> constructor = out-of-line base ctor + its own vtable store),
// the three bool flags PositionActivated (+0x20), BoastOn (+0x2c), HeroInsideRadius (+0x2d)
// sharing one `xor al,al`, then PParticleEffect at the UNALIGNED +0x2e (the PDB layout of this
// thing-component hierarchy is byte packed, as the engine header and the landed
// CTCTargetedCountedComponent model declare). OrbPosition/BoastIndex/Cost are left uninitialised.
// The engine header (engine/CTCBoastingPosition.h) flattens the base and declares the pointer
// members as opaque byte arrays, so this source models the class locally with the header's
// member names and offsets.

#define FABLE_RETAIL_CTCBASE
class CThing;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;

#pragma pack(push, 1)

class CTCBoastingPosition : public CTCBase                // vtable 0x0126B24C
{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCBoastingPosition();   // 0x00781DF0, called by the deleting destructor 0x00782700
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
public:
    CIntelligentPointer<CThing> PBoastingPodium;    // +0x0c
    C3DVector     OrbPosition;                      // +0x14
    bool          PositionActivated;                // +0x20
    unsigned char _pad_0x21[0x3];                   // +0x21
    long          BoastIndex;                       // +0x24
    long          Cost;                             // +0x28
    bool          BoastOn;                          // +0x2c
    bool          HeroInsideRadius;                 // +0x2d
    CIntelligentPointer<CThing> PParticleEffect;    // +0x2e (unaligned: byte-packed hierarchy)
    unsigned char _pad_0x36[0x2];                   // +0x36

    CTCBoastingPosition(CThing& owner);
};
#pragma pack(pop)

CTCBoastingPosition::CTCBoastingPosition(CThing& owner)
    : CTCBase(owner)
    , PositionActivated(false)
    , BoastOn(false)
    , HeroInsideRadius(false)
{
}