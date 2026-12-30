// _Destroy_range<T*> -- run the virtual destructor (deleting flag 0) over [first, last) (52-byte elements)
// Leaf: ??$_Destroy@PAVCFireHeartPatternDef@@@std@@YIXPAVCFireHeartPatternDef@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDB7C0, oracle length 34 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,edx ; mov esi,ecx ; cmp esi,edi ; je R ; (pad) ; L: mov eax,[esi] ; push 0 ; mov ecx,esi ; call [eax] ; add esi,0x34 ; cmp esi,edi ; jne L ; R: pop edi ; pop esi ; ret
// Dinkumware `_Destroy_range` over 52-byte elements: each element's virtual destructor is called through slot 0 with the deleting flag 0. Fastcall: first in ecx, last in edx. The manifest label is
// propagated; the element type is opaque. One of 5 bodies of this shape.
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CFireHeartPatternDef.h"

template void __fastcall std::_Destroy<CFireHeartPatternDef*>(CFireHeartPatternDef*, CFireHeartPatternDef*);
