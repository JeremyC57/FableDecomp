// Leaf: ??_GCTCAnimationComplex@@UAEPAXI@Z
// CTCAnimationComplex::`scalar deleting destructor'(unsigned int) -- delete the owned animate-thing, ~CTCBase, optional delete
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070BB80, length 63 bytes.
// Callees: CAnimateThing::~CAnimateThing @ 0x0070BA90 (a direct call: the owned object's class is
// NOT polymorphic, so `delete` is destructor + operator delete), operator delete @ 0x00BFE9BC
// (twice: the owned object, then this when bit 0 of the flag is set), CTCBase::~CTCBase
// @ 0x00686830. Vtable 0x012650A4 CTCAnimationComplex (rtti-vtables.tsv); the manifest's
// "CAInputProcess" label is propagated.
// TU: VC7.1 emits the function as a pick-any COMDAT beside the class table. The file of the constructor 0x0070B3F0 stores the table and defines the destructor, which the compiler expands here;
//   that file is included with no code of its own.
#include "../src/compiled/00/70/CTCAnimationComplex_CTCAnimationComplex_0070b3f0.cpp"
