// CShaderConstantRange::CShaderConstantRange() -- construct an empty shader-constant range (offset 0, count 0)
// Leaf: ??0CShaderConstantRange@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00987D50, length 26 bytes (+ int3 padding). Class table 0x0129A04C (one slot). Name: Ego_r.pdb and FableWin.pdb.
// Callee: CBaseClass::CBaseClass 0x0099A2D0.
// Layout (Ego_r.pdb CShaderConstantRange, 12 bytes): vptr +0, Offset +4, Count +8.
// Shape: base call, both members cleared from one zero register (plain initialisers scheduled before the
// derived vtable store), then the vtable store.
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_IMPLICIT_COPY
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_CTORS_INLINE
#include "engine/CShaderConstantRange.h"

#pragma inline_depth(0)
namespace {
void* ReferenceConstructor()   // Fidelity: scaffolding, not retail; unused: a call of the constructor, so that the compiler writes it out of line
{
    return new CShaderConstantRange();
}
}
#pragma inline_depth()
