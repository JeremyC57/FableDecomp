#pragma optimize("s",on)
// std::__uninitialized_fill_n<pair<CCharString, CTCBase::CRegisteredTCInfo>*, unsigned int, pair<..> >(first, n, x, __false_type) --
//   placement-copy n copies of x from first (16-byte elements, copy ctor @ 0x004D788D), return the advanced pointer
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@IU12@@std@@YIPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DA525, 38 bytes, __fastcall (first in ecx, n in edx; the value reference and the
//   dead __false_type tag on the stack, `ret 8`).
// Retail shape: test edx,edx ; push esi ; mov esi,ecx ; jbe E ; push edi ; mov edi,edx ; L: test esi,esi ; je S ; push [value] ;
//   mov ecx,esi ; call pair<CCharString, CTCBase::CRegisteredTCInfo>::pair(const pair&) 0x004D788D ; S: add esi,0x10 ; dec edi ;
//   jne L ; pop edi ; E: mov eax,esi ; pop esi ; ret 8
// wfr3 C01 (u2): was the stand-in free function ?UninitFillN_CElement16_004d788d_004da525@@... over a local 16-byte CElement16 with an
//   out-of-line copy ctor. Identity: the element is the CTCBase::RegisteredTCs vector-map entry pair<CCharString, CRegisteredTCInfo>
//   (Ego_r.pdb CVectorMap<CCharString, CTCBase::CRegisteredTCInfo>; 4 + 12 = 16 bytes), its copy ctor 0x004D788D is FableWin.pdb
//   ??0?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAE@ABU01@@Z (the landed 0x004D788D self); this helper's std spelling is
//   the one the landed vector code already binds (tracker spelling of 0x004DA525). Shape: the header's STLport _uninitialized.h
//   __uninitialized_fill_n, the out-of-line __fastcall COMDAT form (FABLE_STLP_OUTOFLINE_UNINIT_FILL_N), explicitly instantiated; the
//   pair copy ctor stays out of line through a declaration-only explicit specialization.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#include "engine/CTCBase.h"
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> CRegisteredTCEntry;
template<> std::pair<CCharString, CTCBase::CRegisteredTCInfo>::pair(const std::pair<CCharString, CTCBase::CRegisteredTCInfo>& p);   // 0x004D788D
template CRegisteredTCEntry* __fastcall std::__uninitialized_fill_n<CRegisteredTCEntry*, unsigned int, CRegisteredTCEntry>(CRegisteredTCEntry*, unsigned int, const CRegisteredTCEntry&, const std::__false_type&);
