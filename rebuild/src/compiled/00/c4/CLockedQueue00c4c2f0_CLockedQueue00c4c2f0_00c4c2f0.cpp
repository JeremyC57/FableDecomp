// PKRACMasterObject::PKRACMasterObject(IUserCallback* callback, unsigned long context)
// Leaf: ??0PKRACMasterObject@@QAE@PAUIUserCallback@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4C2F0, 55 bytes, thiscall, `ret 8`.
// Name: the class after its file, the text ".\PKRACMasterObject.cpp" in the messages; member names descriptive (libpk stands in no PDB).
// Callee: PKCCriticalSection::PKCCriticalSection 0x00C1C810. Only caller: Create 0x00C4CC90, which passes on what ReadRemote 0x00C3BF30 got from its user.
#include "libpk/PKRACMasterObject.h"

PKRACMasterObject::PKRACMasterObject(IUserCallback* callback, unsigned long context)
    : NoSent(0), NoReceived(0), NoFailures(0), PCallback(callback), Finalised(false), Context(context)
{
}
