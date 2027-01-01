// CAIStateGroup_ApprenticeHero::GoToLibrary() -- walk to the library marker, face along it and play the peruse-library animation; true when there is no marker or the animation finished
// Leaf: ?GoToLibrary@CAIStateGroup_ApprenticeHero@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0092ACE0, 389 bytes, thiscall, plain `ret`.
// Shape: LookFov is a file-static here: an extern global schedules its `mov edx,[0138CBA8]` before the first look-target fld, the static
//   after it, as retail (0x0092ADD1..0x0092ADDE). LookFov: a static float in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Name: FableWin.pdb ?GoToLibrary@CAIStateGroup_ApprenticeHero@@IAE_NXZ.
// Option S thin row: the unit is the row of PracticeSkills 0x0092A8A0, which reads the same LookFov; GoToLibrary stands there.
#include "../src/compiled/00/92/CAIStateGroupApprenticeHero_PracticeSkills_0092a8a0.cpp"
