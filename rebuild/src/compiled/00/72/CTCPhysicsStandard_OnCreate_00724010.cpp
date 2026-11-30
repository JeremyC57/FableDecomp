// CTCPhysicsStandard::OnCreate() -- start with OldRHSet = RHSet and a zero offset, build the physics mesh info when the parent's graphic data names a (static or animated) mesh that has a physics mesh, run the base OnCreate, take the interaction flags, gravity / air-resistance and pushable flags from the physics def (defaults without one), work out whether the thing starts on the ground, and when it interacts with things settle it on the surface below
// Leaf: ?OnCreate@CTCPhysicsStandard@@UAEXXZ
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00724010, 556 bytes, plain `ret`. CTCPhysicsStandard vtable 0x01265F84 slot 4.
// Callees: CTCBase::PeekWorld 0x00686A80, the graphic bank's GetMesh 0x00A24280 / GetAnimatedMesh 0x00A242B0,
//   C3DMeshInfo::HasPhysicsMesh 0x00A23C40 (PhysicsMeshIndex +0x3c != -1), CTCPhysicsBase::CreatePPhysicsMeshInfo 0x006B05A0,
//   CTCPhysicsBase::OnCreate 0x006B0780 (non-virtual), GetMass 0x006AFE00, GetAirResistance 0x006AFDE0,
//   CTCPhysicsBase::GetWorldMap 0x006AF620, CWorldMap::GetGroundSizeZAt 0x0063A300,
//   CTCPhysicsStandard::GetPossibleInteractedWithList 0x008E57D0, free 0x00BFEA14; virtual slots 36 (+0x90),
//   43 SetInteractionFlags (+0xac), 52 (+0xd0, interacts with things), 97 UpdateOnSurface (+0x184),
//   98 GetPossibleCollidedWithArea (+0x188). DELTA_NOTIONAL_ZERO 0x0129BA3C; on-ground tolerance 0x0125A15C.
// Layout: engine/CTCPhysicsStandard.h offsets (local model with real C3DVector/CRightHandedSet members, as the landed
//   CTCPhysicsControlled::Move 0x00725C40 / CTCPhysicsRigidBody::OnCreate 0x0075B2D0); flag bytes +0x84/+0x85 per the PDB
//   bitfield order. CThing +0x64 graphic appearance (graphic data +0x44: index +0, type byte +0xd; has-graphic byte +0x51).
// Name fix (NF59, queue q10515): the callee 0x008E57D0 is Ego_r.pdb ?GetPossibleInteractedWithList@CTCPhysicsStandard@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@M@Z
//   (protected const, STLport vector<CThing*>&; the self row now emits it). The made-up CThingPtrVector is replaced by the shared
//   stlport/fable_containers.h vector, and the pre-existing local CTCPhysicsStandard model's declaration of that member is respelled
//   (protected, const, std::vector<CThing*>&); the rest of the local view is unchanged.
// Callee respelled (NF154, PRIORITY q4976): 0x006B05A0 is ?CreatePPhysicsMeshInfo@CTCPhysicsBase@@IAEXABVCEngineGraphic@@@Z (Ego_r.pdb
//   0x006ED4C0 / FableWin.pdb 0x02470D50: protected, const CEngineGraphic&, engine/CEngineGraphic.h BankIndex +0 / Type +0xd); was ?CreatePPhysicsMeshInfo@CTCPhysicsStandard@@QAEXABUCGraphicDataRef@@@Z (a CTCPhysicsStandard stand-in).
//   The pre-existing local CTCPhysicsBase model's declaration is respelled in place.
// HP16 (2026-11-29, HP15 follow-up): the local CTCBase / CTCPhysicsBase models and the BaseOnCreate stand-in are gone. The base is
//   engine/CTCPhysicsBase.h's slot-list view (FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS over the polymorphic retail CTCBase, RHP14-4), so the
//   qualified CTCPhysicsBase::OnCreate() binds 0x006B0780's PDB self (Ego_r.pdb / FableWin.pdb ?OnCreate@CTCPhysicsBase@@UAEXXZ); GetWorldMap /
//   CreatePPhysicsMeshInfo come from the view's FABLE_RETAIL_CTCPHYSICSBASE_HP16_DECLS opt-in (same spellings as before). The virtual
//   calls use the base list's names (slot 36 EnablePhysics, 43 SetInteractionFlags, 52 IsImmoveable); slots 97 / 98 are the two
//   virtuals CTCPhysicsStandard introduces (Ego_r.pdb protected UpdateOnSurface / const GetPossibleCollidedWithArea). Position (+0x0c)
//   and the physics def (+0x38) are the view's flat Position_X / PhysicsDef_Object words, read in place.
// HP21 (2026-11-30, F513-1 / R513-2): GetAirResistance 0x006AFDE0 is the header's CTCPhysicsBase member (Ego_r.pdb / FableWin.pdb
//   ?GetAirResistance@CTCPhysicsBase@@QBEMXZ, public const) from the new FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE opt-in; the local
//   CTCPhysicsStandard declaration (a stand-in spelling) is gone.
#define FABLE_RETAIL_CTCBASE                    // HP14 (F506-2): the polymorphic CTCBase the slot list below derives from
#define FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS    // HP14 (F506-2): CTCPhysicsBase's retail slot list (vftable 0x0125D2C4, 97 slots)
#define FABLE_RETAIL_CTCPHYSICSBASE_GETMASS
#define FABLE_RETAIL_CTCPHYSICSBASE_HP16_DECLS  // HP16: GetWorldMap / CreatePPhysicsMeshInfo on this view
#define FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE  // HP21: GetAirResistance on this view
#include "fable_compiler.h"
#include <math.h>
#include "engine/CEngineGraphic.h"
extern "C" void __cdecl free(void* block);                   // 0x00BFEA14
class C3DVector { public:
    float X, Y, Z;
    C3DVector() { }
    C3DVector(const C3DVector& o) : X(o.X), Y(o.Y), Z(o.Z) { }
    void Clear() { X = Y = Z = 0.0f; }
};
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
class C2DBoxI { public: long Left; long Top; long Right; long Bottom; };
class CThing;
#include "stlport/fable_containers.h"                    // the retail STLport vector<CThing*> (12 bytes)
extern const float DELTA_NOTIONAL_ZERO;       // 0x0129BA3C
extern const float g_OnGroundTolerance;             // 0x0125A15C

