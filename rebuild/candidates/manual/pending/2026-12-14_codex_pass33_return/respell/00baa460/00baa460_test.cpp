#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SpriteCase;
#define private private: friend struct SpriteCase; private
#define protected protected: friend struct SpriteCase; protected
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_ZSPRITE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_TYPED_PASS26
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#include "fable_compiler.h"
#include <math.h>
#pragma intrinsic(sqrt)
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"
#undef private
#undef protected
namespace NEngineInternal { CEnginePrimitiveRenderer* GPPrimitiveRenderer; }
using NEngineInternal::GPPrimitiveRenderer;
typedef CEngineInternalPrimitiveRepeatedZSprite Sprite;
template<class T> static T* image() {
    static double bytes[(sizeof(T)+7)/8];
    return reinterpret_cast<T*>(bytes);
}
#define CHECK(x) do { if (!(x)) { printf("failed case %d line %d\n",i,__LINE__); return 1; } } while (0)
int main()
{
    GPPrimitiveRenderer=image<CEnginePrimitiveRenderer>();
    Sprite* sprite=image<Sprite>();
    for(int i=0; i<8192; ++i) {
        float low=float(i%13)-5, high=low+float((i>>4)%17);
        float end=float((i*7)%61)-21, width=float(i%15)-2;
        sprite->FadeInStart=end-width;
        sprite->FadeInEnd=end;
        GPPrimitiveRenderer->MinimumZSpriteAsMeshDistance=low;
        GPPrimitiveRenderer->MaximumZSpriteAsMeshDistance=high;
        CEngineFadeDistance value=sprite->GetTransitionFade();
        float expected=end;
        if(expected<low) expected=low;
        if(expected>high) expected=high;
        CHECK(value.MaxDrawDistance==expected && value.FadeBeginDistance==expected-width);
        CHECK(sprite->FadeInStart==end-width && sprite->FadeInEnd==end);
    }
    puts("8192 transition cases\n00baa460_TEST PASS");
    return 0;
}
