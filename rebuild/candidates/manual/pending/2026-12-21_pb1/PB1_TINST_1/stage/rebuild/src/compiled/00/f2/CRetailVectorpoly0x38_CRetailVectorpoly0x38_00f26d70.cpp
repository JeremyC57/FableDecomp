// Leaf: ?_M_clear@?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoundDef@@@std@@@std@@IAEXXZ
// Name fix (PB1, kit PB1_TINST_1): self respelt from ??1CRetailVector_poly0x38@@QAE@XZ to
//   ?_M_clear@?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoundDef@@@std@@@std@@IAEXXZ, the STLport 4.6.2 member spelling
//   over the element type the caller fixes (no PDB set names it at this address; descriptive_names line), which the landed caller(s)
//   already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation (grade
//   RELOCATION_MATCH at HEAD probe); the row-local model is retired.
// CRetailVector_poly0x38::~CRetailVector_poly0x38() -- destroys the polymorphic 0x38-byte elements through vtable slot 0, frees the buffer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F26D70, oracle length 50 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push esi ; mov ebx,ecx ; mov esi,[ebx] ; push edi ; mov edi,[ebx+4] ; cmp esi,edi ; je F ; L: mov eax,[esi] ; push 0 ; mov ecx,esi ; call [eax] ; add esi,0x38 ; cmp esi,edi ; jne L ; F: mov ebx,[ebx] ; test ebx,ebx ; je R ; push ebx ; call free ; add esp,4 ; R: pop edi ; pop esi ; pop ebx ; ret
// Destructor of a retail std::vector {first, last, end} whose elements are polymorphic: each
// element's virtual destructor (vtable slot 0, the deleting destructor called with flag 0 so the
// storage is not freed) runs over [first, last), then the buffer is released with free
// @ 0x00BFEA14 (null-checked). The element type is only known by its size and virtual
// destructor. One of 19 bodies of this shape.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#include "engine/CHeroSoulsWaveDef.h"
#include "engine/CHeroSoulsRoundDef.h"
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x00F26D70 is.
template void std::vector<CHeroSoulsRoundDef, std::allocator<CHeroSoulsRoundDef> >::_M_clear();
