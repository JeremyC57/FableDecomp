// mmxMemcpy128(void* dst, const void* src) -- copies 128 bytes, 16-byte aligned, with sixteen MMX quadwords
// Leaf: ?mmxMemcpy128@@YAXPAXPBX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70040, __cdecl. Its only caller is CSalRenderHrtfMMX::Process 0x00C70480, which keeps the last 64 samples with it.
// Name: descriptive, in the style of the GameCODA 2.10 SDK: mmxMemcpy192(void*, const void*) in SalRenderHrtfMMX.obj, called there at the same place,
//   mmxMemcpy64 and sse2Memcpy64 beside it; the number is the count of bytes. The clear of the same kind is mmxMemclear128 0x00C700D0.
// Retail-asm: 0x00C70042..0x00C700C8 `mov esi,[esp+10h] ; mov edi,[esp+0Ch] ; movq mm0,[esi] ; movq [edi],mm0 .. movq mm7,[esi+78h] ; movq [edi+78h],mm7 ; emms` -- a hand MMX block copy (35 instructions, no branch: rasm1 family (f)): fixed esi/edi pointers, mm0..mm7 cycled twice, `emms` last, with `push esi ; push edi` saves for exactly the registers the block names; mmintrin intrinsics spell this as `_m_from`/`_mm_stream` pairs that VC7.1 allocates differently (rasm1 probe). The frame is compiler-emitted.
// Helper: that block is LIBPK_MMX_COPY128 of the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has no asm of its own.
#include "rebuild_abi.h"
#include "libpk/MixKernelsSIMD.h"
void FABLE_CDECL mmxMemcpy128(void* dst, const void* src)
{
    LIBPK_MMX_COPY128(src, dst);
}
