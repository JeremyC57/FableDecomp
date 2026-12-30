// CEngineInternalPrimitiveSpriteTrail::Update(const CEnginePrimitive& primitive, unsigned long flags) -- copy a sprite-trail descriptor (length cap, graphic, skip, width, head / mid / tail colours, flags, blend op/mode, world matrix); when the descriptor only extends the trail, shift the stored points by the offset vector (if it is not negligible), grow the ring to the cap and write the new points at the ring cursor, otherwise resize the ring to the descriptor's points and copy them from slot 0; then apply the game-primitive fade defaults with the descriptor's fade start
// Leaf: ?Update@CEngineInternalPrimitiveSpriteTrail@@UAEXABVCEnginePrimitive@@K@Z
// Name fix (PLAN3 S2_E2W, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveSpriteTrail);
//   the local model declares it public virtual (it overrides the base slot); the shared header engine/CEngineInternalPrimitiveBase.h is taken on its attached
//   branch (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED, the polymorphic PDB base) in place of the flat generated view (same layout).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCBC00, `ret 8`, virtual `?Update@CEngineInternalPrimitiveSpriteTrail@@UAEXABVCEnginePrimitive@@K@Z`.
// Callees: vector<CSpriteTrailEntry>::erase(first, last) @ 0x00BCBF20, ::_M_fill_insert(pos, n, x) @ 0x00BCC080,
//   ::resize(n) @ 0x00BCC3B0, CEngineInternalPrimitiveBase::SetFadeDistanceWithGamePrimitiveDefaults(float) @ 0x00B8FD40.
// Layout: base = engine/CEngineInternalPrimitiveBase.h (EnginePrimitiveFlags +0x0c). Retail STLport containers are smaller
//   than the PDB's: the descriptor's list<CSpriteTrailEntry> is one node pointer (+0x0c), so every later descriptor field sits
//   8 below the PDB (UpdateExisting +0x10 .. WorldTransform +0x50); the internal Trail vector is 12 bytes (+0x68), so NextPos
//   +0x74, Flags +0x78, BlendOp +0x7c, BlendMode +0x80, WorldMat +0x84 sit 4 below the PDB.
// Shape: the new size reads `trail.Trail.size() + points.size()` through a named vector reference (places `lea edi` inside the list walk);
//   resize(n, x) takes x by const reference over an uninitialised temporary; the list entry converts through a constructor that
//   assigns component-wise (a member-init C3DVector copy adds a `lea`).
// Model: engine/CEnginePrimitiveSpriteTrail.h and the shared value classes. The class itself stands here: with
//   engine/CEngineInternalPrimitiveSpriteTrail.h, whose entry has no converting constructor, the function has 516 bytes instead of 578.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEDEFAULTS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETFADEDISTANCEWITHGAMEPRIMITIVEDEFAULTS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED   // the polymorphic PDB base (its Update slot), PLAN3 S2_E2W
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#include "engine/CEngineInternalPrimitiveBase.h"

#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEnginePrimitiveSpriteTrail.h"
extern const float DELTA_NOTIONAL_ZERO;           // 0x0129BA3C (1e-4f)

class CEngineInternalPrimitiveSpriteTrail : public CEngineInternalPrimitiveBase { public:
    class CSpriteTrailEntry { public:
        C3DVector Position;
        float     Width;
        CSpriteTrailEntry() {}
        CSpriteTrailEntry(const CEnginePrimitiveSpriteTrail::CSpriteTrailEntry& e) { Position.X = e.Position.X; Position.Y = e.Position.Y; Position.Z = e.Position.Z; Width = e.Width; }
    };
    unsigned long      MaxLength;                  // +0x48
    unsigned long      GraphicIndex;               // +0x4c
    unsigned long      GraphicFrame;               // +0x50
    float              SkipPoints;                 // +0x54
    float              Width;                      // +0x58
    CRGBColour         HeadColour;                 // +0x5c
    CRGBColour         MidColour;                  // +0x60
    CRGBColour         TailColour;                 // +0x64
    std::vector<CSpriteTrailEntry> Trail;                      // +0x68
    long               NextPos;                    // +0x74
    unsigned short     Flags;                      // +0x78
    EEnginePrimitiveBlendOp   BlendOp;             // +0x7c
    EEnginePrimitiveBlendMode BlendMode;           // +0x80
    CMatrix3x4         WorldMat;                   // +0x84
    virtual void Update(const CEnginePrimitive& primitive, unsigned long flags);
};

void CEngineInternalPrimitiveSpriteTrail::Update(const CEnginePrimitive& primitive, unsigned long flags)
{
    const CEnginePrimitiveSpriteTrail& trail = static_cast<const CEnginePrimitiveSpriteTrail&>(primitive);
    EnginePrimitiveFlags = flags;
    MaxLength = trail.MaxLength;
    GraphicIndex = trail.GraphicIndex;
    GraphicFrame = trail.GraphicFrame;
    SkipPoints = trail.SkipPoints;
    Width = trail.Width;
    HeadColour = trail.HeadColour;
    MidColour = trail.MidColour;
    TailColour = trail.TailColour;
    Flags = trail.Flags;
    BlendMode = trail.BlendMode;
    BlendOp = trail.BlendOp;
    WorldMat = trail.WorldTransform;
    if (trail.UpdateExisting) {
        if (trail.OffsetVector.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
            for (CSpriteTrailEntry* it = Trail.begin(); it != Trail.end(); ++it)
                it->Position += trail.OffsetVector;
        }
        std::vector<CSpriteTrailEntry>& points = Trail;
        long newSize = trail.Trail.size() + points.size();
        if (newSize > MaxLength)
            newSize = MaxLength;
        Trail.resize(newSize, CSpriteTrailEntry());
        NextPos = NextPos % MaxLength;
        for (std::list<CEnginePrimitiveSpriteTrail::CSpriteTrailEntry>::const_iterator p = trail.Trail.begin(); p != trail.Trail.end(); ++p) {
            if (NextPos >= newSize)
                NextPos = 0;
            Trail[NextPos] = *p;
            ++NextPos;
        }
    } else {
        Trail.resize(trail.Trail.size());
        NextPos = 0;
        for (std::list<CEnginePrimitiveSpriteTrail::CSpriteTrailEntry>::const_iterator p = trail.Trail.begin(); p != trail.Trail.end(); ++p) {
            Trail[NextPos] = *p;
            ++NextPos;
        }
    }
    SetFadeDistanceWithGamePrimitiveDefaults(trail.FadeStart);
}
