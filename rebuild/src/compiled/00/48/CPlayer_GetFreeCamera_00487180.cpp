// Normalise's tail, the second Normalise's table-load shl) is VC7.1's fixed-size scheduling window counted in x87 IR
// instructions from block start; the Newton step `0.5f * (r * (3.0f - lengthSquared * (r * r)))` (the landed 008f3630
// form) adds two later-folded IR instructions and `X * X + (Y * Y + Z * Z)` one more, which moves the window edge from
// after the Y store up to retail's fld Y. Emitted bytes are identical for every spelling; only the edge moves.
// CPlayer::GetFreeCamera(float t) const -- the free camera interpolated between last frame's and this frame's: position lerped, the right-handed set's forward and up vectors lerped and renormalised, with the current camera's horizontal FOV
// Leaf: ?GetFreeCamera@CPlayer@@QBE?AVCCamera@@M@Z
// Naming wave 18: g_InvSqrtMantissaTable is GFastOneOverSqrtTable (?GFastOneOverSqrtTable@@3PAKA); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00487180, length 612 bytes, `ret 8` (hidden CCamera result + t).
// Callees: CCamera::GetFOV() const 0x00A0BEB0 (FableWin's GetFreeCamera calls GetFOV; byte-identical to GetHorizontalFOV
// 0x00A0BE90, told apart by Ego_r proc order), CCamera::CCamera(const C3DVector&, const C3DVector&, const C3DVector&, float, float) 0x00A0C130.
// Globals: the reciprocal-square-root mantissa table 0x013CE558, 3.0f 0x0122DED4, 0.5f 0x0122F59C.
// Layout: engine/CPlayer.h (FreeCamera +0x78, OldFreeCamera +0xB0, CCamera 0x38 bytes; Ego_r.pdb CCamera WorldPosition +0,
// RHSet +0xc = CRightHandedSet {Up +0, Forward +0xc}).
// Shape: C3DVector inline operators `(cur - old) * t + old`, the landed inline fast Normalise (as the landed
// CTCAssassinRush::SetupFacingDirection 0x007A6E20), the camera built straight into the hidden result.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPLAYER_GETFREECAMERA
#include "engine/CPlayer.h"
extern unsigned long GFastOneOverSqrtTable[128];   // 0x013CE558

class C3DVector { public:
    float X, Y, Z;
    C3DVector() {}
    C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) {}
    C3DVector operator-(const C3DVector& o) const { return C3DVector(X - o.X, Y - o.Y, Z - o.Z); }
    C3DVector operator+(const C3DVector& o) const { return C3DVector(X + o.X, Y + o.Y, Z + o.Z); }
    C3DVector operator*(float s) const { return C3DVector(X * s, Y * s, Z * s); }
    FABLE_FORCEINLINE void Normalise()
    {
        float lengthSquared = X * X + (Y * Y + Z * Z);
        unsigned long bits = *(unsigned long*)&lengthSquared;
        unsigned long estimate = (((0x17c - ((bits >> 23) & 0xff)) >> 1) << 23) |
                                 (GFastOneOverSqrtTable[(bits >> 17) & 0x7f] << 15);
        float r = *(float*)&estimate;
        r = 0.5f * (r * (3.0f - lengthSquared * (r * r)));
        X *= r;
        Y *= r;
        Z *= r;
    }
};
class CRightHandedSet { public:
    C3DVector Up;                                       // +0x00
    C3DVector Forward;                                  // +0x0c
};
class CCamera { public:                                        // 0x38 bytes
    C3DVector       WorldPosition;                      // +0x00
    CRightHandedSet RHSet;                              // +0x0c
    unsigned char   _body[0x38 - 0x24];
    CCamera(const C3DVector& position, const C3DVector& forward, const C3DVector& up, float fov, float zoom);   // 0x00A0C130
    float GetFOV() const;                               // 0x00A0BEB0
};

// Typed views of the header's opaque members, for the function below.
struct CPlayer_Methods : CPlayer {
    const CCamera& FreeCam() const { return *reinterpret_cast<const CCamera*>(FreeCamera); }
    const CCamera& OldCam() const { return *reinterpret_cast<const CCamera*>(OldFreeCamera); }
};

CCamera CPlayer::GetFreeCamera(float t) const
{
    const CPlayer_Methods* self = static_cast<const CPlayer_Methods*>(this);
    C3DVector position = (self->FreeCam().WorldPosition - self->OldCam().WorldPosition) * t + self->OldCam().WorldPosition;
    C3DVector forward = (self->FreeCam().RHSet.Forward - self->OldCam().RHSet.Forward) * t + self->OldCam().RHSet.Forward;
    forward.Normalise();
    C3DVector up = (self->FreeCam().RHSet.Up - self->OldCam().RHSet.Up) * t + self->OldCam().RHSet.Up;
    up.Normalise();
    return CCamera(position, forward, up, self->FreeCam().GetFOV(), 0.0f);
}