#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SpriteCase;
#define private private: friend struct SpriteCase; private
#define protected protected: friend struct SpriteCase; protected
#define FABLE_RETAIL_REPEATED_SPRITE_FRUSTUM_PASS33
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_CLIPSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_SOURCE_DEST_SUMS
#define FABLE_RETAIL_C2DBOXF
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
#include "engine/CEngineCamera.h"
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
#ifndef FABLE_TEST_WITH_FADE_OWNER
inline CEngineFadeDistance Sprite::GetTransitionFade() const {
    return CEngineFadeDistance(FadeInStart, FadeInEnd);
}
#endif
struct SpriteCase {
    static int run() {
        GPPrimitiveRenderer=image<CEnginePrimitiveRenderer>();
        GPPrimitiveRenderer->ZSpriteDrawDistanceFactor=2;
        GPPrimitiveRenderer->MinimumZSpriteAsMeshDistance=0;
        GPPrimitiveRenderer->MaximumZSpriteAsMeshDistance=100;
        Sprite* sprite=image<Sprite>();
        sprite->FadeInStart=7;
        sprite->FadeInEnd=9;
        sprite->FadeDistance.MaxDrawDistance=15;
        if(sprite->GetTransitionFade().FadeBeginDistance!=7) return 2;
        CEngineCamera& camera=*image<CEngineCamera>();
        camera.CameraDesc.WorldPosition=C3DVector(2,3,4);
        camera.CameraDesc.NearZPlane=9;
        camera.CameraDesc.FarZPlane=23;
        camera.LookVector=C3DVector(0,0,1);
        int passed=0;
        for(int i=0;i<8192;++i) {
            bool ignore=(i&1)!=0;
            int plane=(i>>1)%8;
            float distance=float((i>>4)%40), radius=float((i>>10)%6);
            sprite->BoundingSphere.Center=C3DVector(2,3,distance+4);
            sprite->BoundingSphere.Radius=radius;
            for(int j=0;j<4;++j)
                camera.FrustrumPlanes[j].Normal=C3DVector(0,0,j==plane ? 1.0f : -1.0f);
            bool inRange=distance<=30+radius && distance>=7-radius;
            bool inFrustum=distance>=9-radius && distance<=23+radius && (plane>=4 || distance<=radius);
            bool actual=sprite->Sprite::IsInsideFrustum(camera,ignore);
            CHECK(actual==(inRange && (ignore || inFrustum)));
            passed+=actual;
        }
        printf("8192 frustum cases, %d visible\n00baa4e0_TEST PASS\n",passed);
        return 0;
    }
};
int main() { return SpriteCase::run(); }
