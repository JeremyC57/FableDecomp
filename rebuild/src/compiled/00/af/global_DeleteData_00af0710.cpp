// CCountedPointer<NParticleEngine::CParticleSystem>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded,
//   through the particle system's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF0710: a static __fastcall member (data in ecx), `test ecx,ecx; je; mov eax,[ecx]; push 1; call [eax]; ret`.
// Identity (NF504 item 2, R497-1 object order and size; was the stand-in free function ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z):
//   FableWin.pdb ?DeleteData@?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@SIXPAX@Z is Debug\particle_emitter.obj proc 96 (the
//   NParticleEngine::CParticleEmitter object); Ego_r.pdb Release\particle_emitter.obj proc 40 is CCountedPointer<NParticleEngine::CParticleSystem>::
//   DeleteData, right after DatabaseClone / SetUpdateParameters (procs 37-38) and before CEnginePrimitiveParticleGroup's ctor (41), as retail
//   0x00AF0650 / 0x00AF0610 -> 0x00AF0710 -> 0x00AF08D0. CCountedPointer<CGuiVarTransferBase>::DeleteData (the other binder spelling, 0x00AEEF40)
//   is thing.obj in both PDBs and grades 8 v 11 bytes here (NF503 fold503).
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on the polymorphic engine/CParticleSystem.h (CBaseClass base, virtual
//   destructor); the explicit instantiation emits the COMDAT (as 0x00AF5CD0).
#include "fable_string.h"                   // CCharString (the header's Name member)
class CPersistContext;                      // the header's DatabaseSerialise parameters (declared by its includers)
namespace NParticleEngine { class CEmitterDatabaseSerialiseInfo; }
#include "engine/CParticleSystem.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NParticleEngine::CParticleSystem>::DeleteData(void*);
