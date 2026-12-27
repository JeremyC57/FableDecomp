// Leaf: ?UpdateEmitters@CAmbientZone@@QAEXXZ
// Naming (kit C_PKTABLES_1, 2026-12-25): the visitor is CAmbientEmitterUpdateVisitor (libpk/CAmbientEmitterVisitors.h).
// Flags: /O2 /Oy /W3 /EHsc
// 0x00C36340. Hands the 012b50d4 visitor to list slot 10 at zone +0x14, calling Update on each emitter.
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_ZONE_PASS32
#define FABLE_RETAIL_AMBIENT_EMITTER_VISITORS
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_AMBIENT_CUBE_UPDATELEVEL
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"

CAmbientEmitterUpdateVisitor::~CAmbientEmitterUpdateVisitor()  // 0x00C366D0
{
}

void CAmbientZone::UpdateEmitters()
{
    CAmbientEmitterUpdateVisitor parameter;
    Emitters.ForEach(&parameter);
}
