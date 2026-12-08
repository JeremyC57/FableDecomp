// CCountedPointer<NCreatureMode::CModeJackOfBladesFlash>::CCountedPointer(T*) -- adopt the mode: null-checked count block {1, DeleteData, object}
// Leaf: ??0?$CCountedPointer@VCModeJackOfBladesFlash@NCreatureMode@@@@QAE@PAVCModeJackOfBladesFlash@NCreatureMode@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C3260, oracle length 78 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax,[esp+4] ; test eax,eax ; push esi ; mov esi,ecx ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ;
//   je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset DeleteData ; mov [eax+8],ecx ; mov [esi+4],eax ; mov eax,esi ; pop esi ;
//   ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; Z: mov dword ptr [esi+4],0 ; mov eax,esi ; pop esi ; ret 4
//   (the same bytes as the landed CCountedPointer<CTCCreatureModeManager::CModeBase> ctor 0x00718A00 but for the deleter address).
// Identity: FableWin.pdb 0x02A145E0 ??0?$CCountedPointer@VCModeJackOfBladesFlash@NCreatureMode@@@@QAE@PAVCModeJackOfBladesFlash@NCreatureMode@@@Z (one PDB;
//   Ego_r keeps CCountedPointer's (T*) ctor inline); its caller CCreatureAction_JackFlash::FinishAction 0x008C0C00 news the 0x98-byte mode, calls
//   the mode ctor 0x008D7E60 and then this. The stored deleter 0x008C2D70 (`test ecx,ecx; je; mov eax,[ecx]; push 1; call [eax]; ret`, the
//   polymorphic delete) is FableWin.pdb ?DeleteData@?$CCountedPointer@VCModeJackOfBladesFlash@NCreatureMode@@@@SIXPAX@Z (one PDB).
// Respell (agent BEH65, run uJF): was the stand-in CCountedPointer_008c2d70::CCountedPointer_008c2d70(void*) with a row-local count block and the free
//   deleter Destroy_008c2d70; now the 0x00718A00 form: the explicit instantiation of engine/CCountedPointer.h's (T*) constructor (default body),
//   FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaving the stored deleter an external reference to 0x008C2D70.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NCreatureMode { class CModeJackOfBladesFlash; }
template CCountedPointer<NCreatureMode::CModeJackOfBladesFlash>::CCountedPointer(NCreatureMode::CModeJackOfBladesFlash*);
