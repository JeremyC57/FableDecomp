// std::vector<CParticleConstraintDebugLine>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@VCParticleConstraintDebugLine@@V?$allocator@VCParticleConstraintDebugLine@@@std@@@std@@IAEXPAVCParticleConstraintDebugLine@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE6C70, 219 bytes, thiscall `ret 14h`.
// Identity: the only caller, 0x00AE7290, is the push_back of the same vector. Of the vectors that lib_particle_simulation.obj of FableWin.pdb fills with
//   push_back, three have elements of 12 bytes. Two of them, CParticleScriptParser::COutputIndex and C3DClothTriangle, are filled by the script parser
//   only, and Fable.exe has no parser: its texts "Unknown command: ", "invscale" and "EndRepeat" are missing. The third is CParticleConstraintDebugLine: 0x00AE2550,
//   CParticleProgram::GetDebugLines, has the same growth code expanded and writes two indices and a float.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x00AE4EA0, __uninitialized_fill_n 0x00AE4EE0.
// Form: explicit instantiation of the member of stlport/fable_containers.h, as row 0x008F6BB0. No shared header has the element class; its members are those of Ego_r.pdb.
// Flags: /Gr
#include "stlport/fable_containers.h"
#include "fable_compiler.h"
class CParticleConstraintDebugLine {
public:
    unsigned long Index1;   // +0x00
    unsigned long Index2;   // +0x04
    float Tension;          // +0x08
};
template void std::vector<CParticleConstraintDebugLine, std::allocator<CParticleConstraintDebugLine> >::_M_insert_overflow(CParticleConstraintDebugLine *, CParticleConstraintDebugLine const &, std::__false_type const &, unsigned int, bool);
