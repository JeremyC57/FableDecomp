// NHeroInformationScreens::CManager::GetAllRegisteredScreens(vector<const CBase*>& screens) const -- copy every non-null registered screen into screens
// Leaf: ?GetAllRegisteredScreens@CManager@NHeroInformationScreens@@QBEXAAV?$vector@PBVCBase@NHeroInformationScreens@@V?$allocator@PBVCBase@NHeroInformationScreens@@@std@@@std@@@Z
// Retail: Fable.exe @ 0x0066E941, 68 bytes, `ret 4`; callers 0x0049F42C, 0x0066E9B1; Ego_r.pdb
// ?GetAllRegisteredScreens@CManager@NHeroInformationScreens@@QBEXAAV?$vector@PBVCBase@NHeroInformationScreens@@...@std@@@Z.
// Body: screens.clear() (erase(begin, end), 0x0066ECE6); for i < Screens.size() (read once): if (Screens[i])
// screens.push_back(Screens[i]) (0x0066EDA6, by reference to the element).
// Layout: retail Screens +0x04 (12-byte STLport vector), as modelled at 0x0066EA85.
// Opt: size TU (unaligned entry).
// TU: the neighbour RemoveAllPlayerModes 0x0066E985 needs this body in its own unit, so the function comes from that unit, included below with no code of its own
//   (an Option S thin row).
#include "../src/compiled/00/66/CManager_RemoveAllPlayerModes_0066e985.cpp"
