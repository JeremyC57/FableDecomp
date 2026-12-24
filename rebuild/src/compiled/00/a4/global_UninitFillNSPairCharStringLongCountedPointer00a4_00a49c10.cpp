// std::__uninitialized_fill_n(CLipSyncPhonemeSample* first, unsigned int count, const CLipSyncPhonemeSample& value, const __false_type&) -- placement-copy `count` samples, return the advanced pointer
// Leaf: ??$__uninitialized_fill_n@PAVCLipSyncPhonemeSample@@IV1@@std@@YIPAVCLipSyncPhonemeSample@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A49C10, 66 bytes (+14 int3 pad). Callee: CCharString copy ctor 0x0099EC30.
//
// Retail bytes:  test edx,edx ; push esi ; mov esi,ecx ; jbe E ; push ebx ; push edi ; mov edi,[value] ;
//   mov ebx,edx ; nop ; L: test esi,esi ; je S ; push edi ; mov ecx,esi ; call CCharString::CCharString ;
//   [edi+4] -> [esi+4] ; [edi+8] -> [esi+8] ; mov eax,[edi+0xc] ; test eax,eax ; mov [esi+0xc],eax ;
//   je S ; inc [eax] ; S: add esi,0x10 ; dec ebx ; jne L ; pop edi ; pop ebx ; E: mov eax,esi ;
//   pop esi ; ret 8
// __fastcall: first in ecx, count in edx, the value reference and the empty tag on the stack. The
// 16-byte record is a CLipSyncPhonemeSample: a CCharString (out-of-line copy constructor), a word and a
// CCountedPointer (Data, Info; Info->RefCount bumped when present). The only caller is
// vector<CLipSyncPhonemeSample>::_M_insert_overflow 0x00A4AC60.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CLipSyncPhonemeSample.h"

template CLipSyncPhonemeSample* __fastcall std::__uninitialized_fill_n(CLipSyncPhonemeSample*, unsigned int, const CLipSyncPhonemeSample&, const std::__false_type&);
