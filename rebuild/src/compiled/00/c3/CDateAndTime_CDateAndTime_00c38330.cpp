// CEmitterKey::CEmitterKey(CEmitterSource* source, long handle) -- the two words
// Leaf: ??0CEmitterKey@@QAE@PAUCEmitterSource@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38330, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by the emitter's constructor 0x00C37C90 and by 0x00C2BB10 for the key of the search. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?StoreMembersReturnThis_00c38330@T@@QAEPAU1@HH@Z.
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#include "libpk/CSoundEmitter.h"

CEmitterKey::CEmitterKey(CEmitterSource* source, long handle)
    : Low(reinterpret_cast<unsigned long>(source)), High(handle)
{
}
