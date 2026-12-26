// CEmitterClearCellsVisitor::Visit(CAmbientEmitter*) -- empties the cell array of each emitter (0x00C44B40)
// Leaf: ?Visit@CEmitterClearCellsVisitor@@UAEXPAVCAmbientEmitter@@@Z
// 0x00C36240. Slot 0 at 012b50dc is followed by the deleting destructor. Calls 00c44b40, clearing the count of the cell array at emitter +0x80 via 00c61c50.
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
#define FABLE_RETAIL_AMBIENT_EMITTER_VISITORS
#define FABLE_RETAIL_AMBIENT_EMITTER_CLEARCELLS
#include "libpk/CAmbientEvent.h"

void CEmitterClearCellsVisitor::Visit(CAmbientEmitter* emitter)
{
    emitter->ClearCells();
}
