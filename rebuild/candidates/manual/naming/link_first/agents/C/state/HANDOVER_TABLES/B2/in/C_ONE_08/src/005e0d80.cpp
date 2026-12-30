// std::__copy(pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >* first, pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >* last, pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >* result, const random_access_iterator_tag&, int*) -- STLport random-access copy of anim-component map entries; returns the end of the output
// Leaf: ??$__copy@PAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@PAU12@H@std@@YIPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E0D80, 91 bytes (+ padding to 96), `ret 0Ch` (__fastcall /Gr algorithm TU: first in ecx ->
//   edi, last in edx, then result, the tag reference and the null Distance* on the stack). No direct callees (the
//   pointee's virtual slot 1 on the last reference).
// Instantiation: the CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > of the anim-component TU (the
//   landed 0x005E18B0 is the same template over pair<unsigned long, CAnimationEntry>).
// Shape: STLport `for (Distance n = last - first; n > 0; --n) { *result = *first; ++first; ++result; } return result;`
//   -- the count `(last - first) >> 3` in ebx, the implicit pair operator= inline (key store, then the counted
//   pointer's self test / release + zero store / adopt + count bump), result returned in eax on both paths.
// Label correction: catalogued as `_Copy_backward<CDefPointer<CThingBaseDef const>*,...>` (propagated); the body is a
//   forward STLport `__copy` over the 8-byte anim-component pair.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimComponentBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CVectorMap.h"
typedef std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > TElem;
template TElem* std::__copy<TElem*, TElem*, int>(TElem*, TElem*, TElem*, const std::random_access_iterator_tag&, int*);
