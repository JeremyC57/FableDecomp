// agentNF182 (2026-11-20), in-place respelling of this row's existing local model: the destructor it calls is ??1CTCAIScratchpad@@UAE@XZ 0x007ADAA0
//   (Ego_r.pdb + FableWin.pdb; its landed row defines that leaf), declared virtual as in retail and called by qualified name so the
//   call stays direct. The real ??_G is emitted only by a TU that compiles a CTCAIScratchpad constructor or destructor (retail TU-mate: the
//   out-of-line constructor, a separate landed row), so the self leaf stays a stand-in (NF182 NOTES).
// Leaf: ??_GCTCAIScratchpad@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCAIScratchpad_scalar_deleting_destructor@@YIPAXPAVCTCAIScratchpad@@HI@Z).
// TU: written by the compiler with the class table; thin row of 0x007ADAA0 (Option S, the 0x004FB310 form).
#include "../src/compiled/00/7a/CTCAIScratchpad_CTCAIScratchpad_007adaa0.cpp"
