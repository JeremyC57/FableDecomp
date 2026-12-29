// sse2Memcpy128(void* dst, const void* src) -- copies 128 bytes, 16-byte aligned, with eight SSE2 double quadwords
// Leaf: ?sse2Memcpy128@@YAXPAXPBX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70A60, __cdecl. Its only caller is CSalRenderHrtfSSE2::Process 0x00C70E50, which keeps the last 64 samples with it.
// Name: descriptive, in the style of the GameCODA 2.10 SDK: mmxMemcpy192(void*, const void*) in SalRenderHrtfMMX.obj, called there at the same place,
//   mmxMemcpy64 and sse2Memcpy64 beside it; the number is the count of bytes. The clear of the same kind is mmxMemclear128 0x00C700D0.
// Retail-asm: 0x00C70A62..0x00C70AB3 `mov esi,[esp+10h] ; mov edi,[esp+0Ch] ; movdqa xmm0,[esi] .. movdqa xmm7,[esi+70h] ; movdqa [edi],xmm0 .. movdqa [edi+70h],xmm7` -- a hand SSE2 block copy (18 instructions, no branch: rasm1 family (f)): fixed esi/edi pointers and all eight xmm registers, with `push esi ; push edi` saves for exactly the registers the block names; emmintrin intrinsics spell this as `_mm_load_si128`/`_mm_store_si128` pairs that VC7.1 allocates differently (rasm1 probe). The frame is compiler-emitted.
// Helper: that block is LIBPK_SSE2_COPY128 of the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has no asm of its own.
#include "rebuild_abi.h"
#include "libpk/MixKernelsSIMD.h"
void FABLE_CDECL sse2Memcpy128(void* dst, const void* src)
{
    LIBPK_SSE2_COPY128(src, dst);
}
