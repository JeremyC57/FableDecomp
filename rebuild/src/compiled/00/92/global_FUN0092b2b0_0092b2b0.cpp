// std::list<CThingGameObject*>::size() const -- STLport stl/_list.h: the distance from begin() to end(), counted node by node
// Leaf: ?size@?$list@PAVCThingGameObject@@V?$allocator@PAVCThingGameObject@@@std@@@std@@QBEIXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0092B2B0, 24 bytes, thiscall; no caller and no stored address in Fable.exe.
// Name: FableWin.pdb has size() of this list in ai_state_group_apprentice_hero.obj; the function stands behind CAIStateGroup_ApprenticeHero::Update 0x0092B110 of the same object.
// Unit: the inline functions that this one uses, in the order in which VC7.1 writes them, which is the order of their addresses. Thin rows of this file: the constructor of the const_iterator
//   0x0092B230, its ++ 0x0092B240, begin() const 0x0092B250, end() const 0x0092B260, std::__distance 0x0092B270, std::distance 0x0092B290. Here all of them are expanded.
// The element had a made-up type with the address in its name before, another one in each of the seven rows.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_NODE_CTOR
#include "stlport/fable_containers.h"
class CThingGameObject;

typedef std::list<CThingGameObject*> TGameObjectList;
template size_t TGameObjectList::size() const;
