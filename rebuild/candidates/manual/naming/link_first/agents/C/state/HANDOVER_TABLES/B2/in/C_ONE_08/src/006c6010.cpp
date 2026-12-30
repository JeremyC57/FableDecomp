// Leaf: ?PlayerPutWeaponAway@CTCHeroOpinionDeedLog@@QAEXXZ
// CTCHeroOpinionDeedLog::PlayerPutWeaponAway() -- when the deed index at +0x28 is set (not -1): remove it from the witness search, destroy it, remove its crime from the village, then reset the index to -1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C6010, length 48 bytes.
// Unit: the function stands in the text of 0x006C6E80, which calls it; one compiland, as in retail (tc_hero_opinion_deed_log.cpp, FableWin.pdb).
#include "../src/compiled/00/6c/CTCHeroOpinionDeedLog_FrameUpdate_006c6e80.cpp"
