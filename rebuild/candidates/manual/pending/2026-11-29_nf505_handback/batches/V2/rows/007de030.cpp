// CTCCreatureFlyInCircles::FrameUpdate() -- while active: keep the creature at full health (100), run a queued mode change, keep the loop anim playing, check for hits, advance the swoop (mode 2) or the circling flight from the creature's position and facing, record in the flagged component whether the position is on the map, then write the new position back and orient the creature along its facing (up = (facing.Y, -facing.X, 0) x facing)
// Leaf: ?FrameUpdate@CTCCreatureFlyInCircles@@UAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Grade: RELOCATION_MATCH -- the CrossProduct is the landed 0x007A1870 shape ((float)(double) per component through component pointers), which puts retail's Up.X fstp before the Forward.Y copy
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DE030, 384 bytes (`ret`).
// Callees: the creature physics component's virtual slots 70 GetFacing (+0x118, C3DVector by hidden pointer), 30 SetPosition
// (+0x78) and 75 SetRHSet (+0x12c, {up, forward}); CThing::GetPosition() const @ 0x004C73D0, ChangeMode @ 0x007DDCC0,
// PlayLoopAnim @ 0x007DDDA0, CheckForHits @ 0x007DD990, UpdateSwoop(C3DVector&, C3DVector&) @ 0x007DD540, UpdateFlight @
// 0x007DD270, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (interface 0x3a), CTCBase::GetWorldMap @
// 0x00686D30, CWorldMap::IsPosInMap(const C3DVector&) const @ 0x004FC600. Globals: 0.0f @ 0x0122DEDC.
// Layout: Ego_r.pdb CTCCreatureFlyInCircles (Creature +0x0c, Mode +0x34, ModeChangeQueued +0x39, Active +0x3a); the creature's
// physics component at +0x60 and CThingPhysical::Health at +0xb4 (retail, as the landed rows); the type-0x3a component's flag
// is bit 0 of +0x50 (as the landed CModeDragonFlying::OnDeactivate).
// Shape: the component is fetched into a local before the map test; the orientation is built from an inline cross product
// with a (Y, -X, 0) side vector (the zero product kept as `fmul 0.0f`).
#include "fable_compiler.h"
#include "engine/C3DVector.h"
inline C3DVector CrossProduct(const C3DVector& a, const C3DVector& b)
{
    const float* pa = &a.X; const float* pb = &b.X;
    return C3DVector((float)(double)(pb[2] * pa[1] - pa[2] * pb[1]), (float)(double)(*(&b.Y - 1) * pa[2] - pa[0] * pb[2]), (float)(double)(pb[1] * pa[0] - pa[1] * *(&b.Y - 1)));
}
class CRightHandedSet { public:
    C3DVector Up;
    C3DVector Forward;
    CRightHandedSet(const C3DVector& up, const C3DVector& forward) : Up(up), Forward(forward) { }
    CRightHandedSet(const CRightHandedSet& o) : Up(o.Up), Forward(o.Forward) { }
};
class CTCPhysicsBase { public:
#define VF(n) virtual void v##n();
#define VF10(p) VF(p##0) VF(p##1) VF(p##2) VF(p##3) VF(p##4) VF(p##5) VF(p##6) VF(p##7) VF(p##8) VF(p##9)
    VF10(0) VF10(1) VF10(2)
    virtual void SetPosition(const C3DVector& pos);     // slot 30 (+0x78)
    VF(31) VF(32) VF(33) VF(34) VF(35) VF(36) VF(37) VF(38) VF(39)
    VF10(4) VF10(5) VF10(6)
    virtual C3DVector GetFacing();                      // slot 70 (+0x118)
    VF(71) VF(72) VF(73) VF(74)
    virtual void SetRHSet(const CRightHandedSet& set);  // slot 75 (+0x12c)
#undef VF10
#undef VF
};
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
struct CTCFlagged {                                     // the type-0x3a component
    unsigned char _pad00[0x50];
    unsigned char InMap : 1;                            // +0x50 bit 0
};
class CThing { public:
    C3DVector const& GetPos() const;   // 0x004C73D0 (Ego_r.pdb ?GetPos@CThing@@QBEABVC3DVector@@XZ)
};
class CThingCreatureBase { public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                     // +0x20 interface-present bitset
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned char _pad54[0xc];
    CTCPhysicsBase* PhysicsTC;                          // +0x60
    unsigned char _pad64[0xb4 - 0x64];
    float Health;                                       // +0xb4 (CThingPhysical)
    FABLE_FORCEINLINE unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    FABLE_FORCEINLINE CTCBase* GetTC(long interfaceType)
    {
        long type = interfaceType;
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return it->second;
    }
};
class CWorldMap { public:
    bool IsPosInMap(const C3DVector& pos) const;        // 0x004FC600
};
struct CTCCreatureFlyInCircles {
    virtual void v00();
    void* ParentThing;                                  // +0x04 (CTCBase)
    unsigned char _pad08[0x0c - 0x08];
    CThingCreatureBase* Creature;                       // +0x0c
    unsigned char _pad10[0x34 - 0x10];
    long Mode;                                          // +0x34 EFlyMode
    bool Transitioning;                                 // +0x38
    bool ModeChangeQueued;                              // +0x39
    bool Active;                                        // +0x3a
    protected:
    void ChangeMode();
    public:
                                  // 0x007DDCC0
    protected: void PlayLoopAnim(); public:                                // 0x007DDDA0
    protected:
    void CheckForHits();
    public:
                                // 0x007DD990
    protected:
    void UpdateSwoop(C3DVector& pos, C3DVector& facing);
    public:
    // 0x007DD540
    protected: void UpdateFlight(C3DVector& pos, C3DVector& facing); public:   // 0x007DD270
    virtual void FrameUpdate();
};

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3; q1: the PDB member keeps its protected / private access and a friend line gives the caller access):
//   0x00686D30 ?GetWorldMap@CTCBase@@IAEAAVCWorldMap@@XZ (was ?GetWorldMap@CTCCreatureFlyInCircles@@QAEPAVCWorldMap@@XZ)
struct CTCCreatureFlyInCircles;
class CTCBase { protected: CWorldMap& GetWorldMap(); friend struct CTCCreatureFlyInCircles; };
void CTCCreatureFlyInCircles::FrameUpdate()
{
    if (!Active)
        return;
    C3DVector facing = Creature->PhysicsTC->GetFacing();
    C3DVector pos = ((CThing*)Creature)->GetPos();
    Creature->Health = 100.0f;
    if (ModeChangeQueued)
        ChangeMode();
    PlayLoopAnim();
    CheckForHits();
    if (Mode == 2)
        UpdateSwoop(pos, facing);
    else
        UpdateFlight(pos, facing);
    if (Creature->HasTC(0x3a)) {
        CTCFlagged* flagged = (CTCFlagged*)Creature->GetTC(0x3a);
        flagged->InMap = (&reinterpret_cast<CTCBase*>(this)->GetWorldMap())->IsPosInMap(pos);
    }
    Creature->PhysicsTC->SetPosition(pos);
    CTCPhysicsBase* physics = Creature->PhysicsTC;
    CRightHandedSet set(CrossProduct(C3DVector(facing.Y, -facing.X, 0.0f), facing), facing);
    physics->SetRHSet(set);
}