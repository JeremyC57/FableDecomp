// CInputProcessManager::CInputProcessManager() -- an empty list of input processes, ten queued inputs and none of them in use
// Leaf: ??0CInputProcessManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0D4A0, 76 bytes; class table 0x0129CA38.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable's constructor 0x0099A2F0, the vector constructor iterator 0x004038C0 with CGameEvent's constructor 0x004159A0 (4 events in each of 10 inputs).
// Unit: the destructor 0x00A0D810 and the deleting destructor 0x00A0D950 come from this file too; their rows include it.
// Shape: the list's own constructor is inline and clears four words behind the class table store. CProcessedInput's constructor is the compiler's
//   (Ego_r.pdb and FableWin.pdb mark it so) and only builds the events. The count is set after the loop, so it is an assignment in the body.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#define FABLE_RETAIL_CLINKEDLIST_INLINE_CTOR
#define FABLE_RETAIL_CGAMEEVENT_DEFAULT_CONSTRUCTOR_PASS26
class CEnginePrimitivePrepareInfo;
#include "engine/CInputProcessManager.h"

// 0x00A0D4A0
CInputProcessManager::CInputProcessManager()
{
    NoQueuedProcessedInputs = 0;
}

// 0x00A0D810
CInputProcessManager::~CInputProcessManager()
{
    RemoveAllInputProcesses();
}
