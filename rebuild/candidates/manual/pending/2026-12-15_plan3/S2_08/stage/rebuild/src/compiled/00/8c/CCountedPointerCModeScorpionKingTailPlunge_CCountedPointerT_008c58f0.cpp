// CCountedPointer<NCreatureMode::CModeScorpionKingTailPlunge>::CCountedPointer(NCreatureMode::CModeScorpionKingTailPlunge* data) -- adopt the object: null-checked count block with the per-type destroy function
// Leaf: ??0?$CCountedPointer@VCModeScorpionKingTailPlunge@NCreatureMode@@@@QAE@PAVCModeScorpionKingTailPlunge@NCreatureMode@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C58F0, oracle length 78 bytes.
// Name fix (PLAN3 S2_08, one PDB: FableWin.pdb Debug\combat_action_scorpion.obj proc 78, as the landed FinishAction row binds it): was the
//   stand-in CCountedPointer_008c57e0(void*) with a local count-block model. Now engine/CCountedPointer.h's (T*) constructor, explicitly
//   instantiated (T only declared). The stored deleter 0x008C57E0 now binds FableWin.pdb ?DeleteData@?$CCountedPointer@VCModeScorpionKingTailPlunge@NCreatureMode@@@@SIXPAX@Z
//   (same object; DELETEDATA_DECL_ONLY leaves it external), was the free stand-in Destroy_008c57e0.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[esp+4] ; test eax,eax ; push esi ; mov esi,ecx ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; mov eax,esi ; pop esi ; ret 4 ; Z: mov dword ptr [esi+4],0 ; mov eax,esi ; pop esi ; ret 4
// Constructor of the intrusive-count smart pointer {object, count block}: stores the object,
// then for a non-null object allocates the 12-byte block {1, destroy fn 0x008C57E0, object}
// (operator new @ 0x00BFEA1A, null-checked), else leaves the block pointer null. Named like the
// Reset family (unique manifest label, else the destroy function). One of 21 bodies.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NCreatureMode { class CModeScorpionKingTailPlunge; }
template CCountedPointer<NCreatureMode::CModeScorpionKingTailPlunge>::CCountedPointer(NCreatureMode::CModeScorpionKingTailPlunge*);
