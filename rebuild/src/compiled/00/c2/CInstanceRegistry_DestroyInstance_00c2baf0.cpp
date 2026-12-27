// CInstanceRegistry::DestroyInstance(CSoundEmitter* emitter) -- deletes an emitter (its destructor 0x00C37DA0 takes it out of the lists); nothing for null
// Leaf: ?DestroyInstance@CInstanceRegistry@@QAEXPAVCSoundEmitter@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2BAF0, 29 bytes, thiscall, `ret 4`; `this` is not used.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?DestroyInstance@CInstanceRegistry@@QAEXPAUCInstance@@@Z.
// Identity: descriptive, libpk has no PDB or RTTI. Callers: 0x00C2BC10 (at 0x00C2BC34), 0x00C2BB10 (at 0x00C2BB5D), the emitter's EventStop 0x00C37A00 and EventRelease 0x00C37A30.
// Callees: ~CSoundEmitter 0x00C37DA0, operator delete 0x00BFE9BC. Class: libpk/CResourceRegistry.h.
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#include "libpk/CSoundEmitter.h"
#include "libpk/CResourceRegistry.h"
void __cdecl operator delete(void* block) throw();             // 0x00BFE9BC

void CInstanceRegistry::DestroyInstance(CSoundEmitter* emitter)
{
    delete emitter;
}
