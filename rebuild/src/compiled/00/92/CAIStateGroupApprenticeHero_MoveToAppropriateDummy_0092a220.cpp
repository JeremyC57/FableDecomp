// CAIStateGroup_ApprenticeHero::MoveToAppropriateDummy() -- pick the target point for the current practice action (the dummy, or a random "RangedPractice" thing) and a random proximity, then keep moving there while the dummy type stays legal; true once arrived
// Leaf: ?MoveToAppropriateDummy@CAIStateGroup_ApprenticeHero@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092A220, length 455 bytes.
// Callees: CThing::GetPos @ 0x004C73D0, CAIStateGroupBase::GetPWorldSeed @ 0x008FCFD0, GFFloatRandom @ 0x004978A0, CCharString @ 0x0099EBF0 /
//          ~CCharString @ 0x0099EAE0 ("RangedPractice" @ 0x01291A40), GetObjectWithScriptName @ 0x00929FC0, AIAction_MoveToPosProximity
//          @ 0x0097E890, IsStopping @ 0x008FD010, Terminate @ 0x008FCF40; the CVectorMap LowerBound expanded (component TCI_AI_SCRATCHPAD,
//          its result is not used); IsDummyTypeLegal expanded (bools @ 0x013BAE18..1A).
// Names: Ego_r.pdb and FableWin.pdb.
// Shape: a named CCharString in its own block (destroyed before the null test); do/while (result == 4) keeps the loop unrotated; a
//          named `action` copy read before the component lookup puts Action in ebx and result in ebp.
// Unit: thin row of 0x0092A0C0: that file holds the three functions of the practice dummies, for retail expands IsDummyTypeLegal in the other two.
#include "../src/compiled/00/92/CAIStateGroupApprenticeHero_GetDummy_0092a0c0.cpp"