class C3DMeshInfo { public:
    bool HasPhysicsMesh() const;                    // 0x00A23C40
};
class CMeshDataBank {
public:
    C3DMeshInfo const* PeekAnimatedMesh(unsigned long a0) const;   // 0x00A242B0 (Ego_r.pdb ?PeekAnimatedMesh@CMeshDataBank@@QBEPBVC3DMeshInfo@@K@Z)
private: public:
    C3DMeshInfo const* PeekStaticMesh(unsigned long a0) const;   // 0x00A24280 (Ego_r.pdb ?PeekStaticMesh@CMeshDataBank@@QBEPBVC3DMeshInfo@@K@Z)
};
struct CGraphicBank {
};
class CWorld { public:
    unsigned char _pad[0x3c];
    CGraphicBank* PGraphicBank;                     // +0x3c
};
class CWorldMap { public:
    float GetGroundSizeZAt(const C3DVector& pos) const;     // 0x0063A300
};
struct CGraphicDataRef {
    unsigned long Index;                            // +0x00
    unsigned char _pad04[9];
    unsigned char Type;                             // +0x0d
    bool IsValid() const { return Type != 0; }
    FABLE_FORCEINLINE bool HasPhysicsMesh(CGraphicBank* bank) const
    {
        if (Type == 5) {
            if (Index)
                return ((C3DMeshInfo*)((CMeshDataBank*)bank)->PeekStaticMesh(Index))->HasPhysicsMesh();
        } else if (Type == 4) {
            if (Index)
                return ((C3DMeshInfo*)((CMeshDataBank*)bank)->PeekAnimatedMesh(Index))->HasPhysicsMesh();
        }
        return false;
    }
};
namespace NGraphicAppearance {
struct CTCGraphicAppearance {
    unsigned char   _pad00[0x44];
    CGraphicDataRef GraphicData;                    // +0x44
};
}
using NGraphicAppearance::CTCGraphicAppearance;
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
class CPhysicsDef { public:
    unsigned char _pad00[0x38];
    float         Mass;                             // +0x38
    long          InteractionFlags;                 // +0x3c
    bool          PushableByHero;                   // +0x40
};

