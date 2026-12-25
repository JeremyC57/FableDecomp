// NHeroInformationScreens::CManager::GetAllRegisteredScreens(vector<const CBase*>& screens) const -- copy every non-null registered screen into screens
// Leaf: ?GetAllRegisteredScreens@CManager@NHeroInformationScreens@@QBEXAAV?$vector@PBVCBase@NHeroInformationScreens@@V?$allocator@PBVCBase@NHeroInformationScreens@@@std@@@std@@@Z
// Retail: Fable.exe @ 0x0066E941, 68 bytes, `ret 4`; callers 0x0049F42C, 0x0066E9B1; Ego_r.pdb
// ?GetAllRegisteredScreens@CManager@NHeroInformationScreens@@QBEXAAV?$vector@PBVCBase@NHeroInformationScreens@@...@std@@@Z.
// Body: screens.clear() (erase(begin, end), 0x0066ECE6); for i < Screens.size() (read once): if (Screens[i])
// screens.push_back(Screens[i]) (0x0066EDA6, by reference to the element).
// Layout: retail Screens +0x04 (12-byte STLport vector), as modelled at 0x0066EA85.
// Opt: size TU (unaligned entry).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "stlport/fable_containers.h"
class CWorld;
namespace NHeroInformationScreens {
class CBase;
class CManager {
public:
    CWorld*               World;                         // +0x00
    std::vector<const CBase*> Screens;                       // +0x04
    std::vector<const CBase*> InventoryScreens;              // +0x10
    std::vector<long>         ScrollBarIndices;              // +0x1c
    void GetAllRegisteredScreens(std::vector<const CBase*>& screens) const;
};
void CManager::GetAllRegisteredScreens(std::vector<const CBase*>& screens) const
{
    screens.clear();
    const long count = Screens.size();
    for (long i = 0; i < count; ++i)
        if (Screens[i])
            screens.push_back(Screens[i]);
}
}