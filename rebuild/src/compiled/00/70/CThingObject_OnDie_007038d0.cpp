// CThingObject::OnDie() -- vtable slot 11: when the object def names an on-death object, create it at this object's position and give it a small random spin, then run CThingPhysical::OnDie
// Leaf: ?OnDie@CThingObject@@MAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007038D0, length 199 bytes, `ret`; slot 11 of vtable 0x01264DCC =
//   CThingObject (rtti-vtables.tsv); CThingPhysical::OnDie is slot 11 of 0x01244E84 (0x006A4CF0).
// Callees: the game random seed getter @ 0x004C7AE0 (`[[0x013B8A1C]+0x2C]`; manifest "CViewBase::GetDisplayEngine" is a
//   byte twin), GFFloatRandom(float range, unsigned long* seed) @ 0x004978A0 (`__fastcall`: the float on the stack, the
//   seed in ecx), CThing::GetPosition @ 0x006A4D00, CThingObject::Create @ 0x00703210 (static `__fastcall`, Ego_r/FableWin
//   spelling), the created object's spin setter @ 0x006A4DC0 (`const C3DVector*`; the
//   manifest's _Cons_val label is propagated, name unproven), CThingPhysical::OnDie @ 0x006A4CF0,
//   CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0.
// Float pool: 0x0122EE58 = 0.1f, 0x012305A0 = 0.2f; the random ranges 0.2f / 0.3f are pushed as immediates; literal
//   0x0122D70E = "".
// Layout: retail CThingObject PDef +0xd0; retail CThingObjectDef OnDeathObject +0x8c (PDB +0x90).
// Shape: the spin is a frame C3DVector filled component by component (X, Y, Z in order); the "" script name is an
//   implicit conversion temporary built before the other arguments; the base OnDie is a qualified call at the end.
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);           // 0x0099EBF0
    ~CCharString();                                            // 0x0099EAE0
};
float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0

class CRightHandedSet;

class CThingObjectDef { public:
    unsigned char _pad00[0x8c];
    long OnDeathObject;                         // +0x8c
};

class CThing {
public:
    virtual void _v00(); virtual void _v01(); virtual void _v02(); virtual void _v03(); virtual void _v04(); virtual void _v05();
    virtual void _v06(); virtual void _v07(); virtual void _v08(); virtual void _v09(); virtual void _v10();
protected:
    virtual void OnDie();                       // slot 11: ?OnDie@CThing@@MAEXXZ (both PDBs)
    // NF155 (q4259): Ego_r.pdb / FableWin.pdb ?GetPWorldSeed@CThing@@IBEPAKXZ (protected const, out of line at 0x004C7AE0, engine/CThing.h);
    // was the stand-in GetRandomSeed_004c7ae0.
    unsigned long* GetPWorldSeed() const;       // 0x004C7AE0
};

class CThingPhysical : public CThing {
public:
    void ApplyAcceleration(const C3DVector& acceleration);   // 0x006A4DC0 (CX1: Ego_r.pdb / FableWin.pdb ?ApplyAcceleration@CThingPhysical@@QAEXABVC3DVector@@@Z)
    const C3DVector& PeekPos() const;    // 0x006A4D00
protected:
    virtual void OnDie();                       // 0x006A4CF0 (slot 11): ?OnDie@CThingPhysical@@MAEXXZ (both PDBs)
};

class CThingObject : public CThingPhysical {
public:
    unsigned char _pad04[0xcc];                 // +0x04 (the vptr takes +0x00)
    const CThingObjectDef* PDef;                // +0xd0 CDefPointer<CThingObjectDef const>::Object
protected:
    virtual void OnDie();                       // rtti-vtables CThingObject slot 11; ?OnDie@CThingObject@@MAEXXZ (both PDBs)
public:
    static CThingObject* __fastcall Create(long defIndex, const C3DVector& position, long player, const CRightHandedSet* orientation,
                                           unsigned long flags, const CCharString& name);   // 0x00703210 (Ego_r/FableWin ?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z)
};

void CThingObject::OnDie()
{
    const CThingObjectDef* def = PDef;
    if (def->OnDeathObject) {
        C3DVector spin;
        spin.X = 0.1f - GFFloatRandom(0.2f, GetPWorldSeed());
        spin.Y = 0.1f - GFFloatRandom(0.2f, GetPWorldSeed());
        spin.Z = GFFloatRandom(0.3f, GetPWorldSeed()) + 0.2f;
        CThingObject* created = Create(def->OnDeathObject, PeekPos(), -1, 0, 0, "");
        if (created)
            created->ApplyAcceleration(spin);
    }
    CThingPhysical::OnDie();
}