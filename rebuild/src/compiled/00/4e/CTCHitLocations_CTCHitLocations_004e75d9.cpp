#pragma optimize("s", on)
// CTCHitLocations::CTCHitLocations(CThing* parent) -- CTCBase(parent), own vtable, an empty hit-location vector, no default hit location or definition, a zero bounding sphere not yet cached
// Leaf: ??0CTCHitLocations@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCHitLocations@@QAE@AAVCThing@@@Z).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E75D9, length 64 bytes.
// Callee: CTCBase::CTCBase(CThing&) 0x00686800 (manifest label "CEngineSubPrimitive2DClockSprite" is
//         propagated; the body stores ParentThing +4, the two flag bytes +8/+9 and the CTCBase vtable).
// Vtable 0x012434E4 (RTTI: CTCHitLocations). PDB CTCHitLocations (56 bytes) with the retail 12-byte
// std::vector: HitLocations +0x0c, PDefaultHitLocation +0x18, PDef (CDefPointer) +0x1c,
// BoundingSphereOffsetFromPos (C3DVector) +0x20, BoundingSphereRadius +0x2c, CachedBoundingSphere +0x30.
// Shape: a size-optimised TU (odd address, `push dword ptr [esp+8]` pass-through): every float zero is
// an x87 `fldz ; fstp` pair, the integer zeros and the bool share eax; the vtable store precedes all
// member stores because the vector, the def pointer and the vector3 are member objects with inline
// constructors.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CCharString; enum ETCInterfaceType;
class CThing;
struct CHitLocation;
class CHitLocationsDef;

struct CHitLocationVector {                    // retail std::vector<pair<CHitLocation, long> >: three words
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
    CHitLocationVector() : m_pFirst(0), m_pLast(0), m_pEnd(0) { }
};

struct CHitLocationsDefPointer {               // CDefPointer<const CHitLocationsDef>
    const CHitLocationsDef* Object;
    CHitLocationsDefPointer() : Object(0) { }
};

#include "engine/C3DVector.h"

class CTCHitLocations : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
 public:             // vtable 0x012434E4
    CHitLocationVector      HitLocations;                  // +0x0c
    CHitLocation*           PDefaultHitLocation;           // +0x18
    CHitLocationsDefPointer PDef;                          // +0x1c
    C3DVector               BoundingSphereOffsetFromPos;   // +0x20
    float                   BoundingSphereRadius;          // +0x2c
    bool                    CachedBoundingSphere;          // +0x30
    CTCHitLocations(CThing& parent);
    public: virtual ~CTCHitLocations();   // its own function in retail
};

CTCHitLocations::CTCHitLocations(CThing& parent)
    : CTCBase(parent),
      PDefaultHitLocation(0),
      BoundingSphereOffsetFromPos(0.0f, 0.0f, 0.0f),
      BoundingSphereRadius(0.0f),
      CachedBoundingSphere(false)
{
}