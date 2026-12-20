// CCountedPointer<NParticleEngine::CAEnvironmentInteraction>::CCountedPointer(NParticleEngine::CAEnvironmentInteraction* data) -- adopt data: a fresh count block (count 1, the per-type deleter, the object) when data is set
// Leaf: ??0?$CCountedPointer@VCAEnvironmentInteraction@NParticleEngine@@@@QAE@PAVCAEnvironmentInteraction@NParticleEngine@@@Z
// Inline-budget: #pragma optimize("s",on) -- kept from the HEAD row (not new in this kit): retail emits the size-optimised 62-byte body in a packed size TU; the /O2 instantiation is 78 bytes (as LF2_CPTRCTOR_1), so the TU keeps its size mode.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0041956C, oracle length 62 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax,[esp+4] ; test eax,eax ; push esi ; mov esi,ecx ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset DeleteData ; mov [eax+8],ecx ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; Z: mov dword ptr [esi+4],0 ; mov eax,esi ; pop esi ; ret 4
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x018AB4DA (one PDB set) ??0?$CCountedPointer@VCAEnvironmentInteraction@NParticleEngine@@@@QAE@PAVCAEnvironmentInteraction@NParticleEngine@@@Z; the retail callers bind 0x0041956C under it
//   (link probe wrong binding: they bound the pick-any copy in 0x004174F1). Was a local {object, count block} stand-in constructor.
// Form: the in-class (T*) constructor of the shared engine/CCountedPointer.h, explicitly instantiated (pick-any like every other instance of the
//   template), as the LF2_CPTRCTOR_1 rows. FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter DeleteData (0x00419086, a landed
//   row under its PDB spelling) an external; T is only declared.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NParticleEngine { class CAEnvironmentInteraction; }
#pragma optimize("s",on)
template CCountedPointer<NParticleEngine::CAEnvironmentInteraction>::CCountedPointer(NParticleEngine::CAEnvironmentInteraction* data);
