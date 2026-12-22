// CPreTransposedBoneMatrix::Set(CPreTransposedBoneMatrix* dst, const CMatrix3x4* src) -- copy a 128-byte pre-transposed bone matrix with sixteen MMX quadword load/store pairs (the pre-SSE2 path)
// Leaf: ?CopyBlock_00c70040@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z
// Name: CopyBlock_00c70040 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (CopyBlock) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Set@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z was a shared catalog label, also
//   defined at 0x00C70A60. Callers resolve through the alias table: they keep their spelling (?CopyHistory128MMX@@YAXPAFPBF@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): no PDB / map name and no binder spelling in a PDB set or STLport: cheaper edit. Evidence seen: class token CPreTransposedBoneMatrix on ?Set@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z.
//   The class token CPreTransposedBoneMatrix is a pre-existing stand-in, kept because renaming it would move other symbols.
// Retail-asm: 0x00C70042..0x00C700C8 `mov esi,[esp+10h] ; mov edi,[esp+0Ch] ; movq mm0,[esi] ; movq [edi],mm0 .. movq mm7,[esi+78h] ; movq [edi+78h],mm7 ; emms` -- a hand MMX block copy (35 instructions, no branch: rasm1 family (f)): fixed esi/edi pointers, mm0..mm7 cycled twice, `emms` last, with `push esi ; push edi` saves for exactly the registers the block names; mmintrin intrinsics spell this as `_m_from`/`_mm_stream` pairs that VC7.1 allocates differently (rasm1 probe). The frame is compiler-emitted.
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family SIMD_LIBPK.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C70040, 141 bytes (+3 int3); __cdecl (two stack arguments, plain `ret`): the
//   manifest's "__fastcall" is wrong, ecx is never read. Twin of the SSE2 copy 0x00C70A60.
#include "libpk/MixKernelsSIMD.h"
class CMatrix3x4;
struct CPreTransposedBoneMatrix {
public:
    static void CopyBlock_00c70040(CPreTransposedBoneMatrix* dst, const CMatrix3x4* src);
};
void CPreTransposedBoneMatrix::CopyBlock_00c70040(CPreTransposedBoneMatrix* dst, const CMatrix3x4* src)
{
    LIBPK_MMX_COPY128(src, dst);
}