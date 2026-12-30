#pragma optimize("s", on)
// std::__destroy_aux(NCreatureHitNotification::CFlash* first, last, const std::__false_type&) -- STLport 4.6 _construct.h: destroy the elements of [first, last)
// Leaf: ??$__destroy_aux@PAVCFlash@NCreatureHitNotification@@@std@@YIXPAVCFlash@NCreatureHitNotification@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E366B, 27 bytes, __fastcall (first ecx, last edx), `ret 4`: the empty tag is never read.
// Identity: called by ~vector<CFlash> 0x004E76FD and vector<CFlash>::_M_insert_overflow 0x008657E0; the element is 8 bytes and its implicit
//   destructor is the call of ~_List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> 0x004DB5BB (the inline ~list of FlashGeometry at +0).
// Body: the STLport template of the shared model rebuild/include/stlport/fable_containers.h.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#include "stlport/fable_containers.h"
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CTCCreatureHitNotification.h"
typedef NCreatureHitNotification::CFlash CFlash;
template void __fastcall std::__destroy_aux<CFlash*>(CFlash*, CFlash*, const std::__false_type&);
