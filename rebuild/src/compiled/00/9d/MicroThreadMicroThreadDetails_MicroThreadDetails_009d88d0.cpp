// MicroThread::MicroThreadDetails::~MicroThreadDetails() -- frees the saved stack, then the MicroThreadInfo base
// Leaf: ??1MicroThreadDetails@MicroThread@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D88D0, 27 bytes.
// Name: FableWin.pdb and Ego_d.pdb; Ego_r.pdb has the deleting destructor of the same nested class, which calls it.
// Caller: the deleting destructor, at 0x009D88B3.
// Class table: 0x0129B928.
#define FABLE_RETAIL_MICROTHREADDETAILS
#include "engine/MicroThread_MicroThreadInfo.h"

// Fidelity: scaffolding, not retail. The compiler writes this destructor only where it is called.
void DestroyMicroThreadDetails_009D88D0(MicroThread::MicroThreadDetails* details)
{
    details->MicroThread::MicroThreadDetails::~MicroThreadDetails();
}
