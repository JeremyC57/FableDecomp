// NParticleEngine::CComponentInstance::operator=(const CComponentInstance& other) -- assign the counted pointer at +4, the byte at +0xc and the word at +0x10; return *this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF6690, length 86 bytes; two callers: 0x00AF6CA2 inside a pair assignment
// (0x00AF6C90: key word copied, then this on the pair's +4 value) and 0x00AF7841 in the skeletal-morph map code. The chunk
// label "CTCRandomAppearanceMorph::Copy" is a propagated BSim name (the body is the same counted-pointer assignment as
// 0x00728400 at other offsets, then `mov eax,esi`). The type is the pair's value type, NParticleEngine::CComponentInstance (FableWin.pdb); +0 is not
// copied (a vtable pointer).
// Callees: the counted block's destroy function (`mov ecx,[eax+8] ; call [eax+4]`), operator delete @ 0x00BFE9BC.
// Shape: the inlined CCountedPointer::operator= (source object then block read into ebp / edi before the block compare, the
// destination block released with the member re-read after the decrement, then adopt + add-ref), the byte and word copies in
// member order, and `return *this` (eax = esi).
// Leaf: ??4CComponentInstance@NParticleEngine@@QAEAAV01@ABV01@@Z
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOMPONENTINSTANCE_ASSIGN_BODY      // operator= is the pick-any function 0x00AF6690
#include "engine/CComponentInstance.h"

// Fidelity: scaffolding, not retail. The helper only makes the compiler emit the inline assignment.
namespace {
void EmitAssignment(NParticleEngine::CComponentInstance& instance, const NParticleEngine::CComponentInstance& other) { instance = other; }
}
