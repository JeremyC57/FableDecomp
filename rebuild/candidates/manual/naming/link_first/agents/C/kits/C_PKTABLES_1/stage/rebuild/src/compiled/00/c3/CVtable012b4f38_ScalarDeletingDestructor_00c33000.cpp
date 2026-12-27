// CAudioFile::`scalar deleting destructor'(unsigned int) -- the inline empty destructor puts the class table 0x012B4F38 back, then operator delete when bit 0 is set
// Leaf: ??_GCAudioFile@@UAEPAXI@Z
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??_GCVtable_012b4f38@@UAEPAXI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33000, 31 bytes, slot 4 of the class table 0x012B4F38.
// Table (kit C_PKTABLES_1): 0x012B4F38 has five slots, 0 to 3 pure (0x00BFEA08), 4 this function; the row had a local class with the destructor alone.
#define FABLE_RETAIL_CAUDIOFILE_INLINE_DTOR
#include "libpk/CAudioFile.h"

namespace {
// Fidelity: scaffolding, not retail: the call of the inline destructor makes the compiler write the class table and this function.
void EmitFileDestructor(CAudioFile* file)
{
    file->CAudioFile::~CAudioFile();
}
}
