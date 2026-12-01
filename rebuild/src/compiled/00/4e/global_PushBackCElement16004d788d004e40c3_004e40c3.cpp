#pragma optimize("s",on)
// std::vector<std::pair<CCharString, CTCBase::CRegisteredTCInfo> >::push_back(const value_type&) -- placement-copy at _M_finish when
//   there is room (16-byte elements, copy ctor @ 0x004D788D), else _M_insert_overflow @ 0x004E3526 for one element at the end
// Leaf: ?push_back@?$vector@U?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@V?$allocator@U?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E40C3, 56 bytes, thiscall, `ret 4`.
// Retail shape: push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ;
//   call pair(const pair&) ; S: add dword ptr [esi+4],0x10 ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ;
//   lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call _M_insert_overflow ; pop esi ; ret 4
// wfr3 C01 (u2, with 0x004DA525): was the stand-in member ?PushBack_CElement16_004d788d_004e40c3@CRetailVector_CElement16_004d788d@@
//   over local 16-byte element and vector models. Identity: the element copy ctor 0x004D788D is FableWin.pdb
//   ??0?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAE@ABU01@@Z (the landed 0x004D788D self; the CTCBase::RegisteredTCs
//   vector-map entry) and this push_back's std spelling is the one the landed callers already bind (tracker spelling of 0x004E40C3);
//   the growth insert 0x004E3526 is that vector's _M_insert_overflow (tracker spelling of 0x004E3526). Shape: the header's STLport
//   push_back, explicitly instantiated; _M_insert_overflow declared only (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY) and the pair
//   copy ctor kept out of line by a declaration-only explicit specialization.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#include "engine/CTCBase.h"
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> CRegisteredTCEntry;
template<> std::pair<CCharString, CTCBase::CRegisteredTCInfo>::pair(const std::pair<CCharString, CTCBase::CRegisteredTCInfo>& p);   // 0x004D788D
template void std::vector<CRegisteredTCEntry>::push_back(const CRegisteredTCEntry&);
