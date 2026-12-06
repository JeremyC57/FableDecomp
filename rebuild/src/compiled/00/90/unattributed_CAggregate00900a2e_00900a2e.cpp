// CAIStateGroup_MinionBehaviourCrowdBase::~CAIStateGroup_MinionBehaviourCrowdBase() -- the implicit (compiler-generated) destructor: the three
//   CIntelligentPointer members at +0x24, +0x1C, +0x14 destroyed out of line, then ~CAIStateGroupBase 0x008FD288 by tail call
// Leaf: ??1CAIStateGroup_MinionBehaviourCrowdBase@@UAE@XZ
// Retail: Fable.exe @ 0x00900A2E, 35 bytes.
// Respell (agent BEH12): was ??1CAggregate_00900a2e@@QAE@XZ, a generated aggregate for a repeated body shape (see orig). FableWin.pdb
//   ??1CAIStateGroup_MinionBehaviourCrowdBase@@UAE@XZ (one PDB name set, used as proven: owner 2026-11-30); both type records mark the class's
//   special members compiler-generated (ctorq.py). Its callers 0x00900A51 / 0x00902885 (the CrowdBase / PodiumEmoteNeutral ??_G, run rsG) call it
//   under this spelling. The landed PodiumEmoteNeutral Alloc 0x00902E3B emits the implicit destructor as a COMDAT (engine/CAIStateGroup_
//   MinionBehaviourCrowdBase.h's real CIntelligentPointer members), byte-equal to retail with relocations masked, so this row compiles that TU.
#include "../src/compiled/00/90/CAIStateGroupMinionBehaviourPodiumEmoteNeutral_Alloc_00902e3b.cpp"
