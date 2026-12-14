// Leaf: ??$__copy@PAVCNavigationPosition@@PAV1@H@std@@YIPAVCNavigationPosition@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
// Descriptive: the 12-byte element is CNavigationPosition from the ActionPoints erase call in Initialise.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CNavigationPosition.h"

namespace std {
template CNavigationPosition* FABLE_FASTCALL __copy<CNavigationPosition*, CNavigationPosition*, int>(
    CNavigationPosition*, CNavigationPosition*, CNavigationPosition*, const random_access_iterator_tag&, int*);
}
