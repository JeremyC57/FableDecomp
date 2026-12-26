// CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() -- stop the process (TerminateProcess), destroy the microthread it ran on, drop the global microthread count, then the CASuspendableProcess base destructor
// Leaf: ??1CSuspendableProcessMicrothread@@MAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A44620, length 62 bytes.
// Callees: CASuspendableProcess::TerminateProcess @ 0x00A4B200, DeleteMicroThread @ 0x009D8640 (`__fastcall`,
// the thread in ecx), CASuspendableProcess::~CASuspendableProcess @ 0x00A44610; vtable 0x0129D440; the count
// @ 0x013D283C.
// Shape: an UNOPTIMISED TU (`#pragma optimize("", off)`, as the landed scalar deleting destructor 0x00A44A40):
// `this` spilled to [ebp-4] and reloaded for every use, the vtable store first, `mov edx,[g] ; sub edx,1 ;
// mov [g],edx` for the decrement, the base destructor called explicitly, `mov esp,ebp ; pop ebp ; ret`.
// CASuspendableProcess (engine/CASuspendableProcess.h: 0x10 bytes, vptr, Running, StopRunning,
// TerminateUsingExceptions, TimeProcessSliceStarted, TimesliceLength). The header models the vptr as a data
// member, which cannot express the derived destructor's vtable store or a virtual override, so the class is
// restated here with its virtual destructor and the same member names and offsets.
#ifdef _MSC_VER
#pragma optimize("", off)
#endif
#define FABLE_RETAIL_MICROTHREAD_NAMESPACE
#include "engine/CSuspendableProcessMicrothread.h"

extern long g_NumMicrothreads;                                           // 0x013D283C

CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread()
{
    TerminateProcess();
    MicroThread::DeleteMicroThread(PMicrothread);
    --g_NumMicrothreads;
}
