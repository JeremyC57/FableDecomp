// CAInputProcess::~CAInputProcess() -- leave the input-process manager (the inlined RemoveFromInterface: Cleanup, RemoveInputProcess, clear the pointer), then ~CBaseClassNonCopyable
// Leaf: ??1CAInputProcess@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0D3D0, 46 bytes, thiscall, tail `jmp` to the base destructor.
// Identity (proven): the body stores vtable 0x0129CA10 = .?AVCAInputProcess@@ (RTTI COL: CAInputProcess -> CBaseClassNonCopyable -> CBaseClass)
//   and chains to ~CBaseClassNonCopyable 0x0099A300; the 70 callers are the derived input-process destructors (0x00486330 ...) and the
//   class's own ??_G 0x00A0D410 expands the same body. Name: Ego_r.pdb ??1CAInputProcess@@UAE@XZ (the catalog label agrees).
// Callees: CAInputProcess virtual slot 3 Cleanup (0x00486370 in 0x0129CA10, a bare `ret`; read through the vtable constant,
//   `call [0x0129CA1C]`, as a virtual call from an inline helper inside a destructor compiles), CInputProcessManager::RemoveInputProcess
//   0x00A0D780 (Ego_r.pdb ?RemoveInputProcess@CInputProcessManager@@IAEXAAVCAInputProcess@@@Z: protected, by reference; the pointer
//   stand-in of row 0x00A0D2D0 goes with this run), CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300 (protected virtual).
// Virtual slots (vtable 0x0129CA10, Ego_r names): 0 dtor, 1 AddToInterface 0x00A0D2B0, 2 Init 0x00486360, 3 Cleanup 0x00486370.
// Header route (agent DEF, 2026-12-06, runs/removefrominterface; T3 nf303 port): the real class of engine/CAInputProcess.h
//   (FABLE_RETAIL_INPUTPROCESS: vptr through CBaseClassNonCopyable, PPlayerInterface +0x04, InputProcessListPos +0x08, sizeof 0x14) with the
//   landed opt-ins _ADDTOINTERFACE, _INIT, FABLE_RETAIL_INPUTPROCESS_VTABLE (the retail 9-slot list of vftable 0x0129CA10, slot 3 Cleanup)
//   and _REMOVEFROMINTERFACE, and the friend opt-in for the protected RemoveInputProcess; was a row-local polymorphic model (4 slots).
// Shape: RemoveFromInterface (out of line at 0x00A0D2D0 with this exact body, row 0x00A0D2D0 defines it) is defined `inline` above the
//   destructor: VC7.1 expands it and binds the virtual Cleanup() to the vtable just stored; no out-of-line copy (a strong same-TU copy
//   would be a second definer of ?RemoveFromInterface@CAInputProcess@@QAEXXZ beside row 0x00A0D2D0).
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CINPUTPROCESSMANAGER_FRIEND_CAINPUTPROCESS
#include "engine/CAInputProcess.h"
class CEnginePrimitivePrepareInfo;   // engine/CInputProcessManager.h names it undeclared (PreparePrimitivesForEngine); declared before the include
#include "engine/CInputProcessManager.h"

inline void CAInputProcess::RemoveFromInterface()
{
    if (PPlayerInterface) {
        Cleanup();
        PPlayerInterface->RemoveInputProcess(*this);
        PPlayerInterface = 0;
    }
}

CAInputProcess::~CAInputProcess()
{
    RemoveFromInterface();
}
