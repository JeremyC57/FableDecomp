// CAIStateGroupBase::IsStopping() const -- true when the owning brain's suspendable process is stopping or this state group has terminated
// Leaf: ?IsStopping@CAIStateGroupBase@@IBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FD010, length 26 bytes. No callees.
// Identity: Ego_r.pdb / FableWin.pdb ?IsStopping@CAIStateGroupBase@@IBE_NXZ (protected, non-virtual, bool; engine/CAIStateGroupBase.h declares it).
// DEF67 isstop (2026-12-09): self respell (was ?IsStopping@CAIStateGroupBase@@QBEJXZ on row-local CAIBrain / CAIStateGroupBase models) + re-port onto
//   the shared headers. The brain byte at +0x05 is CASuspendableProcess::StopRunning (Ego_r.pdb layout: Running +4, StopRunning +5; CAIBrain :
//   CSuspendableProcessMicrothread : CASuspendableProcess by RTTI), read through FableWin.pdb's inline
//   ?IsSuspendableProcessStopping@CASuspendableProcess@@QBE_NXZ. The old note that `xor eax,eax` / `mov eax,1` needs a long return was wrong:
//   VC7.1 gives the same bytes for the bool `||`.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
bool CAIStateGroupBase::IsStopping() const
{
    return PBrain->IsSuspendableProcessStopping() || Terminated;
}
