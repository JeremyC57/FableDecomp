// NParticleEngine::CParticleDataBank::Close() -- drop every particle-emitter info record (`ParticleEmitters.erase(begin(), end())`), then close the CBankFile base
// Leaf: ?Close@CParticleDataBank@NParticleEngine@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF15B0, 69 bytes (row padded to 80). Virtual slot 5 of
// NParticleEngine::CParticleDataBank's vtable 0x0129F38C; FableWin.pdb names ?Close@CParticleDataBank@NParticleEngine@@UAEXXZ.
// Callees: the `__fastcall __copy(first, last, result, const random_access_iterator_tag&, int*)` @ 0x00AF1CE0 (manifest label "_Move<CModifierGraphic*>"
// is propagated), the `__fastcall` element-range destroy @ 0x00AF1D90 (same declaration as the landed ~CParticleDataBank
// 0x00AF1600), CBankFile::Close @ 0x009CE360 (same spelling as the landed CLipSyncDataBank::Close 0x00A42DA0).
// Layout: ParticleEmitters (retail 12-byte CArray<CParticleEmitterInfo>) at +0x1E0 = Ego_r.pdb +596 less the 16->12 container
// shrink, after the 0x164-byte CBankFile and the secondary base.
// Shape: the STLport `erase(begin(), end())` with no empty-range test (byte twin of CLipSyncDataBank::Close 0x00A42DA0
// at other offsets): the iterators read into locals in the order last, first; both empty tag temporaries share the high byte of
// the one `push ecx` frame word; the kept pointer in edi is stored as the new last before the base Close.
// Fixed (rename1, 2026-10-24): the out-of-line copy 0x00AF1CE0 was declared as `_Move(first, last, dest, tag&, bool)`
//   (the Dinkumware spelling); it is STLport's counted `__copy(first, last, result, const random_access_iterator_tag&,
//   int*)` (the landed callee body has that signature; the trailing word is the null distance pointer, pushed as 0
//   either way), and the erase(begin(), end()) around it is STLport's, not VC6/VC7.1 Dinkumware. Bytes unchanged.
// Respelt (kit P2_BF_2, 2026-12-18): the base call binds ?Close@CBankFile@@UAEXXZ (was the stand-in ?Close_009ce360@CBankFile@@QAEXXZ);
//   the local CBankFile declares Close virtual as both PDBs do; the qualified call stays direct. Bytes unchanged.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

void CParticleDataBank::Close()
{
    ParticleEmitters.clear();
    CBankFileAsync::Close();
}
}
