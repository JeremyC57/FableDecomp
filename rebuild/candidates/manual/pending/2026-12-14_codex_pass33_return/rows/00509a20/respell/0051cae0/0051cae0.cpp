// Flags: /Gr
// Leaf: ??$__copy@PAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@H@std@@YIPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
namespace std { template Layer* __fastcall __copy(Layer*,Layer*,Layer*,const random_access_iterator_tag&,int*); }
