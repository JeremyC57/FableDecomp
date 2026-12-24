// _global::UninitFillN_SPairCharStringLongCountedPointer_00a49c10(SPairCharStringLongCountedPointer* first, unsigned long count, const SPairCharStringLongCountedPointer& value, CRetailAllocator) -- placement-copy `count` {CCharString, long, CCountedPointer} records, return the advanced pointer
// Leaf: ??$__uninitialized_fill_n@PAVCLipSyncPhonemeSample@@IV1@@std@@YIPAVCLipSyncPhonemeSample@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A49C10, 66 bytes (+14 int3 pad). Callee: CCharString copy ctor 0x0099EC30.
//
// Retail bytes:  test edx,edx ; push esi ; mov esi,ecx ; jbe E ; push ebx ; push edi ; mov edi,[value] ;
//   mov ebx,edx ; nop ; L: test esi,esi ; je S ; push edi ; mov ecx,esi ; call CCharString::CCharString ;
//   [edi+4] -> [esi+4] ; [edi+8] -> [esi+8] ; mov eax,[edi+0xc] ; test eax,eax ; mov [esi+0xc],eax ;
//   je S ; inc [eax] ; S: add esi,0x10 ; dec ebx ; jne L ; pop edi ; pop ebx ; E: mov eax,esi ;
//   pop esi ; ret 8
// Dinkumware `_Uninit_fill_n` (__fastcall: first in ecx, count in edx, value reference and the
// by-value empty allocator on the stack). The manifest label is propagated; the bytes copy a
// 16-byte record: a CCharString (out-of-line copy constructor), a 4-byte scalar and a
// CCountedPointer (Data, Info; Info->RefCount bumped when present). The only caller is the
// manifest's Vector_Reallocate_CCharString_CountedPointer (0x00A4AC60).
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CSpeechFrame;
class CLipSyncPhonemeSample {                          // Ego_r.pdb, 16 bytes
public:
    CCharString                   Symbol;              // +0x00
    unsigned long                 ID;                  // +0x04
    CCountedPointer<CSpeechFrame> SampleFrame;         // +0x08
};
template CLipSyncPhonemeSample* __fastcall std::__uninitialized_fill_n(CLipSyncPhonemeSample*, unsigned int, const CLipSyncPhonemeSample&, const std::__false_type&);
