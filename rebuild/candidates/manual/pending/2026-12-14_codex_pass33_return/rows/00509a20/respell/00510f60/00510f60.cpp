// Flags: /Gr
// Leaf: ??$__uninitialized_copy@PAVCNavigationTransitionPoint@@PAV1@@std@@YIPAVCNavigationTransitionPoint@@PAV1@00ABU__false_type@0@@Z
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CNAVIGATIONTRANSITIONPOINT_CTOR
#include "stlport/fable_containers.h"
#include "engine/CNavQuadTree.h"
typedef CNavigationTransitionPoint Transition;
namespace std { template Transition* __fastcall __uninitialized_copy(Transition*,Transition*,Transition*,const __false_type&); }
