// std::__copy(pair<unsigned long, C3DDummyObject>* first, last, result, const random_access_iterator_tag&, int*) -- STLport counted forward copy of the mesh stats' dummy-object pairs, returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A311B0, oracle length 72 bytes.
// Leaf: ??$__copy@PAU?$pair@KVC3DDummyObject@@@std@@PAU12@H@std@@YIPAU?$pair@KVC3DDummyObject@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Identity: STLport 4.6 _algobase.h random-access __copy over 56-byte std::pair<unsigned long, C3DDummyObject> elements (the element
//   copy is C3DDummyObject's implicit operator=, 13 dwords after the key), /Gr: first in ecx, last in edx, `ret 0Ch`. Its only caller
//   C3DMeshStats::InitialiseFromFileData 0x00A2F740 binds
//   ??$__copy@PAU?$pair@KVC3DDummyObject@@@std@@PAU12@H@std@@YIPAU?$pair@KVC3DDummyObject@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z.
// Port (B_STDAUX_1): the row-local SElement56 model is gone; the row explicitly instantiates the stlport/fable_containers.h template
//   over engine/C3DDummyObject.h, a pick-any COMDAT comdat_cmp IDENTICAL to the caller's.
#include "engine/C3DDummyObject.h"
#include "stlport/fable_containers.h"

template std::pair<unsigned long, C3DDummyObject>* FABLE_FASTCALL std::__copy<std::pair<unsigned long, C3DDummyObject>*, std::pair<unsigned long, C3DDummyObject>*, int>(
    std::pair<unsigned long, C3DDummyObject>*, std::pair<unsigned long, C3DDummyObject>*, std::pair<unsigned long, C3DDummyObject>*, const std::random_access_iterator_tag&, int*);
