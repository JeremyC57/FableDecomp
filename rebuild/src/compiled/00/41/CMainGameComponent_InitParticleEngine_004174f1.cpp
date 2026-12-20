// Leaf: ?InitParticleEngine@CMainGameComponent@@IAEXXZ
// Caller edit (LF6_CPCALL_1, ruling R4b): FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR declares the counted-pointer (T*) constructor only, so this
//   TU calls the home row 0x0041956C (as retail does) and no longer emits its own pick-any copy of it (65 bytes: this frame-pointer
//   TU's `optimize("y", off)` gave the copy a push ebp / mov ebp,esp frame; retail's home is the 62-byte FPO body). The leaf is unchanged.
// CMainGameComponent::InitParticleEngine() -- start the particle engine: initialise it, give it the game's environment-interaction object (a new counted object holding the world), and open the "PARTICLE_MAIN" bank of its emitter database
// Naming (PLAN3 kit V01): the environment-interaction object is CParticleEnvironmentInteraction (RTTI at vtable 0x0122ED8C; Ego_r.pdb
//   ??_7CParticleEnvironmentInteraction@@6B@, ctor (const CWorld&), member PWorld +0x04); was the made-up CGameEnvironmentInteraction.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pInfo->Info are the header CCountedPointer's (same offsets).
// Naming wave 35c (caller respell): calls 0x00AEAAE0 as NParticleEngine::GetParticleEmitterDatabase() (?GetParticleEmitterDatabase@NParticleEngine@@YIAAVCParticleEmitterDatabase@1@XZ, FableWin.pdb + Ego_r.pdb); the database class is NParticleEngine::CParticleEmitterDatabase, so its OpenBank is FableWin.pdb ?OpenBank@CParticleEmitterDatabase@NParticleEngine@@QAEXABVCCharString@@@Z (was GetEmitterDatabase() returning a global struct).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004174F1, length 119 bytes. Frame-pointer size TU: `#pragma optimize("y", off)` + `("s", on)`.
// Callees: NParticleEngine::Initialise @ 0x00AEBE20 (`__fastcall`), operator new @ 0x00BFEA1A (0x24 bytes; the inline constructor stores
//   vtable 0x0122ED8C and the world at +4), CCountedPointer(T*) @ 0x0041956C, its copy constructor @ 0x00418FBC (the by-value argument
//   built in its slot), NParticleEngine::SetEnvironmentInteraction(CCountedPointer<CAEnvironmentInteraction>) @ 0x00AEAB20 (`__fastcall`,
//   callee-cleaned 8-byte argument), CCharString(const char*, long) @ 0x0099EBF0 ("PARTICLE_MAIN" @ 0x0122DAEC), the emitter-database
//   getter @ 0x00AEAAE0 (returns the global 0x013D2E14; manifest label GFGetPreMainMemoryUsed is a byte-twin),
//   CParticleEmitterDatabase::OpenBank(const CCharString&) @ 0x00AE8980, ~CCharString @ 0x0099EAE0, ~CCountedPointer @ 0x004191C1.
// Layout: CMainGameComponent world pointer at +0x24 (retail).
// Shape: the bank name is a NAMED CCharString local (`lea eax,[ebp-4] ; push eax` after the constructor; a bare temporary pushes the
//   constructor's eax), destroyed before the counted pointer.
#pragma optimize("y", off)
#pragma optimize("s", on)
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A
class CCharString { public:
    void* m_pStringData;
    CCharString(const char* text, long length);    // 0x0099EBF0
    ~CCharString();                                // 0x0099EAE0
};
class CWorld;
namespace NParticleEngine {
class CAEnvironmentInteraction { public:
    virtual void v00();
};
}
struct CParticleEnvironmentInteraction : NParticleEngine::CAEnvironmentInteraction {   // RTTI .?AVCParticleEnvironmentInteraction@@ (vtable 0x0122ED8C; Ego_r.pdb, 0x24 bytes)
    CWorld*       PWorld;                          // +0x04
    unsigned char _pad08[0x1c];                    // +0x08 WindVelocity, WindActive, CameraPos (not touched here)
    CParticleEnvironmentInteraction(const CWorld& world) : PWorld(const_cast<CWorld*>(&world)) { }   // Ego_r.pdb ??0CParticleEnvironmentInteraction@@QAE@ABVCWorld@@@Z (inline here)
    virtual void v00();
};
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR   // R4b: the (T*) constructor is its own row 0x0041956C (retail calls it); no copy here
#include "engine/CCountedPointer.h"
namespace NParticleEngine {
class CParticleEmitterDatabase { public:
    void OpenBank(const CCharString& name);        // 0x00AE8980
};
void __fastcall Initialise();                                                         // 0x00AEBE20
void __fastcall SetEnvironmentInteraction(CCountedPointer<CAEnvironmentInteraction> interaction);   // 0x00AEAB20
CParticleEmitterDatabase& __fastcall GetParticleEmitterDatabase();                    // 0x00AEAAE0
}
class CMainGameComponent { public:
    unsigned char _pad00[0x24];
    CWorld*       m_pWorld;                        // +0x24
    protected:
    void InitParticleEngine();
    public:
};
void CMainGameComponent::InitParticleEngine()
{
    NParticleEngine::Initialise();
    CCountedPointer<NParticleEngine::CAEnvironmentInteraction> interaction(new CParticleEnvironmentInteraction(*m_pWorld));
    NParticleEngine::SetEnvironmentInteraction(interaction);
    CCharString bankName("PARTICLE_MAIN", -1);
    NParticleEngine::GetParticleEmitterDatabase().OpenBank(bankName);
}