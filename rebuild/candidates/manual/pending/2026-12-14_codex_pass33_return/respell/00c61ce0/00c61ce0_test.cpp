#define FABLE_RETAIL_AMBIENT_EVENT_MANAGER_PASS33
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CAmbientEvent.h"

FABLE_STATIC_ASSERT(offsetof(CGridListenerHolder,EventManager)==0x38);
FABLE_STATIC_ASSERT(offsetof(CGridListenerLink,Holder)==4);

#include <assert.h>
#include <stdio.h>
#include <string.h>
template<class T> union Storage {
    double align;
    unsigned char image[sizeof(T)];
    T* clear() { memset(image,0,sizeof image); return reinterpret_cast<T*>(image); }
};
template<class T> static void retain(T f){ assert(f!=0); }

int main() {
    Storage<CAmbientEmitter> e[2];
    Storage<CAmbientZone> z[2];
    Storage<CAmbientScene> s[2];
    Storage<CGridCursorWorld> w[2];
    CGridListenerLink link[2];
    CGridListenerHolder holder[2];
    Storage<CSoundEventManager> image[2];
    CSoundEventManager* managers[]={image[0].clear(),image[1].clear()};
    CPKVoiceHandle h[2];
    for(unsigned i=0;i<65536;++i) {
        CAmbientEmitter* emitter=e[i&1].clear();
        emitter->Zone=z[(i>>1)&1].clear();
        CAmbientScene* scene=s[(i>>2)&1].clear();
        emitter->Zone->Scene=scene;
        CGridCursorWorld* world=w[(i>>3)&1].clear();
        scene->Grid.World=world;
        CGridListenerLink* root=&link[(i>>4)&1];
        world->Link=root;
        root->Holder=&holder[(i>>5)&1];
        if (i&64) world->Link=0;
        assert(h[(i>>7)&1].GetContext(emitter)==world->Link);
    }
    puts("00c61ce0_TEST PASS 65536 cases");
    return 0;
}
