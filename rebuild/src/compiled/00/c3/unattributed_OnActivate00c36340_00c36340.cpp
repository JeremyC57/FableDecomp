// Leaf: ?UpdateEmitters@CAmbientZone@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// 0x00C36340. Hands the 012b50d4 visitor to list slot 10 at zone +0x14, calling Update on each emitter.
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_ZONE_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_AMBIENT_CUBE_UPDATELEVEL
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"

struct CParam_012b50d4 {
    virtual void v00();
    CParam_012b50d4() { }
    ~CParam_012b50d4() { }
};

void CAmbientZone::UpdateEmitters()
{
    CParam_012b50d4 parameter;
    Emitters.ForEach(reinterpret_cast<CAmbientEmitterVisitor*>(&parameter));
}
