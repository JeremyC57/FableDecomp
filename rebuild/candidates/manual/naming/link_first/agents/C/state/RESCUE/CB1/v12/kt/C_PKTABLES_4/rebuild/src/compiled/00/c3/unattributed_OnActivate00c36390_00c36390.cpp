// Leaf: ?ClearEmitterCells@CAmbientZone@@QAEXXZ
// Naming (kit C_PKTABLES_5, 2026-12-25): the visitor is CEmitterClearCellsVisitor (libpk/CAmbientEmitterVisitors.h).
// Flags: /O2 /Oy /W3 /EHsc
// 0x00C36390. The 012b50dc visitor goes to slot 10 of the same collection as UpdateEmitters. Its Visit at 00c36240 clears the cell array at emitter +0x80.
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
#define FABLE_RETAIL_AMBIENT_EMITTER_VISITORS
#define FABLE_RETAIL_EMITTER_CLEARCELLS_DTOR_DECL
#include "libpk/CAmbientEvent.h"

CEmitterClearCellsVisitor::~CEmitterClearCellsVisitor()  // 0x00C36730
{
}

void CAmbientZone::ClearEmitterCells()
{
    CEmitterClearCellsVisitor parameter;
    Emitters.ForEach(&parameter);
}
