// CEAXListener::DeleteChangesList() -- free the EAX context's queued notifications: unlink each event from the +0x3c4 queue (next pointer +0x94) and return it to the library allocator (CCodaObjectBase::operator delete 0x00C3C370)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C60410, 55 bytes, thiscall, plain `ret`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 442 "CEventChain_00c60410::DeleteAll = CEAXListener::DeleteChangesList"): agent442's
//   landed ~CEAXListener 0x00C60930 and CEAXBuffer::Set 0x00C61B40 call this as DeleteChangesList (rebuild/oracles/
//   reloc_bindings.tsv binds ?DeleteChangesList@CEAXListener@@QAEXXZ to 0x00C60410); the queue holds the 0x98-byte _CHANGES
//   records CEAXListener::InvalidateAll 0x00C60A30 allocates through CCodaObjectBase::operator new 0x00C3C360 and appends at
//   +0x3c4 (next +0x94); 0x00C3C370 is the matching CCodaObjectBase::operator delete. The CEventChain_00c60410 name and the
//   chunk label "CDrawGuildSeal::ClearMessages" are propagated; descriptive names (libpk: no PDB/RTTI).
// Shape: the head is unlinked BEFORE the call (`mov [esi+3C4h],ecx` between the push and the call) and re-read for the
//   loop test; the loop head is aligned with a `lea ecx,[ecx]` nop.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c60410 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteChangesList@CEAXListener@@QAEXXZ
// Descriptive: DeleteChangesList: name from the GameCODA 2.10 SDK (CODAApi.lib,CODAApiDbg.lib,OpenAL32.lib,OpenAL32Dbg.lib); no Fable PDB has it (one source).
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"

void CEAXListener::DeleteChangesList()
{
    while (lpChanges) {
        _CHANGES* change = lpChanges;
        lpChanges = change->next;
        CodaFree(change);
    }
}
