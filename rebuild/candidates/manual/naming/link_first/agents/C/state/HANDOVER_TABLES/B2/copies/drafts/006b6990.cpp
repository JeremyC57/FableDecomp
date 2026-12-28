// std::vector::_M_insert_overflow(CIDrawEnvironmentParams::CThemeChannel* position, const CThemeChannel& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport regrowth of the environment theme-channel vector (0x1F0-byte elements): allocate max(2*size, size+fill_len), copy the head, fill_len copies of x and (unless at the end) the tail, destroy and free the old block
// Leaf: ?_M_insert_overflow@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6990, 257 bytes, thiscall, `ret 14h`, no EH frame.
// Identity: the catalog's "CFeatDefVector_ReserveAndCopy" is a descriptive auto label (CFeatDef is 100 bytes). The
//   element is CIDrawEnvironmentParams::CThemeChannel (Ego_r.pdb: Colours CRGBFloatColour[19] +0, Scalers float[30]
//   +0x130, TextureSets CIDrawEnvironmentTextureSet[3] +0x1A8; 0x1F0 bytes with retail's 12-byte STLport vectors),
//   identified by the landed __destroy_aux 0x006B6610 and __uninitialized_copy 0x006B6500 this body calls. The only
//   caller is the vector's _M_fill_insert 0x006B6B30 (call site 0x006B6C64).
// Callees: malloc 0x00BFEA0E, __uninitialized_copy(first, last, result, const __false_type&) 0x006B6500 (twice),
//   CThemeChannel's implicit copy constructor 0x006B6010 (the fill_len == 1 _Construct and the inlined fill_n loop),
//   __destroy_aux(first, last, const __false_type&) 0x006B6610 (_M_clear's _Destroy), free 0x00BFEA14.
// Shape: STLport 4.6 vector.c `_M_insert_overflow(.., const __false_type&, ..)` verbatim: const-reference `(max)`
//   (`lea ecx,[esp+24h] / jb / lea ecx,[esp+10h]`), the new block homed in the dead fill_len slot, the fill_len == 1
//   placement copy, otherwise __uninitialized_fill_n inlined (`test ebx,ebx / jbe` + a placement-new loop), the tail copy
//   unless atend, then `_M_clear()` and `_M_set`. The two tag-taking callees are called with their bodies in sight, which never touch
//   the tag, so every `__false_type()` temporary is homed in the live atend argument slot (`lea ...,[esp+28h]`).
// Inline-budget: noinline / forced inline by the switches below -- the element copy 0x006B6500 and the range destructor 0x006B6610 are called with their bodies in
//   sight, the fill loop is expanded.
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_COPY_DECL_ONLY   // 0x006B6010: called
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY                      // 0x006B6500: __fastcall, called with its body in sight
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE           // the fill loop is expanded (0x006B6A1E)
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL        // 0x006B6610: called
#include "rebuild_abi.h"
#include "engine/CIDrawEnvironment.h"

template void std::vector<CIDrawEnvironmentParams::CThemeChannel>::_M_insert_overflow(CIDrawEnvironmentParams::CThemeChannel*,
    const CIDrawEnvironmentParams::CThemeChannel&, const std::__false_type&, size_type, bool);
