#define FABLE_RETAIL_AMBIENT_VOLUME_PASS33
#define FABLE_RETAIL_AMBIENT_VISITORS_PASS33
#define FABLE_RETAIL_AMBIENT_GAIN_PASS33
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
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
#include "libpk/CAudioParamBlock.h"
FABLE_STATIC_ASSERT(offsetof(CAmbientEmitter,Channels)==0x50);
FABLE_STATIC_ASSERT(sizeof(CAmbientVolumeVisitor)==8);
FABLE_STATIC_ASSERT(offsetof(CUnprovenListItem_012b4190,Peak)==12);

#include <assert.h>
#include <stdio.h>
#include <new>
#include <stdlib.h>
#include <string.h>
template<class T> union Storage {
    double align;
    unsigned char bytes[sizeof(T)];
    T* reset() { memset(bytes,0,sizeof(bytes)); return reinterpret_cast<T*>(bytes); }
};
typedef CUnprovenListItem_012b4190 Item;

static void dispatch(CVtable_012b4150* visitor,Item* item) {
    visitor->Visit(item);
    delete visitor;
}
int main() {
    Item item;
    for (unsigned n=0; n<65536; ++n) {
        float value=(int(n)-32768)*.125f;
        float previous=(int(n%37)-18)*.25f;
        item.Peak=previous;
        CAmbientVolumeVisitor* visitor=new CAmbientVolumeVisitor(value);
        assert(visitor->Volume==value);
        dispatch(visitor,&item);
        assert(item.Peak==(previous<value ? value : previous));
    }
    puts("00c44d80_GROUP PASS");
    return 0;
}
