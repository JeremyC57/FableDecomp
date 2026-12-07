// CTCDParticleEmitter::OnCreate() -- mark a dependent emitter's thing as not game-state persisted, clear the attachments, then create the particle emitter at the thing's position; if the manager cannot create it yet, wait ~0.9 s for the particle to load, keeping the creation parameters
// Leaf: ?OnCreate@CTCDParticleEmitter@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E13E0, 251 bytes (+ int3 padding), plain `ret`.
// Callees: CThing::SetThingScanInclusion(bool) @ 0x004C9C10, CTCDParticleEmitter::ClearAttachments @ 0x006E0AF0,
//   CThing::GetPos @ 0x004C73D0, NParticleEngine::GetParticleEmitterManager @ 0x00AEAAF0 (__fastcall; manifest "GFGetPreMainMemoryUsed"
//   is a byte twin), CParticleEmitterManager::CreateEmitter(long, const C3DVector&, bool, const CRightHandedSet&) @
//   0x00AEB6D0, SetPEmitter @ 0x006E1080, __ftol2 @ 0x00BFEA70, operator new @ 0x00BFEA1A, CParticleCreationParameters(
//   long, const CRightHandedSet&) @ 0x006E25C0, CCountedPointer<CParticleCreationParameters>::Reset @ 0x006E2710.
// Globals: the particles-enabled flag @ 0x01375754, CMainGameComponent::GetConstantFPS() @ 0x01375550, the identity CRightHandedSet @
//   0x01380104 (descriptive names), 0.9f @ 0x0125FEDC.
// Layout = Ego_r.pdb CTCDParticleEmitter (matches retail): ParentThing +0x04, ParticleTypeID +0x10,
//   FramesLeftToWaitForParticleToCreate +0x38, PCreationParameters +0x3c, the flag bits of +0x44
//   (WaitingForParticleToLoad 0, ForceParticleToLoad 1, IndependantObject 2).
// Shape: the parent thing is a named local read before the orientation (its `mov ecx,[esi+4]` precedes the bit read;
//   read inline in the call it is loaded after the force bit and the type before GetPos); the orientation is a
//   named identity CRightHandedSet (six immediate stores interleaved with the argument
//   pushes); CreateEmitter's arguments evaluate right to left (the set, the force bit, GetPos, the type) before
//   the manager getter; the new creation record is `p = new T(..)` handed to Reset (the null arm pushes eax=0).
// Naming (NF198, 2026-11-20, q11973): 0x004C9C10 is CThing::SetThingScanInclusion (Ego_r.pdb 0x004CB6B0 + FableWin.pdb 0x01CF8070
//   ?SetThingScanInclusion@CThing@@QAEX_N@Z; it sets IncludeInThingScans, bit 2 of +0x91, then calls UpdateThingScanInclusion): the local
//   CThing member was the stand-in SetAsGameStatePersisted_004c9c10 (respelled in place).
#include "engine/C3DVector.h"
class CRightHandedSet { public:
    C3DVector Up;
    C3DVector Forward;
    CRightHandedSet(const C3DVector& up, const C3DVector& forward)
        : Up(up.X, up.Y, up.Z), Forward(forward.X, forward.Y, forward.Z) { }
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
extern bool g_bParticlesEnabled;                // 0x01375754
extern const CRightHandedSet g_IdentityRHSet;   // 0x01380104
class CThing { public:
    void SetThingScanInclusion(bool include);      // 0x004C9C10
    const C3DVector& GetPos() const;       // 0x004C73D0
};
// NF158 (q4754): in-place respells of the row's existing local model (same class token, now `class` in its PDB namespace).
//   0x00AEAAF0 is Ego_r.pdb / FableWin.pdb ?GetParticleEmitterManager@NParticleEngine@@YIAAVCParticleEmitterManager@1@XZ (free
//   __fastcall, reference return; was the stand-in static CParticleEmitterManager::Get()); 0x00AEB6D0 is Ego_r.pdb 0x00AAF9C0 /
//   FableWin.pdb 0x02EF5EF0 ?CreateEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@JABVC3DVector@@_NABVCRightHandedSet@@@Z
//   (the spelling the landed 0x00643D8C binds).
namespace NParticleEngine {
class CParticleEmitter;
class CParticleEmitterManager { public:
    CParticleEmitter* CreateEmitter(long handle, const C3DVector& position, bool force,
                                    const CRightHandedSet& orientation);   // 0x00AEB6D0
};
CParticleEmitterManager& FABLE_FASTCALL GetParticleEmitterManager();   // 0x00AEAAF0
}
struct CParticleCreationParameters {            // 0x4c bytes
    unsigned char _body[0x4c];
    CParticleCreationParameters(long particleID, const CRightHandedSet& rhs);   // 0x006E25C0
};
struct CCreationParametersPointer {             // CCountedPointer<CTCDParticleEmitter::CParticleCreationParameters>
    CParticleCreationParameters* Data;
    void* Info;
    void Reset(CParticleCreationParameters* object);   // 0x006E2710
};
// NF486 class port (2026-11-29, R484-5 via the direct base / R483-1): the base is the shared CTCDriverBase (its engine header under the landed
// define block below, copied from the landed includer 00/77/CTCDExperienceOrb_CTCDExperienceOrb_00779cd0.cpp). CTCDParticleEmitter stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCDriverBase.h"

class CTCDParticleEmitter : public CTCDriverBase  {
    unsigned char _pad_0xc[0x10 - 0xc];   // NF486: the derived model's bytes from the end of its bases
 public:
    long ParticleTypeID;                        // +0x10
    unsigned char _pad14[0x38 - 0x14];          // PEmitter .. DieOffTimer
    long FramesLeftToWaitForParticleToCreate;   // +0x38
    CCreationParametersPointer PCreationParameters;   // +0x3c
    bool WaitingForParticleToLoad : 1;          // +0x44 bit 0
    bool ForceParticleToLoad : 1;               // bit 1
    bool IndependantObject : 1;                 // bit 2
    bool ParticleCreationDisabled : 1;
    bool ResetEmitterPosition : 1;
    bool ResetEmitterOrientation : 1;
    bool AttachedToCamera : 1;
    bool Moving : 1;
    protected: void ClearAttachments();         // 0x006E0AF0 (protected: Ego_r 0x005351A0 + FableWin ?ClearAttachments@CTCDParticleEmitter@@IAEXXZ; BEH37 uDT R522-7)
    public:
    private:
    void SetPEmitter(NParticleEngine::CParticleEmitter* emitter);
    public:
   // 0x006E1080
    void OnCreate();
};

void CTCDParticleEmitter::OnCreate()
{
    if (!IndependantObject)
        ParentThing->SetThingScanInclusion(false);
    ClearAttachments();
    if (g_bParticlesEnabled && ParticleTypeID) {
        CThing* thing = ParentThing;
        CRightHandedSet orientation(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f));
        NParticleEngine::CParticleEmitter* emitter = NParticleEngine::GetParticleEmitterManager().CreateEmitter(
            ParticleTypeID, thing->GetPos(), ForceParticleToLoad, orientation);
        if (emitter) {
            SetPEmitter(emitter);
            return;
        }
        WaitingForParticleToLoad = true;
        FramesLeftToWaitForParticleToCreate = (long)(CMainGameComponent::GetConstantFPS() * 0.9f);
        PCreationParameters.Reset(new CParticleCreationParameters(ParticleTypeID, g_IdentityRHSet));
    }
}