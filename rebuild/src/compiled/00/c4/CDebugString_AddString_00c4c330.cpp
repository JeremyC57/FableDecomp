// PKRACMasterObject::AddFailure() -- count a read that could not be started
// Leaf: ?AddFailure@PKRACMasterObject@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4C330, 40 bytes, thiscall.
// Name: the class after its file, the text ".\PKRACMasterObject.cpp" in the messages; member names descriptive (libpk stands in no PDB).
// Callees: PKCProtectionInstance 0x00C0FFC0 0x00C0FFE0. Callers: ReadPart 0x00C4C8B0 and ReadBlocks 0x00C4CAB0.
#include "libpk/PKRACMasterObject.h"

void PKRACMasterObject::AddFailure()
{
    PKCProtectionInstance lock(&Section);
    ++NoFailures;
}
