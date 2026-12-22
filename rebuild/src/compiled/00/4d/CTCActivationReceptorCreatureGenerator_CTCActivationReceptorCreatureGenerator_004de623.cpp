// CTCActivationReceptorCreatureGenerator::CTCActivationReceptorCreatureGenerator(CThing&) -- the CTCActivationReceptorBase base, this class's vtable, then TriggerOnActivate = true, ActivateOnActivate = false
// Leaf: ??0CTCActivationReceptorCreatureGenerator@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE623, 32 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): stores vtable 0x012413EC (RTTI .?AVCTCActivationReceptorCreatureGenerator@@ : CTCActivationReceptorBase ...); FableWin.pdb ??0CTCActivationReceptorCreatureGenerator@@QAE@AAVCThing@@@Z; only caller
//   CTCActivationReceptorCreatureGenerator::Alloc 0x004E0827 (landed); the stores are Ego_r.pdb's CTCActivationReceptorCreatureGenerator members (retail = Ego_r.pdb - 4).
// Callees: CTCActivationReceptorBase::CTCActivationReceptorBase(CThing&) 0x007F7710.
// Shape (family K091, representative 0x0044C4D5): the argument forwarded to the base, the vtable store, the two member
//   initialisers in declaration order; size TU (the pass-through `push dword ptr [esp+8]`).
// Model: the shared engine/CTCActivationReceptorCreatureGenerator.h; was a row-local copy of both classes.
#include "engine/CTCActivationReceptorCreatureGenerator.h"
#pragma optimize("s", on)

CTCActivationReceptorCreatureGenerator::CTCActivationReceptorCreatureGenerator(CThing& thing)
    : CTCActivationReceptorBase(thing), TriggerOnActivate(true), ActivateOnActivate(false)
{
}
