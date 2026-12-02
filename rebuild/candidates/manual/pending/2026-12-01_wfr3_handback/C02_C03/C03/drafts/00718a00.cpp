// CCountedPointer<CTCCreatureModeManager::CModeBase>::CCountedPointer(T*) -- adopt the mode: null-checked count block {1, DeleteData, object}
// Leaf: ??0?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@QAE@PAVCModeBase@CTCCreatureModeManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00718A00, oracle length 78 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax,[esp+4] ; test eax,eax ; push esi ; mov esi,ecx ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; Z: mov dword ptr [esi+4],0 ; mov eax,esi ; pop esi ; ret 4
// Names (wfr3 C03 u1): the PDB spelling FableWin.pdb ??0?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@QAE@PAVCModeBase@CTCCreatureModeManager@@@Z
//   is the one the landed caller 0x008C1900 already binds at this address (engine/CCountedPointer.h names 0x00718A00 for it, chunk 764); the stored
//   deleter 0x007180B0 is ?DeleteData@?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@SIXPAX@Z (its own row's self). Was the stand-in
//   CCountedPointer_007180b0::CCountedPointer_007180b0(void*) with a row-local count block and the free deleter Destroy_007180b0.
// Form: the explicit instantiation of engine/CCountedPointer.h's (T*) constructor (default body: test the argument, the block re-reads Data
//   through `this`, a failed new leaves Info 0), the landed 0x00836580 recipe; FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the
//   stored deleter an external reference to its owner row 0x007180B0.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS   // names only CModeBase: no STLport, so no libcp .drectve line (NF462)
#include "engine/CCountedPointer.h"
#include "engine/CTCCreatureModeManager.h"
template CCountedPointer<CTCCreatureModeManager::CModeBase>::CCountedPointer(CTCCreatureModeManager::CModeBase*);
