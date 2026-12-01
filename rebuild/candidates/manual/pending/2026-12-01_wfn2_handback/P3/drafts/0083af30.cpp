// NEntityEvents::CEventHitBy::CEventHitBy(const CHitParameters&) -- base CEventHitBase(hit_params) then this class's vtable
// Leaf: ??0CEventHitBy@NEntityEvents@@QAE@ABVCHitParameters@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083AF30, 25 bytes: push esi ; push [esp+8] ; mov esi,ecx ; call CEventHitBase ctor
//   0x00811760 ; mov [esi],offset vftable 0x01272FA8 ; mov eax,esi ; pop esi ; ret 4.
// wfn2 WN2C header-lane probe: ported onto engine/NEntityEvents_CEventHitBy.h (the PDB class, ctor declared there) with the base ctor
//   declaration the header lacks (overlay FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_CTOR).
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_CTOR
#include "engine/NEntityEvents_CEventHitBy.h"

NEntityEvents::CEventHitBy::CEventHitBy(const CHitParameters& hit_params)
    : CEventHitBase(hit_params)
{
}
