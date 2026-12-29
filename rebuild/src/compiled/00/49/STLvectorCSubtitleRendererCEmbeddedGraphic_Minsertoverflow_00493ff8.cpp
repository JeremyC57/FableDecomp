// std::vector<CSubtitleRenderer::CEmbeddedGraphic>::_M_insert_overflow(CEmbeddedGraphic*, const CEmbeddedGraphic&, const __false_type&, unsigned int, bool) -- STLport reallocating insert of 16-byte embedded-graphic records: allocate old_size + max(old_size, n), copy the head, construct the n new records, copy the tail unless appending, free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCEmbeddedGraphic@CSubtitleRenderer@@V?$allocator@VCEmbeddedGraphic@CSubtitleRenderer@@@std@@@std@@IAEXPAVCEmbeddedGraphic@CSubtitleRenderer@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00493FF8, 180 bytes, `ret 14h` (__fastcall; size-optimised TU with an ebp
//   frame: `#pragma optimize("s", on)`).
// Callees: 0x00BFEA0E malloc / 0x00BFEA14 free (STLport's malloc allocator: `n != 0 ? malloc(n * 16) : 0`, `if (p) free(p)`),
//   0x00493959 __uninitialized_copy (__fastcall first/last, result + tag on the stack),
//   0x004935F8 CEmbeddedGraphic copy constructor (implicit, a 4-dword copy), 0x00493984
//   __uninitialized_fill_n.
// Caller: the landed push_back 0x0049417D (`_M_insert_overflow(_M_finish, x, __false_type(), 1, true)`), reached from
//   CSubtitleRenderer::ProcessEmbeddedGraphicTags -> vector<CSubtitleRenderer::CEmbeddedGraphic> EmbeddedGraphics.
// Shape: STLport 4.x `_M_insert_overflow` (non-POD path): `len = old_size + (max)(old_size, fill_len)` (max by reference:
//   `lea ecx,[ebp+14h] ; jb ; lea ecx,[ebp-4]`), new_start reusing the old_size frame word, the `__false_type()` tag
//   temporaries passed by const reference, `_M_clear()` = trivial _Destroy + deallocate, `_M_set(start, finish,
//   start + len)` stored end-of-storage first. Element = Ego_r.pdb CSubtitleRenderer::CEmbeddedGraphic (Graphic +0,
//   CharIndex +4, C2DVector Offset +8; 16 bytes); STLport vector {_M_start, _M_finish, _M_end_of_storage} (12 bytes;
//   the PDB's 16-byte Dinkumware vector is the debug build's).
// Label correction: catalogued as `Std_Vector_Insert_Range_CBodyPartMesh`; the element is CEmbeddedGraphic (the
//   landed push_back's only caller is ProcessEmbeddedGraphicTags) and the body is STLport `_M_insert_overflow`.
// The bodies of __uninitialized_copy / __uninitialized_fill_n are visible and stay out of line (FABLE_STLP_OUTOFLINE_UNINIT_COPY /
//   _FILL_N of stlport/fable_containers.h): the three tag temporaries then pack into the bool __atend slot padding as in Fable.exe.
#pragma optimize("s", on)
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK   // CEmbeddedHighlight, the other record, is 0x14 bytes (Ego_r)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CSubtitleRenderer.h"
typedef CSubtitleRenderer::CEmbeddedGraphic TEntry;
template void std::vector<TEntry>::_M_insert_overflow(TEntry*, const TEntry&, const std::__false_type&, unsigned int, bool);
