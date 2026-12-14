// Flags: /Gr
// Leaf: ??$__copy_backward@PAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@H@std@@YIPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_C2DLINEF_NAVIGATION_COPY_PASS33
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_C2DVECTOR
#include "rebuild_abi.h"
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
typedef CNavigationAreaUpdate::CSwitchableBlockage Block;
namespace std {template Layer* __fastcall __copy_backward(Layer*,Layer*,Layer*,const random_access_iterator_tag&,int*);}
