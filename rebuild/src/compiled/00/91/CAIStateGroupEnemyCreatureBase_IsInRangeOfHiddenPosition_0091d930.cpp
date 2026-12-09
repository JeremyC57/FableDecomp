// CAIStateGroup_EnemyCreatureBase::IsInRangeOfHiddenPosition(C3DVector*, bool) -- pick the valid hiding position furthest from the creature (optionally only ones on the same side of the target as the creature)
// Leaf: ?IsInRangeOfHiddenPosition@CAIStateGroup_EnemyCreatureBase@@IBE_NAAVC3DVector@@_N@Z
// Respell (agent DEF70, 2026-12-09, run ora2; T3 nf290 line 0x008FCFF0 and nf308 line 0x0074A5D0): the self was
//   ?IsInRangeOfHiddenPosition@CAIStateGroup_EnemyCreatureBase@@QAE_NPAVC3DVector@@_N@Z; Ego_r.pdb 0x00940DE0 and FableWin.pdb 0x02B87940 spell it
//   protected const with a C3DVector& (IBE_NAAVC3DVector@@_N@Z). PeekWorldMap is the PDBs' protected `const CWorldMap& ... const`
//   (was a made-up `CWorldMap* PeekWorldMap()`); GetValidPositions is NCreatureHiding::GetValidPositions over std::vector<C3DVector> (the
//   spelling 0x008BC1A0 binds; was a free function over a CPositionVector stand-in); slot 18 is GetCombatProximity() const (engine/
//   CAIStateGroup_EnemyCreatureBase.h, both PDBs). Bytes unchanged. The class models stay row-local (no IsInRangeOfHiddenPosition
//   declaration in the shared header yet: debt).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0091D930, 544 bytes (ret 8).
// Callees: CAIStateGroupBase::PeekWorldMap 0x008FCFF0 / PeekThingSearchTools 0x008FD000, the state group's virtual slot 18
//   (+0x48, GetCombatProximity), GetValidPositions 0x0074A5D0 (__fastcall), CThing::GetPos 0x004C73D0,
//   CBaseIntelligentPointer::GetPItem 0x00A01B50, free 0x00BFEA14 (STLport vector storage).
// Layout: CAIStateGroupBase (engine header, 0x14); CAIStateGroup_EnemyCreatureBase::PTargetThing +0x14 (Ego_r.pdb).
// Shape: C3DVector has a user copy ctor so the candidate and the target position are frame copies; the furthest
// position is kept in registers (its uninitialised home loaded first); the empty test shares the final exit.
#include <stdlib.h>
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
class CWorldMap;
class CThingSearchTools;
class CTCShapeManager;
namespace NCreatureHiding {
void __fastcall GetValidPositions(std::vector<C3DVector>& positions, const CWorldMap& map, const CThingSearchTools& search,
                                  const C3DVector& pos, float radius, bool flag, const CTCShapeManager* shapes);   // 0x0074A5D0
}
#include "engine/CThing.h"
class CThingCreatureBase : public CThing { public: };
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

class CAIBrain { public:
    unsigned char _pad00[0x18];
    CThingCreatureBase* Creature;               // +0x18
};
class CAIStateGroupBase { public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual float GetCombatProximity() const;   // slot 18 (+0x48) ?GetCombatProximity@CAIStateGroup_EnemyCreatureBase@@MBEMXZ
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];
    CThingCreatureBase* GetCreature() const { return PBrain->Creature; }
protected:
    const CWorldMap& PeekWorldMap() const;      // 0x008FCFF0 (both PDBs ?PeekWorldMap@CAIStateGroupBase@@IBEABVCWorldMap@@XZ, protected)
    const CThingSearchTools& PeekThingSearchTools() const;   // 0x008FD000 (Ego_r.pdb ?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ, protected)  // 0x008FD000
public:
};
struct CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase {
    CIntelligentPointer<CThing> PTargetThing;       // +0x14
protected:
    bool IsInRangeOfHiddenPosition(C3DVector& out, bool sameSideOfTarget) const;
};

bool CAIStateGroup_EnemyCreatureBase::IsInRangeOfHiddenPosition(C3DVector& out, bool sameSideOfTarget) const
{
    std::vector<C3DVector> positions;
    NCreatureHiding::GetValidPositions(positions, PeekWorldMap(), PeekThingSearchTools(), GetCreature()->GetPos(), GetCombatProximity(),
                      true, 0);
    bool found = false;
    if (!positions.empty()) {
        C3DVector myPos = GetCreature()->GetPos();
        float bestDistanceSquared = 0.0f;
        C3DVector bestPos;
        for (std::vector<C3DVector>::iterator it = positions.begin(); it != positions.end(); ++it) {
            C3DVector candidate = *it;
            float dx = myPos.X - candidate.X;
            float dy = myPos.Y - candidate.Y;
            float dz = myPos.Z - candidate.Z;
            float distanceSquared = dz * dz + dy * dy + dx * dx;
            if (distanceSquared > bestDistanceSquared) {
                if (!sameSideOfTarget) {
                    bestDistanceSquared = distanceSquared;
                    bestPos = candidate;
                    found = true;
                } else {
                    C3DVector targetPos = PTargetThing.Get()->GetPos();
                    C3DVector toMe;
                    toMe.X = myPos.X - targetPos.X;
                    toMe.Y = myPos.Y - targetPos.Y;
                    toMe.Z = myPos.Z - targetPos.Z;
                    C3DVector toCandidate;
                    toCandidate.X = candidate.X - targetPos.X;
                    toCandidate.Y = candidate.Y - targetPos.Y;
                    toCandidate.Z = candidate.Z - targetPos.Z;
                    if (toMe.Z * toCandidate.Z + toMe.Y * toCandidate.Y + toMe.X * toCandidate.X > 0.0f) {
                        bestDistanceSquared = distanceSquared;
                        bestPos = candidate;
                        found = true;
                    }
                }
            }
        }
        if (found) {
            out = bestPos;
            return true;
        }
    }
    return false;
}