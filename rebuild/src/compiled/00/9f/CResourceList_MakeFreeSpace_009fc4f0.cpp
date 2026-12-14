// CResourceList::MakeFreeSpace(unsigned long)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FC4F0, oracle length 33 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; push edi ; mov edi,[esp+0Ch] ; push edi ; mov esi,ecx ; call <ShrinkResources> ; mov eax,[esi+24h] ; mov edx,[esi+28h] ; add eax,edi ; cmp edx,eax ; sbb al,al ; pop edi ; inc al ; pop esi ; ret 4
// engine/CResourceList.h (PDB): +0x24 AllocatedMemory, +0x28 MaximumMemory. Shrinks the resident resources through
// CResourceList::ShrinkResources @ 0x009FC210 (same argument) and reports whether `bytes` now fit:
// AllocatedMemory + bytes <= MaximumMemory (sbb/inc materialises the unsigned <=).
// Callee: Ego_r.pdb runs UnloadNextResource (0x00B6C020), ShrinkResources (0x00B6C0C0, ?ShrinkResources@CResourceList@@QAEXK@Z),
// ..., MakeFreeSpace (0x00B6C4B0, ?MakeFreeSpace@CResourceList@@QAE_NK@Z); retail runs 0x009FC170 / 0x009FC210 / 0x009FC4F0,
// and 0x009FC210 loops UnloadNextResource (0x009FC170) -- it was called EvictForSpace here before.
//
// Lane feedback: bool result needs the `?:` form (byte-wide `sbb al,al ; inc al`). RELOCATION_MATCH.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   `sbb al,al ; inc al` (byte-wide) only comes from the `?:` form; `return a <= b;`
//   computes the flag in eax (`sbb eax,eax ; inc eax`) and differs by one byte.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009fc4f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MakeFreeSpace@CResourceList@@QAE_NK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#include "engine/CResourceList.h"

bool CResourceList::MakeFreeSpace(unsigned long bytes)
{
    ShrinkResources(bytes);
    return AllocatedMemory + bytes <= static_cast<unsigned long>(MaximumMemory) ? true : false;
}
