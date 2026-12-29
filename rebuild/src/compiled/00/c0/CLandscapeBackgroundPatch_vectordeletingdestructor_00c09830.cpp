// CAudioParamBlock::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCAudioParamBlock@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C09830, 30 bytes, `ret 4`. The compiler writes it for a delete-expression; the destructor is not virtual.
// Name: the callee 0x00C0A9A0 is the landed ~CAudioParamBlock (class name descriptive: libpk has no PDB and no RTTI). Callee: operator delete 0x00BFE9BC.
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#include "libpk/CAudioParamBlock.h"
void DeleteAudioParamBlock(CAudioParamBlock* block) { delete block; }   // Fidelity: scaffolding, not retail; makes the compiler write the copy
