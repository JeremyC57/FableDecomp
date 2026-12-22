// CPreTransposedBoneMatrix::Set(CPreTransposedBoneMatrix* dst, const CMatrix3x4* src) -- copy a 128-byte pre-transposed bone matrix with eight aligned SSE2 loads and stores
// Leaf: ?CopyBlock_00c70a60@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z
// Name: CopyBlock_00c70a60 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (CopyBlock) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Set@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z was a shared catalog label, also
//   defined at 0x00C70040. Callers resolve through the alias table: they keep their spelling (?CopyHistory128SSE@@YAXPAFPBF@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): no PDB / map name and no binder spelling in a PDB set or STLport: cheaper edit. Evidence seen: class token CPreTransposedBoneMatrix on ?Set@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z.
//   The class token CPreTransposedBoneMatrix is a pre-existing stand-in, kept because renaming it would move other symbols.
// Retail-asm: 0x00C70A62..0x00C70AB3 `mov esi,[esp+10h] ; mov edi,[esp+0Ch] ; movdqa xmm0,[esi] .. movdqa xmm7,[esi+70h] ; movdqa [edi],xmm0 .. movdqa [edi+70h],xmm7` -- a hand SSE2 block copy (18 instructions, no branch: rasm1 family (f)): fixed esi/edi pointers and all eight xmm registers, with `push esi ; push edi` saves for exactly the registers the block names; emmintrin intrinsics spell this as `_mm_load_si128`/`_mm_store_si128` pairs that VC7.1 allocates differently (rasm1 probe). The frame is compiler-emitted.
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared libpk/MixKernelsSIMD.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family SIMD_LIBPK.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C70A60, 91 bytes (+5 int3); __cdecl (two stack arguments, plain `ret`): the
//   manifest's "__fastcall" is wrong, ecx is never read. Twin of the MMX copy 0x00C70040 (the non-SSE2 path).
#include "libpk/MixKernelsSIMD.h"
class CMatrix3x4;
struct CPreTransposedBoneMatrix {
public:
    static void CopyBlock_00c70a60(CPreTransposedBoneMatrix* dst, const CMatrix3x4* src);
};
void CPreTransposedBoneMatrix::CopyBlock_00c70a60(CPreTransposedBoneMatrix* dst, const CMatrix3x4* src)
{
    LIBPK_SSE2_COPY128(src, dst);
}