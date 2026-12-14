// std::__copy_backward(pair<CCharString,C3DDummyObject>* first, pair<CCharString,C3DDummyObject>* last, pair<CCharString,C3DDummyObject>* result, const random_access_iterator_tag&, int*) -- copy the dummy-object map entries [first, last) backwards onto the range ending at result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6E840, 134 bytes, /Gr `__fastcall` (first in ecx, last in edx; result,
//   the tag reference and the null distance pointer on the stack, `ret 0Ch`).
// Callee: CCharString::operator=(const CCharString&) 0x0099EFB0.
// Label correction: catalogued as `_Copy_backward<C3DGeneratorObject*,...>` (propagated). The 56-byte stride (the
//   0x92492493 multiply + `sar 5` = / 56) is the CPhysicsMesh::DummyObjects entry pair<CCharString, C3DDummyObject>
//   (C3DDummyObject = CMatrix3x4 Transform + long BoneIndex = 0x34 bytes, Ego_r.pdb), sorted by the TU's CCompareString.
// Shape: SGI `for (_Distance n = last - first; n > 0; --n) *--result = *--last; return result;` (as the landed
//   20-byte twin 0x00A6E7C0): the element assignment is the pair's implicit operator= -- the string's out-of-line
//   operator=, then the trivially assigned C3DDummyObject as a 13-dword `rep movsd` through strength-reduced src+4 /
//   dst+4 pointers (spilled to the two frame words around the call); the count is decremented in the dead `result`
//   argument slot; an empty range returns result from its slot.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a6e840 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__copy_backward@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@PAU12@H@std@@YIPAU?$pair@VCCharString@@VC3DDummyObject@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DDummyObject.h"

typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;
template Entry* FABLE_FASTCALL std::__copy_backward<Entry*,Entry*,int>(Entry*,Entry*,Entry*,const std::random_access_iterator_tag&,int*);
