// Leaf: ?InitialiseMovementSpeed@CThingCreatureBase@@QAEXAAMABVCCharString@@@Z
// CThingCreatureBase::InitialiseMovementSpeed(float& speed, const CCharString& animName) -- an unset speed (0) of a creature carrying TC 90 becomes the named animation's movement distance per second: (|MovementVector| * 0.01) / (Duration * frames per second)
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retry 10b (statement-permutation sweep): the scaled distance is computed BEFORE the duration local is read; that order
// spills it with retail's `fstp [esp+10h] ; fld [esp+10h]` (duration first kept it with one `fst`).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00663510, length 181 bytes, `ret 8`.
// Callees: CThingCreatureBase::GetAnimFromName(const CCharString&, long) @ 0x00662A00, CThing::PeekWorld @ 0x004C7AB0, the main
//   mesh bank's GetAnimation(long) @ 0x00A242C0.
// Globals/pool: CMainGameComponent::GetConstantFPS() @ 0x01375550 (long, `fild`), 0x0122DEDC = 0.0f, 0x01230A5C = 0.01f.
// Identity: engine_api.tsv / Ego_r.pdb `InitialiseMovementSpeed(float*, CCharString*)` on CThingCreatureBase.
// Layout: retail CThing interface bitset +0x20 (TC 90 = word +0x28 bit 26); C3DAnimationInfo Duration +0x10,
//   MovementVector +0x18; CWorld PMainMeshBank +0x3c.
// Shape: the landed GetAnimMovementDistance / GetAnimDuration (0x006627A0 / 0x006627F0) bodies inlined on one
//   GetAnimation result: the duration copies as a dword into the dead argument slot, the magnitude is the by-value
//   Magnitude(x, y, z) helper (Z, Y, X loads, `fstp st(3)` cleanup); the HasTC probe is the raw bitset test.
#include <math.h>

inline float Magnitude(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }

class C3DVector { public:
    float X, Y, Z;
    float Length() const { return Magnitude(X, Y, Z); }
};

class C3DAnimationInfo { public:
    unsigned char _pad[0x10];
    float     Duration;                        // +0x10
    float     NonLoopingDuration;              // +0x14
    C3DVector MovementVector;                  // +0x18
    float     Rotation;                        // +0x24
};

class CMeshDataBank {
public:
    C3DAnimationInfo const* PeekAnimation(unsigned long a0) const;   // 0x00A242C0 (Ego_r.pdb ?PeekAnimation@CMeshDataBank@@QBEPBVC3DAnimationInfo@@K@Z)
private:    // 0x00A242C0
};

class CWorld { public:
    unsigned char _pad[0x3c];
    CMeshDataBank* PMainMeshBank;              // +0x3c
};

class CCharString;
class CAnimationEntry { public:
    long AnimIndex;                            // +0x00
};

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long UsingComponents[9];          // +0x20 bitset<274>
protected:
    const CWorld& PeekWorld() const;           // 0x004C7AB0
public:
};

class CThingCreatureBase : public CThing { public: CAnimationEntry const& GetAnimFromName(CCharString const&, long) const; public:
protected:
    void InitialiseMovementSpeed(float& speed, const CCharString& animName) const;
};

void CThingCreatureBase::InitialiseMovementSpeed(float& speed, const CCharString& animName) const
{
    if (speed == 0.0f && (UsingComponents[90 >> 5] & (1UL << (90 & 31)))) {
        CAnimationEntry* entry = ((CAnimationEntry*)&this->GetAnimFromName(animName, 0));
        CMeshDataBank* bank = PeekWorld().PMainMeshBank;
        C3DAnimationInfo* info = ((C3DAnimationInfo*)((CMeshDataBank*)bank)->PeekAnimation(entry->AnimIndex));
        float distance = info->MovementVector.Length() * 0.01f;
        float duration = info->Duration;
        if (distance > 0.0f && duration > 0.0f)
            speed = distance / (duration * CMainGameComponent::GetConstantFPS());
    }
}