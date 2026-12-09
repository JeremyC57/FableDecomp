// CTCNymph::PickNewTargetPos() -- rebuild the five-point flight spline: from the last spline point (or the effect's position) through the effect's position to a point above the target (or the fly-around point), then two random valid positions around it raised to at least the target's height, each lifted to the ground height below plus a random flight height; restamp the target tick
// Leaf: ?PickNewTargetPos@CTCNymph@@IAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080F270, 878 bytes, plain `ret`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::GetPos @ 0x004C73D0, CTCBase::GetWorld @ 0x00686A70,
//   CTCBase::GetWorldMap @ 0x00686D30, NCreatureHiding::GetValidPositions @ 0x0074A5D0 (__fastcall),
//   CWorldMap::GetHeightZBelowPos @ 0x0063E480, CTCNymph::GetRandomFlightHeight @ 0x0080F130, CWorld::GetWorldSeed
//   @ 0x0049D810, GFROR13 @ 0x00497890 (__fastcall), CWorld::GetWorldFrame @ 0x0049D870, free @ 0x00BFEA14 (vector storage).
// Layout: as the landed CTCNymph::OnInitialActivate 0x0080FD90 (FlightSpline.ControlPoints +0x2C, HasSpline +0x5C,
//   LastTargetTick +0x54); PTarget +0x68; CNymphDef CircleRange +0x34 (Ego_r.pdb); CWorld PThingSearchTools +0x20.
// Shape: the effect position is a ternary of two GetPos calls (VC merges the call); the def pointer is a named local
//   so it is held in edi across the GetWorld call; the search tools are a named reference; the first positions.size() is
//   written twice (no named count) so the inlined random range keeps its zero test as retail.
// Parameter port (agent DEF71, 2026-12-09, run nymph; T3 nf308 line 0x0074A5D0): the valid-position list is std::vector<C3DVector>
//   passed to NCreatureHiding::GetValidPositions (engine/NCreatureHiding.h), the Ego_r.pdb 0x0075C940 / FableWin.pdb 0x025127E0 spelling
//   that 0x008BC1A0 and 0x0091D930 bind; it was a free GetValidPositions over the row-local CPositionVector stand-in. Self and bytes
//   unchanged.
// Header port (agent DEF72, 2026-12-09, run nymp2): every row-local model (CTCBase subclass hack, CCharString, CDefClassBase / CDefPointer, CThing,
//   CBaseIntelligentPointer / CIntelligentPointer, CWorld, CWorldMap, CPositionVector, CCardinalSpline, CNymphDef, CTCNymph and the unused
//   CSpecialEffectsDef / CInterfaceMap / CTCGraphicAppearance / CTCDParticleEmitter / CTCTargeting / CPhysicsBody stand-ins with their same-TU bodies)
//   is gone. The row is on engine/CTCNymph.h (new declaration-only opt-in FABLE_RETAIL_CTCNYMPH_PICKNEWTARGETPOS), CCardinalSpline.h (FableWin
//   GetControlPoint / SetControlPoint inlines), CWorld.h (PeekThingSearchTools inline, GetWorldSeed, GetFrame), CWorldMap.h, ThingAlive.h
//   (IS_THING_ALIVE, was a row-local IsAlive) and GFRandom.h (GFRandom, was a row-local WorldRandomRange). PTarget is the Ego_r
//   CIntelligentPointer<CThingCreatureBase>. Self and bytes unchanged.
// Name fix (agentNF5 2026-11-10): CWorld 0x0049D810 is ?GetWorldSeed@CWorld@@QBEPAKXZ (Ego_r.pdb / FableWin.pdb; engine/CWorld.h), was GetPRandomSeed.
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_HEIGHTZ
#define FABLE_RETAIL_CCARDINALSPLINE_CONTROLPOINT
#define FABLE_RETAIL_CTCNYMPH_PICKNEWTARGETPOS
#include "fable_compiler.h"
#include <stdlib.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCBase.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/ThingAlive.h"
#include "engine/GFRandom.h"
#include "engine/NCreatureHiding.h"
#include "engine/CTCNymph.h"

void CTCNymph::PickNewTargetPos()
{
    C3DVector effectPos = IS_THING_ALIVE(PEffect) ? PEffect.Get()->GetPos() : ParentThing->GetPos();
    std::vector<C3DVector> positions;
    C3DVector targetPos = IS_THING_ALIVE(PTarget) ? PTarget.Get()->GetPos() : PointToFlyAround;
    const CNymphDef* def = PDef.Get();
    const CThingSearchTools& search = GetWorld().PeekThingSearchTools();
    NCreatureHiding::GetValidPositions(positions, GetWorldMap(), search, targetPos, def->CircleRange, false, 0);
    C3DVector point = HasSpline ? FlightSpline.GetControlPoint(3) : effectPos;
    FlightSpline.SetControlPoint(0, point);
    FlightSpline.SetControlPoint(1, effectPos);
    point = targetPos;
    point.Z = GetWorldMap().GetHeightZBelowPos(point) + GetRandomFlightHeight();
    FlightSpline.SetControlPoint(2, point);
    if (positions.size() != 0) {
        point = positions[GFRandom(positions.size(), GetWorld().GetWorldSeed())];
        if (targetPos.Z > point.Z)
            point.Z = targetPos.Z;
        point.Z = GetWorldMap().GetHeightZBelowPos(point) + GetRandomFlightHeight();
        FlightSpline.SetControlPoint(3, point);
        point = positions[GFRandom(positions.size(), GetWorld().GetWorldSeed())];
        if (targetPos.Z > point.Z)
            point.Z = targetPos.Z;
        point.Z = GetWorldMap().GetHeightZBelowPos(point) + GetRandomFlightHeight();
        FlightSpline.SetControlPoint(4, point);
    } else {
        FlightSpline.SetControlPoint(3, point);
        FlightSpline.SetControlPoint(4, point);
    }
    LastTargetTick = GetWorld().GetFrame();
    HasSpline = true;
}
