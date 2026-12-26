// CShaderConstantRange::CShaderConstantRange(long offset, unsigned long count) -- the base, the first register and the number of registers
// Leaf: ??0CShaderConstantRange@@QAE@JK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDAF80, 34 bytes, `ret 8`. Class table 0x0129A04C (one slot). Name: Ego_r.pdb and FableWin.pdb.
// Callee: CBaseClass::CBaseClass 0x0099A2D0.
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_IMPLICIT_COPY
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_CTORS_INLINE
#include "engine/CShaderConstantRange.h"

#pragma inline_depth(0)
namespace {
void* ReferenceConstructor(long offset, unsigned long count)   // Fidelity: scaffolding, not retail; unused: a call of the constructor, so that the compiler writes it out of line
{
    return new CShaderConstantRange(offset, count);
}
}
#pragma inline_depth()
