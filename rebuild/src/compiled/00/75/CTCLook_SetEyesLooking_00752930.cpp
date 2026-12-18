// CTCLook::SetEyesLooking(const C3DVector& pos) -- point the eyes at pos: the eye angles are the differences from the head facing (body facing + head angle, wrapped) to the direction head->pos, or to the recovery angles when pos is the head position
// Leaf: ?SetEyesLooking@CTCLook@@AAEXABVC3DVector@@@Z
// Name (NF154): Ego_r.pdb 0x00764A90 / FableWin.pdb 0x025AFEE0 ?SetEyesLooking@CTCLook@@AAEXABVC3DVector@@@Z (private; was QAE); the
//   only caller 0x007530D0 already binds it. The callee ChangeEyeAngles 0x00752200 is private too (PRIORITY q11664, ?ChangeEyeAngles@CTCLook@@AAEXMM@Z,
//   Ego_r 0x00763DB0 / FableWin 0x025B24B0; was QAEXMM). Local model respelled in place.
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00752930, length 462 bytes (+ int3 padding), `ret 4`, esp frame.
// Callees: the physics TC's GetFacingAngleXY / GetFacingAngleYZ (slots 63 / 64, +0xFC / +0x100), _CIfmod @ 0x00BFEB28 (the
// intrinsic fmod of WrapAngle), CThingCreatureBase::GetHeadPos(bool) @ 0x00661B40, AngleBetweenPositions @ 0x00661540 and
// the YZ twin @ 0x00754E70 (`__fastcall`), AngleDifference @ 0x00A441E0 (`__stdcall`), CTCLook::ChangeEyeAngles @ 0x00752200.
// Globals: CTCAIScratchpad::CheapHeadLooking 0x013BAE1B, 1e-4f 0x0129BA3C; 0.0f / 1.0f / double 1.0 of WrapAngle.
// Shape: the landed GetAnglesFromBodyToPos 0x00751C70 family: IS_THING_ALIVE `T* const&` template, the inline GetHeadPos
// (creature query or the packed cached copy through the user copy ctor), head facing = WrapAngle(body + HeadAngleRelToBody);
// the 1e-4 position test is an inline C3DVector::operator!= (written in place, VC lays the recovery arm first); both arms
// assign the two eye angles (the YZ AngleDifference call is shared) and one ChangeEyeAngles call follows.
// Layout (retail, local model as the landed CTCLook sources): ParentThing +0x04, PParentCreature +0x10, RecoveryAngleToLookAt
// XY/YZ +0x1c/+0x20, HeadAngleRelToBody XY/YZ +0x2c/+0x30, CachedHeadPos +0xa1 (packed, PDB +0xa5). No engine header.
#include "fable_compiler.h"
#include <math.h>
#pragma intrinsic(fmod, fabs)

#define FILL10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); \
    virtual void v##n##8(); virtual void v##n##9();
// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE1B binds ?CheapHeadLooking@CTCAIScratchpad@@2_NA (was the descriptive g_bQueryCreatureHeadPos): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define C3DVector C3DVectorHdr                 // the row keeps its own C3DVector model below
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#undef C3DVector
class C3DVector { public:
    float X, Y, Z;
    C3DVector() { }
    C3DVector(const C3DVector& o) : X(o.X), Y(o.Y), Z(o.Z) { }
    FABLE_FORCEINLINE bool operator!=(const C3DVector& o) const;
};
class CTCPhysicsBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    FILL10(1) FILL10(2) FILL10(3) FILL10(4) FILL10(5)
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual float GetFacingAngleXY();           // slot 63 (+0xFC)
    virtual float GetFacingAngleYZ();           // slot 64 (+0x100)
};
#include "engine/CThing.h"
class CThingCreatureBase { public:
    unsigned char _pad00[0x91];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    C3DVector GetHeadPos(bool exact) const;     // 0x00661B40
};
template<class T> inline bool IS_THING_ALIVE(T* const& p)
{
    if (p != 0) {
        if (!(p->m_flags91 & 1))
            return true;
    }
    return false;
}
FABLE_FORCEINLINE float WrapAngle(float angle)
{
    if (angle < 0.0f || angle >= 1.0f) {
        angle = (float)fmod((double)angle, 1.0);
        if (angle < 0.0f)
            angle += 1.0f;
    }
    return angle;
}

float __fastcall GFGetAngleXYTo(const C3DVector& from, const C3DVector& to);     // 0x00661540; NF296: PDB name, was AngleBetweenPositions
float __fastcall GFGetAngleYZTo(const C3DVector& from, const C3DVector& to);   // 0x00754E70; NF296: PDB name, was AngleYZBetweenPositions
float __fastcall GFGetSignedAngleDifference(float a, float b);                                      // 0x00A441E0; NF303: PDB name, was __stdcall AngleDifference
extern const float DELTA_NOTIONAL_ZERO;     // 0x0129BA3C (1e-4f)

FABLE_FORCEINLINE bool C3DVector::operator!=(const C3DVector& o) const
{
    return (float)fabs(X - o.X) > DELTA_NOTIONAL_ZERO || (float)fabs(Y - o.Y) > DELTA_NOTIONAL_ZERO ||
           (float)fabs(Z - o.Z) > DELTA_NOTIONAL_ZERO;
}
#pragma pack(push, 1)
class CTCLook { public:
    void*               __vftable;              // +0x00
    CThing*             ParentThing;            // +0x04
    unsigned char       _pad08[0x10 - 0x08];
    CThingCreatureBase* PParentCreature;        // +0x10
    unsigned char       _pad14[0x1c - 0x14];
    float               RecoveryAngleToLookAtXY;   // +0x1c
    float               RecoveryAngleToLookAtYZ;   // +0x20
    float               BodyAngleXY;            // +0x24
    float               BodyAngleYZ;            // +0x28
    float               HeadAngleRelToBodyXY;   // +0x2c
    float               HeadAngleRelToBodyYZ;   // +0x30
    unsigned char       _pad34[0xa0 - 0x34];
    bool                TargetAcquired;         // +0xa0 (PDB +0xa4)
    C3DVector           CachedHeadPos;          // +0xa1 (PDB +0xa5)
    FABLE_FORCEINLINE C3DVector GetHeadPos() const
    {
        if (CTCAIScratchpad::CheapHeadLooking)
            return PParentCreature->GetHeadPos(false);
        return CachedHeadPos;
    }
private:
    void ChangeEyeAngles(float xy, float yz);   // 0x00752200
    void SetEyesLooking(const C3DVector& pos);
};
#pragma pack(pop)

void CTCLook::SetEyesLooking(const C3DVector& pos)
{
    if (IS_THING_ALIVE(PParentCreature)) {
        float headXY = WrapAngle(ParentThing->GetPhysicsTC()->GetFacingAngleXY() + HeadAngleRelToBodyXY);
        float headYZ = WrapAngle(ParentThing->GetPhysicsTC()->GetFacingAngleYZ() + HeadAngleRelToBodyYZ);
        C3DVector headPos = GetHeadPos();
        float eyeXY, eyeYZ;
        if (pos != headPos) {
            eyeXY = GFGetSignedAngleDifference(headXY, GFGetAngleXYTo(headPos, pos));
            eyeYZ = GFGetSignedAngleDifference(headYZ, GFGetAngleYZTo(headPos, pos));
        } else {
            eyeXY = GFGetSignedAngleDifference(headXY, RecoveryAngleToLookAtXY);
            eyeYZ = GFGetSignedAngleDifference(headYZ, RecoveryAngleToLookAtYZ);
        }
        ChangeEyeAngles(eyeXY, eyeYZ);
    }
}