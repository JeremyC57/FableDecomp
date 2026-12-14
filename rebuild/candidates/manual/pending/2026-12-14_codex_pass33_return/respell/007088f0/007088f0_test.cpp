#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <new>
#include <cstring>
#include "engine/CEnginePrimitiveThemeChannelDesc.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/EEnginePrimitiveType.h"
class C3DAnimationInterpolator { public: unsigned data[5]; };
class C3DPositionInterpolator { public: unsigned data[7]; };
class C3DOrientationInterpolator { public: unsigned data[13]; };
class CRGBColour { public: unsigned char b,g,r,a; };
class CEnginePrimitiveAnimatingMesh {
public:
    unsigned data[36];
    CEnginePrimitiveAnimatingMesh(unsigned __int64, unsigned long, const C3DAnimationInterpolator&,
        const C3DPositionInterpolator&, const C3DOrientationInterpolator&,float,bool,unsigned char,CRGBColour,
        float,EEngineInterpolationSet,const CEnginePrimitiveThemeChannelDesc&,bool);
};
int main()
{
    for (unsigned seed=0;seed<8192;++seed) {
        C3DAnimationInterpolator anim;
        C3DPositionInterpolator pos;
        C3DOrientationInterpolator rot;
        CEnginePrimitiveThemeChannelDesc theme;
        theme.ChannelIndex0=static_cast<unsigned char>(seed);
        theme.ChannelIndex1=63;
        theme.ChannelBlendFactor=137;
        theme.Pad=123;
        unsigned resource[2]={0,seed+1},other[2]={0,seed+2};
        unsigned* first=(seed&1)?resource:0;
        unsigned* last=(seed&2)?((seed&4)?resource:other):0;
        for (unsigned i=0;i<7;++i)pos.data[i]=seed+237*i;
        for (unsigned i=0;i<13;++i)rot.data[i]=seed+6721*i;
        anim.data[0]=anim.data[1]=anim.data[3]=0;
        anim.data[2]=reinterpret_cast<unsigned>(first);
        anim.data[4]=reinterpret_cast<unsigned>(last);
        CRGBColour tint={32,76,164,static_cast<unsigned char>(seed)};
        unsigned storage[36];
        memset(storage,0xa4,sizeof storage);
        CEnginePrimitiveAnimatingMesh* p=new(storage) CEnginePrimitiveAnimatingMesh(seed,seed+15,
            anim,pos,rot,seed/4.0f,(seed&8)!=0,static_cast<unsigned char>(seed),tint,
            seed/64.0f,static_cast<EEngineInterpolationSet>(seed%3),theme,(seed&16)!=0);
        const unsigned char* bytes=reinterpret_cast<const unsigned char*>(p);
        assert(storage[0]==ENGINE_PRIMITIVE_ANIMATING_MESH && storage[1]==seed%3 && storage[3]==seed+15);
        assert(!bytes[8] && !bytes[9] && !bytes[10] && bytes[11]==0xa4);
        assert(*reinterpret_cast<const float*>(bytes+16)==seed/4.0f);
        assert(*reinterpret_cast<const float*>(bytes+20)==seed/64.0f);
        assert(bytes[24]==seed%256 && bytes[25]==0xa4+unsigned((seed&8)!=0));
        assert(storage[7] && storage[14] && storage[27] && storage[28] && storage[28]==storage[30]);
        assert(!memcmp(storage+8,pos.data+1,24) && !memcmp(storage+15,rot.data+1,48));
        assert(storage[29]==anim.data[2] && storage[31]==anim.data[4] && !storage[32]);
        assert(resource[1]==seed+1+unsigned(first==resource)+unsigned(last==resource));
        assert(other[1]==seed+2+unsigned(last==other));
        assert(!memcmp(storage+33,&theme,4) && !memcmp(storage+34,&tint,4) && bytes[140]==unsigned((seed&16)!=0));
    }
    puts("007088f0_TEST PASS 8192 interpolator, shared blend, theme, tint and bit-mask cases");
}
