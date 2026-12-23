// agentNF182 (2026-11-20), in-place respelling of this row's existing local model: the destructor it calls is ??1CTCCreatureTintEffect@@UAE@XZ 0x007CF0B0
//   (Ego_r.pdb + FableWin.pdb; its landed row defines that leaf), declared virtual as in retail and called by qualified name so the
//   call stays direct. The real ??_G is emitted only by a TU that compiles a CTCCreatureTintEffect constructor or destructor (retail TU-mate: the
//   out-of-line constructor, a separate landed row), so the self leaf stays a stand-in (NF182 NOTES).
// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ??_GCTCCreatureTintEffect@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?ScalarDeletingDestructor@CTCCreatureTintEffect@@QAEPAXI@Z).
// TU: written by the compiler with the class table; thin row of 0x007CF110 (Option S, the 0x004FB310 form).
#include "../src/compiled/00/7c/CTCCreatureTintEffect_CTCCreatureTintEffect_007cf110.cpp"
