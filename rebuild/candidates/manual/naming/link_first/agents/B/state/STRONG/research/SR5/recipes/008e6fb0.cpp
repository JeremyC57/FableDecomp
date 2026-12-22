// Leaf: ??$__find@PAW4EWeaponClass@@W41@@std@@YIPAW4EWeaponClass@@PAW41@0ABW41@ABUrandom_access_iterator_tag@0@@Z
// std::find<long*> -- Dinkumware `_Find`: four-way unrolled scan with a switch on the remainder (4-byte elements)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E6FB0, oracle length 112 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,ecx ; mov ecx,edx ; push ebx ; sub ecx,eax ; push esi ; sar ecx,4 ; test ecx,ecx ; push edi ; mov edi,[esp+10h] ; jle T ; mov esi,[edi] ; L: cmp [eax],esi ; je F ; (three more compare/advance steps) ; add eax,4 ; dec ecx ; test ecx,ecx ; jg L ; T: mov ecx,edx ; sub ecx,eax ; sar ecx,2 ; dec ecx ; je C1 ; dec ecx ; je C2 ; dec ecx ; jne D ; (case 3, 2, 1 compares) ; D: mov eax,edx ; F: pop edi ; pop esi ; pop ebx ; ret 8
// The retail Dinkumware `find` for 4-byte scalar elements (__fastcall: first in ecx, last in
// edx, the value by reference on the stack; `ret 8` also pops an unused tag): a loop over groups
// of four comparisons (the value cached in a register) followed by a `switch` on the 0..3
// remaining elements. Written out by hand because the DDK headers are a different revision.
// One of 23 bodies of this shape.
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/EWeaponClass.h"
namespace std { template EWeaponClass* FABLE_FASTCALL __find<EWeaponClass*,EWeaponClass>(EWeaponClass*,EWeaponClass*,const EWeaponClass&,const random_access_iterator_tag&); }
