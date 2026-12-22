// CMemoryFile::GetPathname() const -- return a copy of the Pathname member
// Leaf: ?GetPathname@CMemoryFile@@UBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00412070.
// Name: slot 11 of the RTTI class table 0x0122E0FC (CMemoryFile), in no other table; Ego_r.pdb and FableWin.pdb list the function. Pathname +0x20 is an Ego_r.pdb member.
// Callee: CWideString copy constructor 0x0099B720. The body is inline in the class, so the row emits it as a pick-any copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#include "fable_string.h"
#include "engine/CMemoryFile.h"

namespace {
// Fidelity: scaffolding, not retail: names the inline member so that VC7.1 emits it. Internal to this file, never called.
CWideString EmitGetPathname(const CMemoryFile* file)
{
    return file->CMemoryFile::GetPathname();
}
}
