// NCreatureMode::CModeStrafe::GetMovementSpeed(const C3DVector&, const C3DVector&, EMovementType) const -- the per-frame speed of the strafe animation chosen for this direction: its movement distance over its duration, divided by the frame rate
// Leaf: ?GetMovementSpeed@CModeStrafe@NCreatureMode@@UBEMABVC3DVector@@0W4EMovementType@@@Z
// Name fix (NF380): 0x00A23CE0 reads +0x14 = C3DAnimationInfo::NonLoopingDuration (Ego_r layout: Duration +0x10); Ego_r GetMovementSpeed calls GetNonLoopingDuration (was GetDuration).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E9110, 123 bytes (+ int3 padding), `ret 0Ch`; CModeStrafe vtable slot 7.
// Callees: GetStrafeAnimationName @ 0x008E8E50 (a same-file free __fastcall returning CCharString by value: the return slot
//   in ecx, the first vector in edx, `ret 8`; label "GetStrafeAnimationName" in ghidra_out), CThingCreatureBase::GetAnimFromName
//   @ 0x00662A00, CMeshDataBank::PeekAnimation @ 0x00A242C0, C3DAnimationInfo::GetNonLoopingDuration @ 0x00A23CE0 (manifest
//   "DrawGetSeaLevel" is propagated), CThingCreatureBase::GetAnimMovementDistance @ 0x006627A0, ~CCharString @ 0x0099EAE0.
// Name: FableWin.pdb `?GetMovementSpeed@CModeStrafe@NCreatureMode@@UBEMABVC3DVector@@0W4EMovementType@@@Z` (slot 7).
// Globals: CMainGameComponent::Get() 0x013B86A0 (world +0x24, the world's main mesh bank +0x3c: CThing::PeekWorld inlined),
//   CMainGameComponent::GetConstantFPS() 0x01375550 (long).
// Shape: the name temporary takes the dead third-parameter slot; the bank is a named local fetched before the creature;
//   the animation index is a named local (edi, used twice); `speed / fps` with `speed` a named float.
class CCharString { public:
    void* PStringData;
    ~CCharString();                        // 0x0099EAE0
};

#include "engine/C3DVector.h"
enum EMovementType { MOVEMENT_TYPE_0 };

// Naming (NF481 gen): 0x008E8E50 ?GetStrafingAnimationName@NCreatureMode@@YI?AVCCharString@@ABVC3DVector@@0W4EMovementType@@@Z (was ?GetStrafeAnimationName@@YI?AVCCharString@@ABVC3DVector@@0W4EMovementType@@@Z, FREE)
class C3DVector;  // NF481: forward declaration
namespace NCreatureMode { CCharString __fastcall GetStrafingAnimationName(C3DVector const &, C3DVector const &, EMovementType); }  /* NF481: PDB declaration (bodiless, r3) */   // 0x008E8E50

class C3DAnimationInfo { public:
    float GetNonLoopingDuration() const;             // 0x00A23CE0
};
class CMeshDataBank { public:
    const C3DAnimationInfo* PeekAnimation(unsigned long index) const;   // 0x00A242C0
};
class CWorld { public:
    unsigned char  _pad00[0x3c];
    CMeshDataBank* PMainMeshBank;          // +0x3c
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
private:
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad00[0x24];
    CWorld*       World;                   // +0x24
};

class CAnimationEntry { public:                   // Ego_r.pdb CAnimationEntry (0x10)
    long BankIndex;                        // +0
    unsigned char _rest[0xc];
};
// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00662A00 ?GetAnimFromName@CThingCreatureBase@@QBEABVCAnimationEntry@@ABVCCharString@@J@Z (was ?GetAnimFromName@CThingCreatureBase@@QAEPAVCAnimationEntry@@ABVCCharString@@J@Z)
class CThingCreatureBase { public:
    CAnimationEntry const& GetAnimFromName(CCharString const&, long) const;   // 0x00662A00
    float GetAnimMovementDistance(long animIndex) const;                    // 0x006627A0
    static const CWorld& PeekWorld() { return *CMainGameComponent::Get()->World; }
};

struct CModeBase {                         // CTCCreatureModeManager::CModeBase, retail 0x1c
    virtual void v00();
    CThingCreatureBase* ParentThing;       // +0x04
    unsigned char       _body[0x14];
};

namespace NCreatureMode {
struct CModeStrafe : CModeBase {
    virtual float GetMovementSpeed(const C3DVector& a, const C3DVector& b, EMovementType type) const;
};
}

float NCreatureMode::CModeStrafe::GetMovementSpeed(const C3DVector& a, const C3DVector& b, EMovementType type) const
{
    CCharString name = NCreatureMode::GetStrafingAnimationName(a, b, type);
    CMeshDataBank* bank = CThingCreatureBase::PeekWorld().PMainMeshBank;
    CThingCreatureBase* creature = ParentThing;
    long animIndex = const_cast<CAnimationEntry*>(reinterpret_cast<const CAnimationEntry*>(&creature->GetAnimFromName(name, 0)))->BankIndex;
    float duration = bank->PeekAnimation(animIndex)->GetNonLoopingDuration();
    float speed = creature->GetAnimMovementDistance(animIndex) / duration;
    return speed / (float)CMainGameComponent::GetConstantFPS();
}