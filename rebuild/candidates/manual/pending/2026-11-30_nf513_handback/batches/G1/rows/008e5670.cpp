// CTCPhysicsStandard::PerformForceUpdates() -- apply air resistance (velocity scaled by 1 - the def's air resistance) and gravity (a -0.12 Z acceleration), except for a thing resting still on near-flat ground
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E5670, 217 bytes (plain `ret`). Callers 0x00725C47 / 0x00726FCD / 0x008E5D52.
// Callees: virtual GetFeelsGravity slot 48 (+0xc0), GetFeelsAirResistance slot 49 (+0xc4), IsOnGround slot 56 (+0xe0) (GOTCHAS
//   chunk 168 slot list); CTCPhysicsBase::GetAirResistance() @ 0x006AFDE0, CTCBase::&GetWorldMap() @ 0x006AF620,
//   CWorldMap::GetGroundFaceNormalAt(const C3DVector&) const @ 0x0063AB10 (PDB QBE, hidden C3DVector result),
//   CTCPhysicsBase::ApplyAcceleration(const C3DVector&) @ 0x006B0210. Floats: 1.0f @ 0x0122DED8, 0.98f @ 0x01287364 (the
//   flat-ground normal Z), DELTA_NOTIONAL_ZERO @ 0x0129BA3C (1e-4f, an extern float squared in place), -0.12f folded into the
//   immediate store of the acceleration temporary.
// Layout: Ego_r.pdb CTCPhysicsBase (Position +0x0c, Velocity +0x28), modelled locally with virtuals as the landed 0x00723630.
// Shape: `keep = 1.0f - GetAirResistance()` is `fsubr [1.0]` kept on the x87 stack for the three `*=`; the gravity guard is one
//   `||` chain: not on ground, the ground normal's Z (read through the returned temporary) below 0.98, or a moving velocity --
//   the inline GetLengthSquared() loads Z, Y, X onto the stack and squares from there (three `fstp st(0)` pops after fcompp).
#include "engine/C3DVector.h"
extern const float DELTA_NOTIONAL_ZERO;     // 0x0129BA3C = 1e-4f
class CWorldMap { public:
    C3DVector GetGroundFaceNormalAt(const C3DVector& pos) const;   // 0x0063AB10
};
class CTCPhysicsBase { public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039(); virtual void v040(); virtual void v041();
    virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual bool GetFeelsGravity() const;           // slot 48 (+0xc0)
    virtual bool GetFeelsAirResistance() const;     // slot 49 (+0xc4)
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual bool IsOnGround() const;                // slot 56 (+0xe0)
    void*     ParentThing;                          // +0x04 (CTCBase)
    unsigned char _pad08[0x4];
    C3DVector Position;                             // +0x0c
    C3DVector OldPosition;                          // +0x18
    long      OldPositionLastFrameSet;              // +0x24
    C3DVector Velocity;                             // +0x28
    float     Radius;                               // +0x34
    void*     PhysicsDef;                           // +0x38 CDefPointer<CPhysicsDef const>::Object
    unsigned char m_flags3c;                        // +0x3c Moving / OldMoving
    float GetAirResistance() const;                 // 0x006AFDE0 ?GetAirResistance@CTCPhysicsBase@@QBEMXZ (Ego_r + FableWin; NF513)
protected:
    CWorldMap& GetWorldMap();   // 0x006AF620 Ego_r.pdb (was GetWorldMap)
public:
    void ApplyAcceleration(const C3DVector& acceleration);   // 0x006B0210
};
struct CTCPhysicsStandard : CTCPhysicsBase {
protected:
    void PerformForceUpdates();
};

void CTCPhysicsStandard::PerformForceUpdates()
{
    if (GetFeelsAirResistance()) {
        float keep = 1.0f - GetAirResistance();
        Velocity.X *= keep;
        Velocity.Y *= keep;
        Velocity.Z *= keep;
    }
    if (GetFeelsGravity()) {
        if (!IsOnGround() || GetWorldMap().GetGroundFaceNormalAt(Position).Z < 0.98f
            || Velocity.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
            ApplyAcceleration(C3DVector(0.0f, 0.0f, -0.12f));
    }
}