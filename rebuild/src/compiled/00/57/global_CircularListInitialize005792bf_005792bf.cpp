// std::list<CSliderAnimator>::list(const allocator_type&) -- the empty list: allocate the self-linked header node (36 bytes) and store it
// Leaf: ??0?$list@VCSliderAnimator@@V?$allocator@VCSliderAnimator@@@std@@@std@@QAE@ABV?$allocator@VCSliderAnimator@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005792BF, 28 bytes, `ret 4`, size TU: `push esi ; mov esi,ecx ; and dword ptr [esi],0 ; push 24h ;
//   call malloc ; mov [eax],eax ; mov [eax+4],eax ; mov [esi],eax ; pop ecx ; mov eax,esi ; pop esi ; ret 4`. Called by
//   CTCInventoryExperience::CTCInventoryExperience 0x0057832D for Animators (+0x1A4; Ego_r.pdb list<CSliderAnimator>).
// Respell (agent DEF39, 2026-12-07, DEF38 HELD): explicit instantiation on stlport/fable_containers.h with the add-only per-TU
//   FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE (the default _List_base(a) body expanded: under /Os VC7.1 otherwise calls it out of line,
//   DEF38's first attempt; under /O2 it schedules `mov [esi],0` / `add esp,4`, the second). Was the made-up free __fastcall
//   ?CircularListInitialize_005792bf@@YIPAPAXPAPAXPAX1@Z (catalog CTCInventoryExperience_Constructor). Spelling by template structure (std::).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CSliderAnimator.h"
template std::list<CSliderAnimator>::list(const std::allocator<CSliderAnimator>&);
