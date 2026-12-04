#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CTCCreatureHitNotification.h"
#include <stdio.h>
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Geometry;
static Entry makeEntry(float x) {
    return Entry(C3DVector(x,x+1,x+2),C3DVector(x+3,x+4,x+5),x+6);
}
static bool check(const Geometry& points,int count,float start) {
    int n=0;
    for(Geometry::const_iterator it=points.begin();it!=points.end();++it,++n) {
        const Entry& e=*it;
        float x=start+n;
        if(e.Top.X!=x || e.Top.Y!=x+1 || e.Top.Z!=x+2 || e.Bottom.X!=x+3 || e.Bottom.Y!=x+4 || e.Bottom.Z!=x+5 || e.CreationTime!=x+6) return false;
    }
    return n==count;
}
int main() {
    for(int count=0;count<16;++count) {
        Geometry src;
        for (int i=0;i<count;++i) src.push_back(makeEntry((float)i+10));
        const unsigned __int64 handle = (((unsigned __int64)0x76543210u)<<32)|0xabcdefu;
        for (unsigned mode=0;mode<4;++mode) {
            CEnginePrimitiveWeaponTrail out(handle,src,0xfedcab31,count,(CEnginePrimitiveWeaponTrail::EWeaponTrailType)mode,
                    (unsigned char)(200+count),1.25f,3.75f,-4.5f,8.25f,ENGINE_INTERPOLATION_SET_DEFAULT);
            if(!check(out.Trail,count,10)||out.Type!=ENGINE_PRIMITIVE_WEAPON_TRAIL||out.InterpolationSet!=ENGINE_INTERPOLATION_SET_DEFAULT||
                    out.GraphicIndex!=0xfedcab31UL||out.GraphicFrame!=(unsigned long)count||out.TrailType!=(int)mode||
                    out.SkipPoints!=1.25f||out.CurrentTime!=3.75f||out.FallOffTime!=-4.5f||out.FadeStart!=8.25f||
                    out.Alpha!=200+count)return 1;
            if(count) (*out.Trail.begin()).Top.X=123456.0f;
            if(!check(src,count,10))return 2;
        }
    }
    puts("007703b0_TEST PASS 64");
    return 0;
}
