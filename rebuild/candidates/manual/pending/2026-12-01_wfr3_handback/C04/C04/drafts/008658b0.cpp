// std::vector<NCreatureHitNotification::CFlash>::push_back(const CFlash&) -- placement-copy at _M_finish when there is room (8-byte
//   elements, copy ctor @ 0x00864F80), else _M_insert_overflow @ 0x008657E0 for one element at the end
// Leaf: ?push_back@?$vector@VCFlash@NCreatureHitNotification@@V?$allocator@VCFlash@NCreatureHitNotification@@@std@@@std@@QAEXABVCFlash@NCreatureHitNotification@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008658B0, 59 bytes, thiscall, `ret 4`.
// Retail shape: push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ;
//   call 0x00864F80 ; S: add dword ptr [esi+4],0x8 ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ; lea edx,[esp+10h] ;
//   push edx ; push eax ; push ecx ; mov ecx,esi ; call 0x008657E0 ; pop esi ; ret 4
// wfr3 C04 (u2): was the stand-in member ?PushBack_CElement8_00864f80_008658b0@CRetailVector_CElement8_00864f80@@ over local 8-byte
//   element and vector models. Identity: the element copy ctor 0x00864F80 is Ego_r.pdb ??0CFlash@NCreatureHitNotification@@QAE@ABV01@@Z
//   (the landed 0x00864F80 self) and the growth insert 0x008657E0 is that vector's _M_insert_overflow (tracker self of 0x008657E0).
//   Shape: the header's STLport push_back, explicitly instantiated over engine/CTCCreatureHitNotification.h's CFlash
//   (FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29, the opt-in set of the landed 0x008651B0); _M_insert_overflow declared only
//   (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY); the implicit copy ctor stays out of line, as retail. The list's clear (0x004DA1A4)
//   and destructor (0x004DB5BB), reached only from the copy ctor's unwind path, are declaration-only explicit specializations
//   (RHP23-2): their shared bodies read NEQ at those table addresses (first probe).
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureHitNotification.h"
template<> void std::_List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::clear();   // 0x004DA1A4
template<> std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>::~list();   // 0x004DB5BB
template void std::vector<NCreatureHitNotification::CFlash>::push_back(const NCreatureHitNotification::CFlash&);
