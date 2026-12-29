// Leaf: ?Visit@CGridFractionVisitor@@UAEXPAUCResourceWorld@@@Z
// 0x00C36CB0. Slot 0 at 012b51e0 is followed by the deleting destructor. Constructor 00c36d80 stores the fraction vector and this vtable. The visitor sends the vector to CAmbientZone::UpdateLevel at 00c36430, matching CGridCursorOwners.h.
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_VISITORS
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

void CGridFractionVisitor::Visit(CResourceWorld* world)
{
    reinterpret_cast<CAmbientZone*>(world)->UpdateLevel(Fraction->Coordinates);
}
