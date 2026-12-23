// PKRASlaveObject::~PKRASlaveObject() -- nothing to release: the store of the class table 0x012B93D4 is all that is left
// Leaf: ??1PKRASlaveObject@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62E10, 7 bytes. Called by the deleting destructor 0x00C62F30 and by the derived destructor 0x00C62BB0.
// Name: libpk has no PDB; class and members are descriptive (libpk/PKRASlaveObject.h, after the file string ".\PKRASlaveObject.cpp").
#include "libpk/PKRASlaveObject.h"

// auto_inline: retail's deleting destructor 0x00C62F30 calls this function. Without the pragma the copy of it that this unit emits would hold the body.
#pragma auto_inline(off)
PKRASlaveObject::~PKRASlaveObject()
{
}
#pragma auto_inline(on)
