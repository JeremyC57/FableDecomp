// CAIStateGroup_Clean::IsRunnable() -- runnable when there is a building whose sim definition is cleanable (flag 0x20 clear), which has physics, and whose bounding centre lies inside it
// Leaf: ?IsRunnable@CAIStateGroup_Clean@@MAE_NXZ
// Respell (agent BEH12, NAME_FIXES_QUEUE PRIORITY beh11; R522-7 rename: access only): Ego_r.pdb + FableWin.pdb ?IsRunnable@CAIStateGroup_Clean@@MAE_NXZ
//   (protected virtual; retail vftable 0x01289A4C slot 11 of CAIStateGroup_Clean, the slot engine/CAIStateGroup_Clean.h declares). Only the access label
//   of the row-local model's IsRunnable changed; the row-local model is unchanged debt (its port onto engine/CAIStateGroup_Clean.h is follow-up).
// NF535 (2026-11-30; F533-5, R518-2 / R520-3): the callee GetBoundingInfo 0x006AF640 respelled from the unrecorded pointer stand-in
//   ?GetBoundingInfo@CTCPhysicsBase@@QAEXPAVC3DVector@@PAM@Z to its agree_pdb self (const, references), as engine/CTCPhysicsBase.h declares it.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00917A10, length 184 bytes (+ int3 padding).
// Callees: own virtual slot 14 (+0x38, the building), CThingBuilding::PeekPSimDefinition @ 0x0082D2D0 (landed; CDefPointer
// <CSimBuildingDef> by value), CTCPhysicsBase::GetBoundingInfo(C3DVector&, float&) const @ 0x006AF640, CThingBuilding::IsPointInside
// @ 0x0082D000.
// Shape: the def CDefPointer local is released inline on every exit (null test, then the def's inline
// ReleaseTemporary() through the ref-count base at +4 in the `if (--Count == 0) Destroy()` form: `add eax,4 ; dec ;
// mov [eax],esi ; test ; jne ; call [vtbl+4]` -- the decremented count is stored before the test; a DecRef() +
// GetRefCount() pair sinks the store below it); the inside test result is held in bl across that release.
#include "engine/C3DVector.h"

class CTCPhysicsBase
{ public:
    void GetBoundingInfo(C3DVector& centre, float& radius) const;    // 0x006AF640 Ego_r / FableWin ?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z (NF535)
};

struct CRefCounted                                  // reference count base at +4 of a def
{
    long Count;
    void DecRef() { --Count; }
    long GetRefCount() const { return Count; }
};

class CSimBuildingDef
{ public:
    virtual void v00();
    virtual void Destroy();                         // slot 1 (+0x04)
    CRefCounted Ref;                                // +0x04
    unsigned char _pad08[0x3c - 0x08];
    unsigned long Flags;                            // +0x3c (bit 5: not cleanable)
    void ReleaseTemporary() { if (--Ref.Count == 0) Destroy(); }
};

template <class T>
class CDefPointer
{ public:
    T* Object;
    ~CDefPointer() { if (Object) Object->ReleaseTemporary(); }
    T* operator->() const { return Object; }
};

class CThingBuilding
{ public:
    unsigned char _pad00[0x60];
    CTCPhysicsBase* Physics;                        // +0x60
    bool IsPointInside(const C3DVector& point) const;     // 0x0082D000
    CDefPointer<CSimBuildingDef> PeekPSimDefinition();      // 0x0082D2D0 (by value, hidden pointer)
};

struct CAIStateGroup_Clean
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
protected:
    virtual bool IsRunnable();                      // slot 11 (+0x2c)
public:
    virtual void v12();
    virtual void OnActivate();                      // slot 13 (+0x34)
    virtual CThingBuilding* GetBuilding();          // slot 14 (+0x38)
    unsigned char _pad04[0x20 - 0x04];
    float FloorHeight;                              // +0x20
    bool Activated;                                 // +0x24
};

bool CAIStateGroup_Clean::IsRunnable()
{
    if (!GetBuilding())
        return false;
    CDefPointer<CSimBuildingDef> def = GetBuilding()->PeekPSimDefinition();
    if (def.Object && (def->Flags & 0x20))
        return false;
    if (!GetBuilding()->Physics)
        return false;
    float radius;
    C3DVector pos;
    CThingBuilding* building = GetBuilding();
    building->Physics->GetBoundingInfo(pos, radius);
    return GetBuilding()->IsPointInside(pos);
}