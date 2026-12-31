// std::vector<const NHeroInformationScreens::CBase*>::erase(iterator first, iterator last) -- move the tail down over the erased pointers and set the new finish
// Leaf: ?erase@?$vector@PBVCBase@NHeroInformationScreens@@V?$allocator@PBVCBase@NHeroInformationScreens@@@std@@@std@@QAEPAPBVCBase@NHeroInformationScreens@@PAPBV34@0@Z
#include "rebuild_abi.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#include "stlport/fable_containers.h"
namespace NHeroInformationScreens { class CBase; }
template std::vector<const NHeroInformationScreens::CBase*>::iterator std::vector<const NHeroInformationScreens::CBase*>::erase(iterator, iterator);
