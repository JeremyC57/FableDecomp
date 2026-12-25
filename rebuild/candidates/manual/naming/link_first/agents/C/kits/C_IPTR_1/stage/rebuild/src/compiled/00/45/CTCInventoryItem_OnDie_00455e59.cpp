// CSimVoice::~CSimVoice() -- the compiler-generated destructor: the Voices vector (+0x08) is freed, then the base destructor
// Leaf: ??1CSimVoice@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00455E59, thiscall, plain tail jump into CInitBaseClass::~CInitBaseClass 0x0099A410; size-optimised TU.
// Identity: the landed 0x00464B9A binds this name here; its other caller is the scalar deleting destructor 0x00455E90, slot 0 of vtable 0x012337AC (RTTI .?AVCSimVoice@@).
//   Ego_r.pdb and FableWin.pdb both list the destructor as compiler-generated (tpi_flags.py: [COMPGEN]). Retail stores no vftable of the class.
#include "engine/CSimVoice.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
// Fidelity: scaffolding, not retail: never called, makes the compiler emit the copy.
namespace {
void DestroyCSimVoice(CSimVoice* object)
{
    object->CSimVoice::~CSimVoice();
}
}
