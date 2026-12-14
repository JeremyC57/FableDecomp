#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONSTATE_ACCESSORS
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32
#include "engine/C3DAnimationStateAlpha.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
int main(){unsigned input[5],before[5],state=413u;for(unsigned n=0;n<4096;++n){for(unsigned i=0;i!=5;++i){state=state*1664525+1013904223;input[i]=state;}memcpy(before,input,sizeof(input));C3DAnimationStateAlpha* p=reinterpret_cast<C3DAnimationStateAlpha*>(input);assert(p->C3DAnimationStateAlpha::GetType()==C3DAnimationStateBase::TYPE_ANIMATION_STATE_ALPHA);assert(!memcmp(before,input,sizeof(input)));}printf("4096 native alpha state cases\n0070fe20_TEST PASS\n");return 0;}
