// CTCLook::GetAnglesFromBodyToPos(const C3DVector& pos, bool unused, float& angleXY, float& angleYZ) const -- the XY / YZ angle differences from the body facing to the direction head->pos, or to the recovery angles when there is no live parent creature or pos is the head position
// Leaf: ?GetAnglesFromBodyToPos@CTCLook@@ABEXABVC3DVector@@_NAAM2@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00751C70, length 297 bytes (+ int3 padding), `ret 10h`; the second argument
// (a bool, FableWin.pdb ?GetAnglesFromBodyToPos@CTCLook@@ABEXABVC3DVector@@_NAAM2@Z) is never read (its slot homes the
// XY angle across the second call).
// Callees: the physics TC's GetFacingAngleXY / GetFacingAngleYZ (virtual slots 63 / 64, +0xFC / +0x100),
// CThingCreatureBase::GetHeadPos(bool) @ 0x00661B40 (C3DVector by hidden pointer), AngleBetweenPositions @ 0x00661540 and
// the YZ twin @ 0x00754E70 (`__fastcall` (from, to), float), AngleDifference @ 0x00A441E0 (`__stdcall`, float).
// Globals: CTCAIScratchpad::CheapHeadLooking 0x013BAE1B, 1e-4f 0x0129BA3C.
// Shape: IS_THING_ALIVE is the template helper taking `T* const&` (retail tests the pointer in eax and re-reads the member
// into ecx for the call; a macro or by-value helper keeps it in ecx), CTCLook::GetHeadPos (0x00751B30) is inlined
// (__forceinline: creature query or the cached copy through the user copy ctor), the three-axis tolerance test is an
// || chain with a shared false exit, and both arms end in the same AngleDifference(bodyYZ, target) tail.
// Layout (retail, as the landed GetHeadPos 0x00751B30): ParentThing +0x04 (PhysicsTC +0x60), PParentCreature +0x10,
// RecoveryAngleToLookAt XY/YZ +0x1c/+0x20, CachedHeadPos +0xa1 (packed, PDB +0xa5). No engine header for CTCLook.
#include "fable_compiler.h"
#include <math.h>
#pragma intrinsic(fabs)

#include "engine/C3DVector.h"

#define FILL10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); \
    virtual void v##n##8(); virtual void v##n##9();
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

float __fastcall GFGetAngleXYTo(const C3DVector& from, const C3DVector& to);     // 0x00661540; NF296: PDB name, was AngleBetweenPositions
// NF95 (2026-11-19, q11255): Ego_r.pdb 0x00767040 / FableWin.pdb 0x025B0370 ?GFGetAngleYZTo@@YIMABVC3DVector@@0@Z (its landed self row
//   and caller 0x00753E90 use it); was the stand-in AngleYZBetweenPositions.
float __fastcall GFGetAngleYZTo(const C3DVector& from, const C3DVector& to);   // 0x00754E70
float __fastcall GFGetSignedAngleDifference(float a, float b);                                      // 0x00A441E0; NF303: PDB name, was __stdcall AngleDifference
// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE1B binds ?CheapHeadLooking@CTCAIScratchpad@@2_NA (was the descriptive g_bQueryCreatureHeadPos): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
extern const float DELTA_NOTIONAL_ZERO;     // 0x0129BA3C (1e-4f)

#pragma pack(push, 1)
class CTCLook { public:
    void*               __vftable;              // +0x00
    CThing*             ParentThing;            // +0x04
    unsigned char       _pad08[0x10 - 0x08];
    CThingCreatureBase* PParentCreature;        // +0x10
    unsigned char       _pad14[0x1c - 0x14];
    float               RecoveryAngleToLookAtXY;   // +0x1c
    float               RecoveryAngleToLookAtYZ;   // +0x20
    unsigned char       _pad24[0xa0 - 0x24];
    bool                TargetAcquired;         // +0xa0 (PDB +0xa4)
    C3DVector           CachedHeadPos;          // +0xa1 (PDB +0xa5)
    FABLE_FORCEINLINE C3DVector GetHeadPos() const
    {
        if (CTCAIScratchpad::CheapHeadLooking)
            return PParentCreature->GetHeadPos(false);
        return CachedHeadPos;
    }
    private:
    void GetAnglesFromBodyToPos(const C3DVector& pos, bool unused, float& angleXY, float& angleYZ) const;
    public:
};
#pragma pack(pop)

void CTCLook::GetAnglesFromBodyToPos(const C3DVector& pos, bool unused, float& angleXY, float& angleYZ) const
{
    float bodyXY = ParentThing->GetPhysicsTC()->GetFacingAngleXY();
    float bodyYZ = ParentThing->GetPhysicsTC()->GetFacingAngleYZ();
    if (IS_THING_ALIVE(PParentCreature)) {
        C3DVector headPos = GetHeadPos();
        if ((float)fabs(pos.X - headPos.X) > DELTA_NOTIONAL_ZERO || (float)fabs(pos.Y - headPos.Y) > DELTA_NOTIONAL_ZERO ||
            (float)fabs(pos.Z - headPos.Z) > DELTA_NOTIONAL_ZERO) {
            float xy = GFGetAngleXYTo(headPos, pos);
            float yz = GFGetAngleYZTo(headPos, pos);
            angleXY = GFGetSignedAngleDifference(bodyXY, xy);
            angleYZ = GFGetSignedAngleDifference(bodyYZ, yz);
            return;
        }
    }
    angleXY = GFGetSignedAngleDifference(bodyXY, RecoveryAngleToLookAtXY);
    angleYZ = GFGetSignedAngleDifference(bodyYZ, RecoveryAngleToLookAtYZ);
}