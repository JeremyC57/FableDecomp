// CPKRiffReader::~CPKRiffReader() -- compiler-generated: the base closes the reader.
// Leaf: ??1CPKRiffReader@@UAE@XZ
// Naming (R1, 2026-12-24): the self was ??1CVtable_012b4f9c@@UAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34780, 11 bytes: `mov dword ptr [ecx],offset vtable 0x012B4F9C ; jmp 0x00C426E0`.
#include "libpk/CPKRiffReader.h"
namespace {
void DestroyOne(CPKRiffReader* reader)
{
    reader->CPKRiffReader::~CPKRiffReader();
}
void (*g_pfnDestroyOne)(CPKRiffReader*) = DestroyOne;
}
