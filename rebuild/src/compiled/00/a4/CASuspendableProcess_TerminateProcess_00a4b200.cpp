// CASuspendableProcess::TerminateProcess() -- ask the process to stop and run it until it has stopped
// Leaf: ?TerminateProcess@CASuspendableProcess@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A4B200. Callee: the virtual RunSuspendableProcess (slot 1).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CASuspendableProcess.h"

void CASuspendableProcess::TerminateProcess()
{
    StopRunning = true;
    while (Running)
        RunSuspendableProcess();
}
