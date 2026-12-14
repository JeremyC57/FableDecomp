//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CRetailList_CValue_0065d5f8::clear() -- destroy every node's CValue_0065d5f8 value (@ 0x0065D5F8), free the node, re-link the head to itself
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FF2D, oracle length 49 bytes.
//   Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//   13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//   
//   Retail bytes:  push esi ; push edi ; mov edi,ecx ; mov eax,[edi] ; mov esi,[eax] ; cmp esi,eax ; je E ; push ebx ; L: mov ebx,esi ; mov esi,[esi] ; lea ecx,[ebx+0x8] ; call CValue_0065d5f8::~CValue_0065d5f8 ; push ebx ; call free ; cmp esi,[edi] ; pop ecx ; jne L ; pop ebx ; E: mov eax,[edi] ; mov [eax],eax ; mov edi,[edi] ; mov [edi+4],edi ; pop edi ; pop esi ; ret
//   Retail std::list::clear for CValue_0065d5f8 values: walks from head->next to the head (re-read from
//   `this` each iteration), advancing the cursor before the old node's value is destroyed
//   (@ 0x0065D5F8) and the node freed (free @ 0x00BFEA14, the argument popped into ecx: a size
//   TU), then links the head to itself. The manifest label is propagated. One of 11 bodies.
//   Name fix (NF202, 2026-11-20, q12232): the element release at 0x0065D5F8 is CCountedPointer<CVillageTaskCarryCrate>::ReleaseData (FableWin.pdb
//   ?ReleaseData@?$CCountedPointer@VCVillageTaskCarryCrate@@@@QAEXXZ + the body: the destructor is the 5-byte `jmp` COMDAT(s) 0x0065E379 / 0x0065F93E at /Os,
//   `~CCountedPointer() { ReleaseData(); }`, as engine/CCountedPointer.h documents for CComponent / CAction / CMeshDataBank);
//   FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY (Data zeroed before Info).
//   The node value is the shared CCountedPointer<CVillageTaskCarryCrate> (was the CValue_0065d5f8 stand-in with an out-of-line destructor); the
//   list type keeps its landed CRetailList_CValue_0065d5f8 token (in-place, as NF180 0x0065FE9A).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0065ff2d (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@std@@QAEXXZ
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

template void std::_List_base<CCountedPointer<CVillageTaskCarryCrate>, std::allocator<CCountedPointer<CVillageTaskCarryCrate> > >::clear();
