// Leaf: ?Release@CUserProfileManager@@SIXXZ
// CUserProfileManager::Release() -- drops the static counted pointer @ 0x013B7D4C: Reset(0) inlined
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00406DF0, oracle length 57 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[0x13b7d50] ; push esi ; xor esi,esi ; cmp eax,esi ; je Z ; dec dword ptr [eax] ; mov eax,[0x13b7d50] ; cmp [eax],esi ; jne Z ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[0x13b7d50] ; push eax ; call operator delete ; add esp,4 ; Z: mov [0x13b7d50],esi ; mov [0x13b7d4c],esi ; pop esi ; ret
// A static CCountedPointer {object @ 0x013B7D4C, count block @ 0x013B7D50} being released: the
// inlined Reset(0) decrements the block, destroys the object through the block's function pointer
// and frees the block (operator delete @ 0x00BFE9BC) on the last reference, then nulls both
// fields (the "adopt new object" half folds away for a null argument). One of 25 bodies.
// Name (CX1, link-first group 1): Ego_r.pdb 0x00405E00 + FableWin.pdb 0x0187A860 ?Release@CUserProfileManager@@SIXXZ; the retail run
//   ClampResolution 0x00406D90, this row, CreateSaveGame 0x00406E30 is the Ego_r run 0x00405DA0, 0x00405E00, 0x00405E40. Declared by the
//   shared engine/CUserProfileManager.h (opt-in FABLE_RETAIL_CUSERPROFILEMANAGER_RELEASE); the pointer model below is the row's own.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_RELEASE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PCLASS_MEMBER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIRTUAL_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CUserProfileManager.h"

void CUserProfileManager::Release()
{
    PClass.Reset(0);                                        // 0x013B7D4C
}
