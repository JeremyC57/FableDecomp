#ifndef FABLE_ENGINE_CNAVQUADTREEMAP_H
#define FABLE_ENGINE_CNAVQUADTREEMAP_H
#include "engine/CCountedPointer.h"
#include "engine/C2DBoxI.h"
#include "fable_string.h"
class CNavQuadTree;
class CNavQuadTreeMap {
public:
    CCountedPointer<CNavQuadTree> PQuadTree;
    long Index;
    C2DBoxI MapArea;
    CCharString SectionName;
};
FABLE_STATIC_ASSERT_AT(1160,sizeof(CNavQuadTreeMap)==0x20);
#ifdef FABLE_RETAIL_CNAVQUADTREEMAP_LIST_DTOR_ONE
// Per-TU opt-in (row 0x00A175A0, the deleting destructor of CNavigatorManager): Fable.exe calls ~list<CNavQuadTreeMap> (0x00A17570) there and expands ~list of the
// other list member, so only this destructor is declared without a body. Include stlport/fable_containers.h first. Declaration only.
template<> std::list<CNavQuadTreeMap>::~list();
#endif
#endif
