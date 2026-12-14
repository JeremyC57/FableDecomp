// CRetailVector_SBufferEntry12::~CRetailVector_SBufferEntry12() -- destroy each 12-byte element (free its buffer when set), then free the element array
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00770950, oracle length 57 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push esi ; mov ebx,ecx ; mov esi,[ebx] ; push edi ; mov edi,[ebx+4] ; cmp esi,edi ; je F ; L: mov eax,[esi] ; test eax,eax ; je N ; push eax ; call free ; add esp,4 ; N: add esi,0xc ; cmp esi,edi ; jne L ; F: mov ebx,[ebx] ; test ebx,ebx ; je R ; push ebx ; call free ; add esp,4 ; R: pop edi ; pop esi ; pop ebx ; ret
// Destructor of a retail vector {first, last, end} of 12-byte entries whose first member is a
// malloc'd buffer: every element's inline destructor frees its buffer (free @ 0x00BFEA14,
// null-checked), then the element array itself is freed. `last` is cached in a named local
// because the loop body calls. The manifest label (`Vector_DeleteAllElements_Impl`) is
// propagated; the classes are named by shape. One of 13 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/00770950 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?_M_clear@?$vector@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@V?$allocator@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@@2@@std@@IAEXXZ
// Descriptive: one-source:caller. The nested vector growth at 00770bb0 calls the protected 57-byte clear specialization.
// Flags: /Gr /O2 /Oy
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCWeaponTrail.h"
typedef std::vector<std::pair<C3DVector,C3DVector> > PointPairs;
typedef std::pair<C3DVector,C3DVector> PointPair;
typedef std::vector<PointPairs> Trails;
template void Trails::_M_clear();
