// std::vector<std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > >::erase(iterator) -- erase of one 8-byte element: copy the tail down, pop the last element, release its component
// Leaf: ?erase@?$vector@U?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@V?$allocator@U?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@@2@@std@@QAEPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@2@PAU32@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E1E60, length 80 bytes.
// Callees: SGI `__copy(first, last, result, const random_access_iterator_tag&, long*)` @ 0x005E0D80 (/Gr `__fastcall`: first in
// ecx, last in edx, result on the stack, the empty tag temporary homed in the dead argument slot of `pos`, a null distance
// pointer); virtual slot 1 of the component through the inlined release of the popped element.
// Shape: `if (pos + 1 != finish) copy(...)`, `--finish`, then the element destructor (null test, `dec [ecx+4] ; jne`, the
// virtual destroy, the clear) on the new finish; `pos` is returned. The manifest label "CDefClassBase::UnloadResource" is
// propagated (0x00720810 is the 4-byte-element twin).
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
template TElem* std::vector<TElem>::erase(TElem*);
