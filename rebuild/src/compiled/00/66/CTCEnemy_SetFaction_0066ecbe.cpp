// std::vector<const NHeroInformationScreens::CBase*>::vector(size_type, const T&, const allocator&): sized base constructor (0x0066EC8A), then fill_n (0x0066EC31)
// Leaf: ??0?$vector@PBVCBase@NHeroInformationScreens@@V?$allocator@PBVCBase@NHeroInformationScreens@@@std@@@std@@QAE@IABQBVCBase@NHeroInformationScreens@@ABV?$allocator@PBVCBase@NHeroInformationScreens@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066ECBE, size code. Caller: NHeroInformationScreens::CManager::CManager 0x0066EAB7.
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NHeroInformationScreens_CBase.h"
typedef const NHeroInformationScreens::CBase* TScreen;
namespace std { extern template TScreen* __fastcall fill_n<TScreen*, unsigned int, TScreen>(TScreen*, unsigned int, const TScreen&); }   // 0x0066EC31
#pragma optimize("s", on)
template std::vector<TScreen, std::allocator<TScreen> >::vector(unsigned int, const TScreen&, const std::allocator<TScreen>&);
