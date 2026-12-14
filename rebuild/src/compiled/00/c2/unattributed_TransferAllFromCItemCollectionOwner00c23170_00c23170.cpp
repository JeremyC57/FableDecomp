// CVtable_012b38a8::TransferAllFrom(CItemSource*) -- target(+0x4)->Reserve(src->GetCount() + target->GetCount()), then detach each item from the source and Add it here
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C23170, oracle length 100 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push ebp ; push esi ; mov esi,[esp+10h] ; mov edx,[esi] ; mov ebx,ecx ; push edi ; mov edi,[ebx+0x4] ; mov eax,edi ; mov ebp,[eax] ; mov ecx,esi ; call [edx+0x3c] ; mov edx,[edi] ; mov ecx,edi ; mov [esp+14h],eax ; call [edx+0x28] ; mov ecx,[esp+14h] ; add ecx,eax ; push ecx ; mov ecx,[ebx+0x4] ; call [ebp+0x10] ; mov eax,[esi] ; mov ecx,esi ; call [eax+0x2c] ; mov edi,eax ; test edi,edi ; je E ; L: mov edx,[esi] ; push edi ; mov ecx,esi ; call [edx+0x20] ; mov eax,[ebx] ; push edi ; mov ecx,ebx ; call [eax+0x24] ; mov edx,[esi] ; mov ecx,esi ; call [edx+0x2c] ; mov edi,eax ; test edi,edi ; jne L ; E: pop edi ; pop esi ; pop ebp ; pop ebx ; ret 4
// EH-module collection transfer (no frame: nothing to unwind): the target collection at +0x4
// is grown by the source's count plus its own (virtual slots +0x3c / +0x28 / +0x10; the
// target's vtable is read once up front and reused for the reserve call, the object pointer is
// re-read -- the retail TU assumes no aliasing), then every item the source hands out
// (slot +0x2c) is detached from it (slot +0x20) and added here (slot +0x24). The
// manifest label is propagated; the classes are named by role. One of 41 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c23170 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?TransferAllFrom@CVtable_012b38a8@@UAEXPAV?$PKCTRList@VCUnprovenListItem_012b3a38@@@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 16 of the sound event set at 012b38a8.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"

void CVtable_012b38a8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CUnprovenListItem_012b3a38* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
