// std::vector<CScriptThing>::_M_clear() -- destroys the 0xc-byte elements through vtable slot 0, frees the buffer
// Leaf: ?_M_clear@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ACA50, oracle length 50 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push esi ; mov ebx,ecx ; mov esi,[ebx] ; push edi ; mov edi,[ebx+4] ; cmp esi,edi ; je F ; L: mov eax,[esi] ; push 0 ; mov ecx,esi ; call [eax] ; add esi,0xc ; cmp esi,edi ; jne L ; F: mov ebx,[ebx] ; test ebx,ebx ; je R ; push ebx ; call free ; add esp,4 ; R: pop edi ; pop esi ; pop ebx ; ret
// The elements are polymorphic: each
// element's virtual destructor (vtable slot 0, the deleting destructor called with flag 0 so the
// storage is not freed) runs over [first, last), then the buffer is released with free
// @ 0x00BFEA14 (null-checked).
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00440A70 of the same function)
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "stlport/fable_containers.h"
template void std::vector<CScriptThing, std::allocator<CScriptThing> >::_M_clear();
