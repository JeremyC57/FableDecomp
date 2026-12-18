// Leaf: ?UpdateLevel@CAmbientZone@@QAEXABVC3DVector@@@Z
// 0x00C36430. Uses UpdateRate at +0x70, InterpolationTime at +0xc8 and the cube at +0x4c. After interpolating the level, calls UpdateEmitters at 00c36340.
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

void CAmbientZone::UpdateLevel(const C3DVector& factors)
{
    Cube.UpdateLevel(1000.0f / Scene->Grid.World->Link->Holder->UpdateRate);
    Cube.InterpolateLevel(factors, Scene->Grid.World->InterpolationTime);
    UpdateEmitters();
}
