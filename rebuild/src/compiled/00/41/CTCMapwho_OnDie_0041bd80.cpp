// CCountedPointer<CTexture>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (CTexture*)data`, null-guarded; ~CTexture is the inline Uninitialise() call
// Leaf: ?DeleteData@?$CCountedPointer@VCTexture@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041BD80, 23 bytes: `push esi; mov esi,ecx; test esi,esi; je; call 0x009F9F70; push esi; call operator delete; add esp,4; pop esi; ret`
//   -- a static __fastcall member (data in ecx); its address is stored as the count block's DeleteFunc (Reset<CTexture> 0x005669C0 and the CTexture pointer ctors).
// Names (agent DEF71, 2026-12-09, run ctex; T3 tracker line 0x0041BD80): the self was the behavioural extern "C" @OnDie@4 over a row-local CTexture;
//   Ego_r.pdb 0x0042D090 + FableWin.pdb 0x01B14E29 ?DeleteData@?$CCountedPointer@VCTexture@@@@SIXPAX@Z, the spelling every landed binder already uses
//   (reloc_bindings, witness 0041c030). The catalog label _global::DeleteObject_0041bd80 was a placeholder.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on the non-polymorphic engine/CTexture.h, whose inline destructor is
//   `Uninitialise()` 0x009F9F70; the explicit instantiation emits the COMDAT (form of the landed 0x00403600). Bytes unchanged.
#define FABLE_RETAIL_CTEXTURE
#include "engine/CTexture.h"

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CTexture>::DeleteData(void*);
