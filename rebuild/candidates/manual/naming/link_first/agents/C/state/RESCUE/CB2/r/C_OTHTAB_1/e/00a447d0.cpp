// CSuspendableProcessMicrothread::Restart() -- delete the current microthread (if any), create a fresh one running the process entry, clear StopRunning, throw "Failed to create Microthread" when no microthread could be made
// Leaf: ?Restart@CSuspendableProcessMicrothread@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A447D0, length 100 bytes (+12 int3 padding). Public virtual (`UAEXXZ`).
// Callees: DeleteMicroThread @ 0x009D8640 (`__fastcall`), CreateMicroThread(void (*)(void*), void*) @ 0x009D8710 (`__fastcall`:
// ecx the entry 0x00A446A0, edx this), CGenericException::CGenericException(const char*) @ 0x004FAC70 (one empty byte, text
// ignored), _CxxThrowException @ 0x00BFEB84 (throw info 0x013692F8, text 0x0129D46C).
// Shape: an UNOPTIMISED TU (`#pragma optimize("", off)`, as the landed ctor 0x00A44740 / dtor 0x00A44620): `this` spilled to
// [ebp-8] and reloaded for every use, the throw's temporary built at [ebp-2] and copied byte-wise into the throw object at [ebp-1].
// Model: the landed CSuspendableProcessMicrothread rows (engine/CASuspendableProcess.h member names, +0x10 PMicrothread).
#ifdef _MSC_VER
#pragma optimize("", off)
#endif
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR_DECL
#define FABLE_RETAIL_MICROTHREAD_NAMESPACE
#include "engine/CSuspendableProcessMicrothread.h"
#include "engine/CGenericException.h"

void CSuspendableProcessMicrothread::Restart()
{
    if (PMicrothread)
        MicroThread::DeleteMicroThread(PMicrothread);
    PMicrothread = MicroThread::CreateMicroThread(ThreadEntry, this);
    StopRunning = false;
    if (PMicrothread == 0)
        throw CGenericException("Failed to create Microthread");
}
