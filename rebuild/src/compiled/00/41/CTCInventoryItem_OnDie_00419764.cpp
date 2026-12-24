// CFrameRateSmoother::~CFrameRateSmoother() -- the compiler-generated destructor: the Times array (+0x08) is freed, then the base destructor
// Leaf: ??1CFrameRateSmoother@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00419764, thiscall, plain tail jump into CInitBaseClass::~CInitBaseClass 0x0099A410; size-optimised TU.
// Identity: the landed ~CMainGameComponent 0x00418B7A binds this name here for its member FrameRateSmoother; its other caller is the scalar deleting destructor 0x0041977D, slot 0 of vtable 0x0122F168 (RTTI .?AVCFrameRateSmoother@@).
//   Ego_r.pdb and FableWin.pdb both list the destructor as compiler-generated (tpi_flags.py: [COMPGEN]). Retail stores no vftable of the class.
#define FABLE_RETAIL_CFRAMERATESMOOTHER_IMPLICIT_DTOR
#include "engine/CFrameRateSmoother.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
// Fidelity: scaffolding, not retail: never called, makes the compiler emit the copy.
namespace {
void DestroyCFrameRateSmoother(CFrameRateSmoother* object)
{
    object->CFrameRateSmoother::~CFrameRateSmoother();
}
}
