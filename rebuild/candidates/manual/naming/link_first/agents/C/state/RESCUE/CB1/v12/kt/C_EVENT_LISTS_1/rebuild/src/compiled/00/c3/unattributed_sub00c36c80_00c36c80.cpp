// CGridRestartVisitor::Visit(CResourceWorld*) -- clears the emitter cells of each resource world (0x00C36480)
// Leaf: ?Visit@CGridRestartVisitor@@UAEXPAUCResourceWorld@@@Z
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ?Visit@CGridRestartVisitor@@UAEXPAX@Z.
// 0x00C36C80. Slot 0 at 012b51c8 is followed by the deleting destructor. CGridCursor::Restart at 00c36db0 dispatches this through slot 10 of Items. It calls 00c36480 to clear the emitter cells.
#define FABLE_RETAIL_AMBIENT_ZONE_RESTART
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
#include "libpk/CGridCursorVisitors.h"

void CGridRestartVisitor::Visit(CResourceWorld* item)
{
    reinterpret_cast<CAmbientZone*>(item)->Restart();
}
