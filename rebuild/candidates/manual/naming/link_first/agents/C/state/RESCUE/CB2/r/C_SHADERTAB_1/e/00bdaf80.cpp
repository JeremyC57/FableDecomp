// CShaderConstantRange::CShaderConstantRange(long first, unsigned long count) -- CBase, the first register at +4, own vtable, the count at +8
// Leaf: ??0CShaderConstantRange@@QAE@JK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDAF80, length 34 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0. Vtable 0x0129A04C = CShaderConstantRange (rtti-vtables.tsv); the chunk
// label "CVertexShaderData::CVertexShaderData" is propagated over this byte-identical shell.
// Shape: first argument stored at +4 before the vtable store (`__declspec(novtable)` argument base), the
// second at +8 after it; `ret 8`.
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_IMPLICIT_COPY
#include "engine/CShaderConstantRange.h"

CShaderConstantRange::CShaderConstantRange(long offset, unsigned long count)
    : Offset(offset), Count(count)
{
}
