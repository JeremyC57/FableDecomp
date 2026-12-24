// std::__destroy_aux(CLipSyncPhonemeSample* first, CLipSyncPhonemeSample* last, const __false_type&) -- run the element destructor on [first, last) of a vector of 16-byte {CCharString, word, CCountedPointer} records
// Leaf: ??$__destroy_aux@PAVCLipSyncPhonemeSample@@@std@@YIXPAVCLipSyncPhonemeSample@@0ABU__false_type@0@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe @ 0x00A4A2A0, 84 bytes, `ret 4`: __fastcall (first ecx, last edx, the empty tag by const
// reference on the stack, never read). Seven call sites 0x00A495C5 .. 0x00A4AD2A in the same module.
// Element (from the body): a CCharString at +0 (~CCharString @ 0x0099EAE0), a plain word at +4 and a CCountedPointer
// {object +8, count block +0xC} -- 16 bytes: CLipSyncPhonemeSample.
// Callees: ~CCharString @ 0x0099EAE0, operator delete @ 0x00BFE9BC (the count block).
// Shape: the implicit element destructor runs the members in reverse: the inlined CCountedPointer release (count
// decrement, re-read, destroy hook [block+4] with the object in ecx, delete the block, both words zeroed) then the
// out-of-line ~CCharString. VC7.1 keeps the count-block address as a second induction register (`lea esi,[edi+0Ch]`)
// and hoists `mov ecx,edi` above the two zero stores; `mov edi,edi` is the /O2 loop-head alignment pad.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CLipSyncPhonemeSample.h"

namespace std {
template void __fastcall __destroy_aux(CLipSyncPhonemeSample*, CLipSyncPhonemeSample*, const __false_type&);
}
