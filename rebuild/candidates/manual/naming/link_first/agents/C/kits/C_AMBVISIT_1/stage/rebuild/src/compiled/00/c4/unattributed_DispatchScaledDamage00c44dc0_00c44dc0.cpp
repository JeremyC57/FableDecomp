// Leaf: ?UpdateVolume@CAmbientEmitter@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: ambient volume path. See PROOF.md.
#define FABLE_RETAIL_AMBIENT_VOLUME_DTOR_DECL   // this file defines ~CAmbientVolumeVisitor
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

void CAmbientEmitter::UpdateVolume()
{
    float level = Zone->Cube.GetLevel();
    CAmbientVolumeVisitor scale(GetAdjustedVolume() * level);
    Channels.ForEach(&scale);
}

// 0x00C45070: nothing to release, only the store of the base's class table 0x012B4150 is left. Its deleting destructor is 0x00C45080 (kit C_AMBVISIT_1).
CAmbientVolumeVisitor::~CAmbientVolumeVisitor()
{
}
