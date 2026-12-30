// std::swap over the entries of the component map -- through a copy
// Leaf: ??$swap@U?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@@std@@YIXAAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E0760, 131 bytes (+ padding to 144), plain `ret` (__fastcall /Gr algorithm TU: a in ecx ->
//   esi, b in edx -> edi). No direct callees: the pointee's virtual slot 1 (Delete on the last reference), the final
//   release of the temporary tail-jumps into it (`jmp [edx+4]`).
// Instantiation: the CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > sort of the anim-component
//   TU (signed enum key; called by __unguarded_partition 0x005E19D0 as iter_swap). Element model of the landed
//   __unguarded_linear_insert 0x005E07F0 / __push_heap 0x005E0940.
// Shape: STLport `_Tp tmp = a; a = b; b = tmp;` -- tmp is kept in registers (ebp = key, ebx = pointee with its count
//   bumped by the pair's explicit copy ctor), the implicit pair operator= runs the inline CIVCountedPointer::operator=
//   twice (self test, release + zero store, adopt + count bump), then tmp's destructor releases without a zero store.
// Label correction: catalogued as `swap<CAnimationEntry>` (propagated); the element is the 8-byte anim-component pair.
#include <new>
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimComponentBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CVectorMap.h"
typedef std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > TElem;
namespace std { template <> void __fastcall swap<TElem>(TElem& a, TElem& b) { TElem tmp = a; a = b; b = tmp; } }
