// CASuspendableProcess::CASuspendableProcess(bool, long, long) -- base CBase(), Running/StopRunning cleared, TerminateUsingExceptions and TimesliceLength from the arguments, own vtable (0x0129D428)
// Leaf: ??0CASuspendableProcess@@QAE@_NJM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A445D0, length 48 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0
// Label: the manifest says "CCreatureAction_CastBattleCharge" (propagated); the stored vtable 0x0129D428 is
// CASuspendableProcess's (rtti-vtables.tsv). Layout and names from engine/CASuspendableProcess.h (sizeof 0x10, agrees
// with the bytes) but modelled locally because the header is a flat record and this body needs the polymorphic CBase
// base whose constructor is called. The second argument is never read (a `ret 0Ch` with only two stores); the
// timeslice (PDB: float) is copied with an integer move, so the parameter and member are modelled as dwords.
// TimeProcessSliceStarted (+0x08) is left uninitialised.
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CASuspendableProcess.h"

CASuspendableProcess::CASuspendableProcess(bool terminate_using_exceptions, long, float timeslice_length)
    : Running(false)
    , StopRunning(false)
    , TerminateUsingExceptions(terminate_using_exceptions)
    , TimesliceLength(timeslice_length)
{
}
