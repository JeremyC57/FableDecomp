// CCountedPointer<NParticleEngine::CPSCSplineBase::CSplinePosParamData>::Reset(T* data) -- drop the shared count block (destroying the data on the last reference), then adopt data with a fresh block
// Leaf: ?Reset@?$CCountedPointer@VCSplinePosParamData@CPSCSplineBase@NParticleEngine@@@@QAEXPAVCSplinePosParamData@CPSCSplineBase@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B23170, oracle length 103 bytes, thiscall `ret 4`. Stores DeleteData 0x00B230E0.
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: mov eax,[esp+8] ; test eax,eax ; mov dword ptr [esi+4],0 ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; Z: pop esi ; ret 4
// Names (wfr3 C03 u3): T = NParticleEngine::CPSCSplineBase::CSplinePosParamData (both PDBs: CPSCSplineBase::SplinePosParamData is
//   CCountedPointer<CSplinePosParamData> at +0x2c), the T of the stored deleter 0x00B230E0 (its own row's self
//   ?DeleteData@?$CCountedPointer@VCSplinePosParamData@CPSCSplineBase@NParticleEngine@@@@SIXPAX@Z); the tracker's PDB spelling for this address is
//   ?Reset@?$CCountedPointer@VCSplinePosParamData@CPSCSplineBase@NParticleEngine@@@@QAEXPAVCSplinePosParamData@CPSCSplineBase@NParticleEngine@@@Z.
//   Was the stand-in CCountedPointer_00b230e0::Reset(void*) with a row-local count block and the free deleter Destroy_00b230e0.
// Form: the explicit instantiation of engine/CCountedPointer.h's default Reset(T*) (the landed 0x00836580 recipe, the same 103-byte body);
//   FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row 0x00B230E0;
//   engine/CPSCSplineBase.h's FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS view only declares the nested class (no STLport, NF462).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS
#include "engine/CCountedPointer.h"
#include "engine/CPSCSplineBase.h"
template void CCountedPointer<NParticleEngine::CPSCSplineBase::CSplinePosParamData>::Reset(NParticleEngine::CPSCSplineBase::CSplinePosParamData*);
