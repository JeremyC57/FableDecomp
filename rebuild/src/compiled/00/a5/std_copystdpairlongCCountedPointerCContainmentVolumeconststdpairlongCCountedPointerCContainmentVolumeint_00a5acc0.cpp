// std::__copy(std::pair<long,CCountedPointer<CContainmentVolume> > const* first, std::pair<long,CCountedPointer<CContainmentVolume> > const* last, std::pair<long,CCountedPointer<CContainmentVolume> >* result, std::random_access_iterator_tag const&, int*) -- STLport 4.6 _algobase.h: random-access counted forward copy `for (n = last - first; n > 0; --n) *result++ = *first++`, return the advanced result
// Leaf: ??$__copy@PBU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@std@@PAU12@H@std@@YIPAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@0@PBU10@0PAU10@ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5ACC0, 145 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 0xc`.
// Identity: caller 00a5ae00 std::vector<std::pair<long, CCountedPointer<CContainmentVolume>>, std::allocator<std::pair<long, CCountedPointer<CContainmentVolume>>>>::operator=; caller 00a5ae00 std::vector<std::pair<long, CCountedPointer<CContainmentVolume>>, std::allocator<std::pair<long, CCountedPointer<CContainmentVolume>>>>::operator=; binder ??$__copy@PBU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@std@@PAU12@H@std@@YIPAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@0@PBU10@0PAU10@ABUrandom_access_iterator_tag@0@PAH@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over std::pair<long,CCountedPointer<CContainmentVolume>>.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the release copy equals the landed row (CContainmentVolume 0x00824390)
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CContainmentVolume.h"
template std::pair<long,CCountedPointer<CContainmentVolume> >* std::__copy<std::pair<long,CCountedPointer<CContainmentVolume> > const*,std::pair<long,CCountedPointer<CContainmentVolume> >*,int >(std::pair<long,CCountedPointer<CContainmentVolume> > const*, std::pair<long,CCountedPointer<CContainmentVolume> > const*, std::pair<long,CCountedPointer<CContainmentVolume> >*, std::random_access_iterator_tag const&, int*);
