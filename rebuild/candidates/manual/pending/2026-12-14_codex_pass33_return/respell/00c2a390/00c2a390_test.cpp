#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"

#include <stdio.h>
#include <string.h>
static unsigned errors;
static void check(bool ok){if(!ok) ++errors;}
template<class T> void require(T t){check(t!=0);}
template<class T> union Image {
    double align;
    unsigned char raw[sizeof(T)];
    T* reset() {memset(raw,0,sizeof(raw));return reinterpret_cast<T*>(raw);}
};
struct Heights : CGridHeightProvider {
    float z;
    CGridCellKey point;
    unsigned calls;
    virtual float GetHeight(CGridCellKey key) {
        ++calls;
        check(point.X==key.X && point.Y==key.Y);
        return z;
    }
    virtual long GetTrackId(CGridCellKey) {check(false);return 0;}
};
int main(){
    CGridCursorWorld world;
    Heights provider;
    for(unsigned i=0;i<65536;++i){
        world.Disabled=(i&4)!=0;
        world.UseDistanceRange=(i&8)!=0;
        world.ProviderDisabled=(i&2)!=0;
        world.Provider=(i&1)?&provider:0;
        provider.point.X=float(i)-65.5f;
        provider.point.Y=9.0f-float(i)*0.5f;
        provider.z=provider.point.X*0.25f+provider.point.Y;
        provider.calls=0;
        bool active=(i&3)==1;
        check(world.GetTrackHeight(provider.point)==(active?provider.z:0.0f));
        check(provider.calls==unsigned(active));
    }
    if(errors) {printf("%u errors\n",errors);return 1;}
    puts("00c2a390_TEST PASS 65536 paths");
    return 0;
}
