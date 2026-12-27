// CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool, long, float) -- base CASuspendableProcess(terminateUsingExceptions, unused, timesliceLength), own vtable (0x0129D440), PMicrothread cleared then set to a new microthread running the process entry (throws "Failed to create fibre" when none could be made), the global microthread count bumped
// Leaf: ??0CSuspendableProcessMicrothread@@IAE@_NJM@Z
// Label: the manifest row says CCreatureAction_CastBattleCharge (propagated); the stored vtable 0x0129D440 is CSuspendableProcessMicrothread (rtti-vtables.tsv).
// Flags: none (no exception handling: Fable.exe has no unwind code here)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A44740, length 130 bytes (+ int3 padding).
// Callees: CASuspendableProcess::CASuspendableProcess(bool, long, float) @ 0x00A445D0 (landed), CreateMicroThread(void (*)(void*), void*)
// @ 0x009D8710 (`__fastcall`: ecx the entry 0x00A446A0, edx this), the exception's constructor @ 0x004FAC70 (an empty one-byte object
// whose text argument is ignored: `mov eax,ecx ; ret 4`), _CxxThrowException @ 0x00BFEB84 (throw info 0x013692F8), the count @ 0x013D283C.
// Shape: an UNOPTIMISED TU (`#pragma optimize("", off)`, as the landed destructor 0x00A44620): `this` spilled to [ebp-8] and reloaded
// for every use, the three arguments pushed right to left from their slots (the bool through dl), the vtable store, the zero store
// and the assignment both after it, the throw's temporary built at [ebp-2] and copied byte-wise into the throw object at [ebp-1],
// `mov eax,[g] ; add eax,1 ; mov [g],eax` for the increment, `mov esp,ebp ; pop ebp ; ret 0Ch`.
#ifdef _MSC_VER
#pragma optimize("", off)
#endif
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR_DECL
#define FABLE_RETAIL_MICROTHREAD_NAMESPACE
#include "engine/CSuspendableProcessMicrothread.h"
#include "engine/CGenericException.h"

extern long g_NumMicrothreads;                                           // 0x013D283C

CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool terminate_using_exceptions, long stack_size, float timeslice_length)
    : CASuspendableProcess(terminate_using_exceptions, stack_size, timeslice_length)
{
    PMicrothread = 0;
    PMicrothread = MicroThread::CreateMicroThread(ThreadEntry, this);
    if (PMicrothread == 0)
        throw CGenericException("Failed to create fibre");
    g_NumMicrothreads = g_NumMicrothreads + 1;
}
