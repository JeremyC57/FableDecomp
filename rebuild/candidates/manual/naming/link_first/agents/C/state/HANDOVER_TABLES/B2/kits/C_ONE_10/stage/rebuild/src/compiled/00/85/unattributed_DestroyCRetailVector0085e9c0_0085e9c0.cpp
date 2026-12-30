// std::vector<std::vector<NThingMap::CThingMapCell> >::_M_clear() -- destroys the lists of cells and gives the block back
// Leaf: ?_M_clear@?$vector@V?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@V?$allocator@V?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085E9C0, oracle length 57 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push esi ; mov ebx,ecx ; mov esi,[ebx] ; push edi ; mov edi,[ebx+4] ; cmp esi,edi ; je F ; (pad) ; L: mov eax,[esi+0x0] ; test eax,eax ; je N ; push eax ; call free ; add esp,4 ; N: add esi,0xc ; cmp esi,edi ; jne L ; F: mov ebx,[ebx] ; test ebx,ebx ; je R ; push ebx ; call free ; add esp,4 ; R: pop edi ; pop esi ; pop ebx ; ret
// Vector teardown for 12-byte elements that own one heap block each (at +0x0): the end
// pointer is cached before the loop, every non-null block is freed, then the buffer itself.
// Labels are propagated; names are descriptive. One of 6 bodies of this shape.
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
template void std::vector<std::vector<NThingMap::CThingMapCell> >::_M_clear();
