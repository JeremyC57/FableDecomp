// CRetailList_CountedPointer::clear() -- release every node's CCountedPointer (count block destroy + delete at zero), free the node, re-link the head to itself
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBB090, oracle length 89 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; mov ebx,ecx ; mov eax,[ebx] ; push edi ; mov edi,[eax] ; cmp edi,eax ; je E ; push ebp ; push esi ; xor ebp,ebp ; L: mov esi,edi ; mov eax,[esi+0xc] ; cmp eax,ebp ; mov edi,[edi] ; je F ; dec dword ptr [eax] ; mov eax,[esi+0xc] ; cmp [eax],ebp ; jne F ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+0xc] ; push eax ; call operator delete ; add esp,4 ; F: push esi ; mov [esi+0x8],ebp ; mov [esi+0xc],ebp ; call free ; mov eax,[ebx] ; add esp,4 ; cmp edi,eax ; jne L ; pop esi ; pop ebp ; E: mov eax,[ebx] ; mov [eax],eax ; mov ebx,[ebx] ; mov [ebx+4],ebx ; pop ebx ; ret
// Retail std::list::clear for CCountedPointer values: walks from head->next to the head,
// remembering each node's successor, runs the inlined CCountedPointer destructor (decrement the
// count block; at zero call its destroy function @ slot +4 with the object in ecx and delete the
// block through the flag-tested operator delete @ 0x00BFE9BC; then null both fields), frees
// the node (free @ 0x00BFEA14) and finally links the head to itself. The head is re-read from
// `this` on every iteration (retail reloads [ebx]). One of 14 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00cbb090 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCSpawnedFuncBase@@@@V?$allocator@V?$CCountedPointer@VCSpawnedFuncBase@@@@@std@@@std@@QAEXXZ
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/fable_nscript_forward.h"
#include "stlport/fable_containers.h"
class CActiveEntityScriptBase;

typedef std::_List_base<CCountedPointer<CSpawnedFuncBase>, std::allocator<CCountedPointer<CSpawnedFuncBase> > > Entries;
template void Entries::clear();
