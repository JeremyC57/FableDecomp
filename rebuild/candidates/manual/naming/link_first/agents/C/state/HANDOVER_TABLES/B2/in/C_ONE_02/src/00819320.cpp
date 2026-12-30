// std::fill(CTextureMorphEntry* first, CTextureMorphEntry* last, const CTextureMorphEntry& val) -- STLport fill of a range of 20-byte entries with copies of val
// Leaf: ??$fill@PAVCTextureMorphEntry@@V1@@std@@YIXPAVCTextureMorphEntry@@0ABV1@@Z
// Retail: Fable.exe @ 0x00819320, 64 bytes, `ret 4`: __fastcall (the algorithm TUs are /Gr), first in ecx, last in edx,
// the value reference on the stack.
// Callers: 0x0081D16A and 0x0081D1C7, the vector fill-insert 0x0081D0B0 of the 20-byte element.
// Identity: the only calls stand in vector<CTextureMorphEntry>::_M_fill_insert 0x0081D0B0; the five dwords are the members of engine/CTCHeroMorph.h (Ego_r.pdb).
// Shape: STLport `fill` -- `for (; first != last; ++first) *first = val;` -- the implicit assignment is a five-dword block copy through esi/edi.
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template void __fastcall std::fill(CTextureMorphEntry*, CTextureMorphEntry*, const CTextureMorphEntry&);
