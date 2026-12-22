// Leaf: ?_M_clear@?$vector@V?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@V?$allocator@V?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@2@@std@@IAEXXZ
// Name fix (PB1, kit PB1_TINST_1): self respelt from ??1CRetailVector_SBufferEntry12@@QAE@XZ to ?_M_clear@?$vector@V?$vector@VC3DVec
//   tor@@V?$allocator@VC3DVector@@@std@@@std@@V?$allocator@V?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@2@@std@@IAEXXZ,
//   the STLport 4.6.2 member spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names
//   line), which the landed caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit
//   instantiation (grade RELOCATION_MATCH at HEAD probe); the row-local model is retired.
// CRetailVector_SBufferEntry12::~CRetailVector_SBufferEntry12() -- destroy each 12-byte element (free its buffer when set), then free the element array
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00765AD0, oracle length 57 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push esi ; mov ebx,ecx ; mov esi,[ebx] ; push edi ; mov edi,[ebx+4] ; cmp esi,edi ; je F ; L: mov eax,[esi] ; test eax,eax ; je N ; push eax ; call free ; add esp,4 ; N: add esi,0xc ; cmp esi,edi ; jne L ; F: mov ebx,[ebx] ; test ebx,ebx ; je R ; push ebx ; call free ; add esp,4 ; R: pop edi ; pop esi ; pop ebx ; ret
// Destructor of a retail vector {first, last, end} of 12-byte entries whose first member is a
// malloc'd buffer: every element's inline destructor frees its buffer (free @ 0x00BFEA14,
// null-checked), then the element array itself is freed. `last` is cached in a named local
// because the loop body calls. The manifest label (`Vector_DeleteAllElements_Impl`) is
// propagated; the classes are named by shape. One of 13 bodies.
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x00765AD0 is.
template void std::vector<std::vector<C3DVector, std::allocator<C3DVector> >, std::allocator<std::vector<C3DVector, std::allocator<C3DVector> > > >::_M_clear();
