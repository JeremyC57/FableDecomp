#pragma optimize("s",on)
// CThing::operator delete(void*) -- the class deallocator of the CThing hierarchy: hands the block to the CRT's array delete
// Leaf: ??3CThing@@KIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C73B0, 8 bytes, /Os: `push ecx ; call 0x00BFEB1C ; pop ecx ; ret` (0x00BFEB1C = the MSVCR71
//   ??_V@YAXPAX@Z import thunk). Called by the deleting destructors of CThing's derived classes (0x005297D0, 0x005298C0, 0x00529A40, ...).
// Agent BEH21 (2026-12-06, PRIORITY beh21 item 4, with rsV's thin ??_G 0x005298C0): was the made-up free function
//   ?DeleteArray_004c73b0@@YIXPAX@Z -> Ego_r.pdb + FableWin.pdb ??3CThing@@KIXPAX@Z (protected static __fastcall; Ego_r puts ??2 / ??3 /
//   placement ??3 at 0x004C9020 / +0x30 / +0x40, retail 0x004C7380 / 0x004C73B0 / 0x004C73C0) on engine/CThing.h _OPERATORDELETE.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#include "fable_string.h"
#include "engine/CThing.h"
void __cdecl operator delete[](void* p);           // 0x00BFEB1C MSVCR71 ??_V@YAXPAX@Z (import thunk); VC7.1 predeclares only scalar new/delete

void __fastcall CThing::operator delete(void* p)
{
    ::operator delete[](p);
}