#include "engine/CTCPhysicsBase.h"

struct CTCPhysicsStandard : public CTCPhysicsBase {
    virtual void OnCreate();                        // slot 4 (CTCBase::OnCreate's slot)
protected:
    virtual void UpdateOnSurface(std::vector<CThing*>& things, C3DVector& position);   // slot 97 (+0x184)
    virtual C2DBoxI GetPossibleCollidedWithArea() const;   // slot 98 (+0x188)
public:

    unsigned char   _pad40[0x44 - 0x40];            // +0x40 PPhysicsMeshInfo
    C3DVector       OffsetVector3D;                 // +0x44
    CRightHandedSet RHSet;                          // +0x50
    CRightHandedSet OldRHSet;                       // +0x68
    long            RHSetLastFrameSet;              // +0x80
    unsigned char   AlwaysFacingMovementDirection : 1;   // +0x84
    unsigned char   AngledWithGround : 1;
    unsigned char   FeelsGravity : 1;
    unsigned char   FeelsAirResistance : 1;
    unsigned char   OnGround : 1;
    unsigned char   OnMesh : 1;
    unsigned char   InteractsWithThings : 1;
    unsigned char   CollidesWithThings : 1;
    unsigned char   CollidesWithThingsOneWay : 1;   // +0x85
    unsigned char   CollidesWithLandscape : 1;
    unsigned char   PhysicsEnabled : 1;
    unsigned char   Immoveable : 1;
    unsigned char   NavigationLayers : 1;
    unsigned char   PushableByHero : 1;

protected:
    void GetPossibleInteractedWithList(const C2DBoxI& area, std::vector<CThing*>& things, float range) const;   // 0x008E57D0 (Ego_r.pdb 0x0090DA20, IBE)
public:
};

void CTCPhysicsStandard::OnCreate()
{
    OldRHSet = RHSet;
    OffsetVector3D.Clear();
    CTCGraphicAppearance* graphic = ParentThing->GetTCGraphicAppearance();
    if (graphic && graphic->GraphicData.IsValid()) {
        const CGraphicDataRef& data = graphic->GraphicData;
        const CWorld& world = PeekWorld();
        CGraphicBank* bank = world.PGraphicBank;
        unsigned char type = data.Type;
        if (type == 5) {
            if (data.Index && ((C3DMeshInfo*)((CMeshDataBank*)bank)->PeekStaticMesh(data.Index))->HasPhysicsMesh())
                CreatePPhysicsMeshInfo(*(const CEngineGraphic*)&data);
        } else if (type == 4) {
            if (data.Index && ((C3DMeshInfo*)((CMeshDataBank*)bank)->PeekAnimatedMesh(data.Index))->HasPhysicsMesh())
                CreatePPhysicsMeshInfo(*(const CEngineGraphic*)&data);
        }
    }
    CTCPhysicsBase::OnCreate();                     // 0x006B0780 ?OnCreate@CTCPhysicsBase@@UAEXXZ (qualified: a direct call)
    if (PhysicsDef_Object) {                        // +0x38 the physics def (read in place: reloaded after each virtual call)
        SetInteractionFlags(((const CPhysicsDef*)PhysicsDef_Object)->InteractionFlags);
        FeelsGravity = GetMass() > DELTA_NOTIONAL_ZERO;
        FeelsAirResistance = GetAirResistance() > DELTA_NOTIONAL_ZERO;
        PushableByHero = ((const CPhysicsDef*)PhysicsDef_Object)->PushableByHero;
    } else {
        SetInteractionFlags(0);
        FeelsGravity = false;
        FeelsAirResistance = false;
        PushableByHero = true;
    }
    C3DVector position(*(const C3DVector*)&Position_X);   // +0x0c
    OnGround = fabs(position.Z - GetWorldMap().GetGroundSizeZAt(position)) < g_OnGroundTolerance;
    if (IsImmoveable()) {
        std::vector<CThing*> things;
        GetPossibleInteractedWithList(GetPossibleCollidedWithArea(), things, 1.0f);
        C3DVector here(*(const C3DVector*)&Position_X);
        UpdateOnSurface(things, here);
        EnablePhysics(false);
    }
}