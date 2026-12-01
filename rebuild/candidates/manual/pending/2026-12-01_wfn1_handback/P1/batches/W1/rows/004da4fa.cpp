#pragma optimize("s",on)
// std::__uninitialized_copy<pair<CCharString, CTCBase::CRegisteredTCInfo>*, ..>(first, last, result, __false_type) -- placement-copy
//   [first, last) to result (16-byte elements, copy ctor @ 0x004D788D) and return the advanced destination
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DA4FA, oracle length 43 bytes.
// Retail bytes:  push ebx ; push esi ; mov ebx,edx ; mov esi,ecx ; cmp esi,ebx ; push edi ; mov edi,[esp+10h] ; je E ; L: test edi,edi ; je S ; push esi ; mov ecx,edi ; call pair::pair(const pair&) ; S: add esi,16 ; add edi,16 ; cmp esi,ebx ; jne L ; E: mov eax,edi ; pop edi ; pop esi ; pop ebx ; ret 8
// STLport `__uninitialized_copy` (non-POD tag), __fastcall: first in ecx, last in edx, result and the __false_type tag reference on the
// stack (`ret 8`); every element is copy-constructed in place by _Construct's null-checked placement new through the out-of-line
// pair copy constructor @ 0x004D788D.
// wfn1 WN1A (2026-12-01): ported onto stlport/fable_containers.h (FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the __fastcall
//   non-POD __uninitialized_copy) over engine/CTCBase.h's CTCBase::CRegisteredTCInfo (FABLE_RETAIL_CTCBASE_REGISTRY). The row is the std
//   instantiation the landed caller 0x004E3526 (vector::_M_insert_overflow) binds here (was the made-up free
//   ?UninitCopy_CElement16_004d788d_004da4fa@@ over a local CElement16_004d788d model), and the element copy constructor 0x004D788D is
//   Ego_r ??0?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAE@ABU01@@Z (was ??0CElement16_004d788d@@). RHP23-2 form (ruling
//   asked RN-W1A-1): the pair copy constructor is declared as an explicit specialization without a body, so this object emits no same-TU
//   copy of STLport's inline body (retail calls the landed 0x004D788D).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "engine/CTCBase.h"

typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> TRegisteredTCPair;
template<> std::pair<CCharString, CTCBase::CRegisteredTCInfo>::pair(const TRegisteredTCPair& p);
template TRegisteredTCPair* __fastcall std::__uninitialized_copy(TRegisteredTCPair* first, TRegisteredTCPair* last, TRegisteredTCPair* result, const std::__false_type&);
