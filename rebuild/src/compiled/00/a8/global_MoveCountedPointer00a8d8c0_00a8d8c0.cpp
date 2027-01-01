// std::__copy(CCountedPointer<CScopedMemoryHandle>* first, last, result, const random_access_iterator_tag&, int*) -- copy-assign [first, last) onto result, return the advanced result
// Leaf: ??$__copy@PAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8D8C0, 115 bytes, fastcall, `ret 0Ch`.
// Element: the callers 0x00A8DB80 and 0x00A8DD10 are the constructor and the destructor of vector<CCountedPointer<CScopedMemoryHandle> >.
// Form: as the landed 0x0084F330, the same template function for another element, from the shared headers; speed code.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

class CScopedMemoryHandle;
namespace std {
typedef CCountedPointer<CScopedMemoryHandle> MemoryHandlePointer;
template MemoryHandlePointer* __fastcall __copy(MemoryHandlePointer*, MemoryHandlePointer*, MemoryHandlePointer*, const random_access_iterator_tag&, int*);
}
