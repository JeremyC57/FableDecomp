// CSalSwBuffer::~CSalSwBuffer() -- the GameCODA software buffer's inline virtual destructor, the pick-any COMDAT copy retail kept at
//   0x00C3E4C0: with ~CCodaObjectBase inline the derived vtable store is dead and only the base store remains
// Leaf: ??1CSalSwBuffer@@UAE@XZ
// Name (R-NFB19-2, R-NFB4-4; run e4c0 agent NFB20 2026-12-09; was the stand-in ??1T@@QAE@XZ): GameCODA SDK 2.10 carries this 7-byte
//   pick-any ??1CSalSwBuffer@@UAE@XZ in SalPlatform / SalSw3DVoice / SalSwBaseVoice.obj (one-source:gamecoda-sdk, inline pick-any dtor).
//   Retail has two unfolded copies of the body: 0x00C3C830 (??1CCodaObjectBase@@UAE@XZ, landed) and this one. ICF rule: one self, with
//   binders (0x00C5D0C0, the atexit thunks 0x0122AE40 / 0x0122AE50, the unwinds 0x01215208 / 0x01216168 / 0x012161F8 / 0x012162F8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E4C0, 7 bytes: mov dword ptr [ecx],012B5868h (??_7CCodaObjectBase@@6B@) ; ret
// The TU also emits the pick-any ??1 / ??_G / ??_7 CCodaObjectBase copies (T3 debt, as the NF404 rows; symeq in pk).
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalSwBuffer.h"

CSalSwBuffer::~CSalSwBuffer() {}
