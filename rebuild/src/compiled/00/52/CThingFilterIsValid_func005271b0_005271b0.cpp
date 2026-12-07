// [thunk]: __fastcall 'vcall'{172,{flat}}' -- compiler-generated vcall thunk for the member pointer &CThing::OnLevelUnload (CThing vftable slot 43): jump through [this->vtbl+0ACh]
// Leaf: ??_9@$BKM@AE
// Flags:
// Retail: Fable.exe (TLC, VC7.1) @ 0x005271B0, 8 bytes: `mov eax,[ecx] ; jmp [eax+0ACh]` (then int3 padding). The only copy of these
//   bytes in Fable.exe (a scan of the image for 8B 01 FF A0 AC 00 00 00 finds one function start).
// Identity (two sources): (1) CThingManager::OnLevelsUnload 0x00525CD0 runs for_each(things, mem_fun(&CThing::OnLevelUnload)) and calls
//   0x005271B0 directly from the inlined mem_fun_t (0x00525D37); CThing vftable 0x01239ABC slot 43 (+0xAC) is 0x004C77D0
//   ?OnLevelUnload@CThing@@UAEXXZ (Ego_r 0x004C9DC0 / FableWin 0x01CF9C00), so the member pointer is a virtual's and VC7.1 emits this
//   thunk for it; (2) the compiled reproduction: a TU on the shared headers that takes &CThing::OnLevelUnload emits ??_9@$BKM@AE with
//   these bytes (EQ), and so does 0x00525CD0's row. Ego_d.pdb carries a CThing vcall thunk too (??_9CThing@@$BLI@AE, +0xB8 in the debug
//   vftable). VC7.1 names __fastcall vcall thunks without the class (`??_9@$B<offset>@AE`, the landed 0x0043E420 ??_9@$BA@AE precedent),
//   so the symbol is ??_9@$BKM@AE (0xAC). Was the made-up CSlot43Owner_Retail::func_005271b0 (row) and CThing::PrepareForLevelUnload_005271b0
//   (the 0x00525CD0 caller's spelling).
// TU (agent BEH52, landing beh51 ruling R51-A; the R48-3 helper form): the thunk is a pick-any COMDAT that every TU taking the member
//   pointer emits (retail keeps thing_manager.obj's copy, past OnLevelsUnload 0x00525CD0). Its bytes depend on nothing but CThing's slot
//   order, so this row takes the member pointer in an unnamed-namespace helper (internal, no address) under 0x00525CD0's headers and macros
//   instead of including 0x00525CD0's row: the object then holds this thunk and none of 0x00525CD0's same-TU SaveThings stand-in.
#define FABLE_RETAIL_STLP_MEM_FUN_PTR
#define FABLE_RETAIL_STLP_MEM_FUN1_PTR
#define FABLE_RETAIL_STLP_BIND2ND
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#include "engine/CThing.h"
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_LEVELSUNLOAD
#include "engine/CThingManager.h"

namespace {
typedef void (CThing::*CThingVoidMember)();
CThingVoidMember TakeOnLevelUnloadMemberPointer()
{
    return &CThing::OnLevelUnload;
}
}
