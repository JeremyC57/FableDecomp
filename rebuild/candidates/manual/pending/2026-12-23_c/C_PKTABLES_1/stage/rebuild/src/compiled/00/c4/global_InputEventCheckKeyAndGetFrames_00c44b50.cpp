// naming wave 20 (chunk 687): the +0x80 object is a libpk CPKArray (GetCapacity 0x00C61BC0, descriptive); the other member names stay descriptive
// Leaf: ?AddCell@CAmbientEmitter@@QAEXK@Z
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ?InputEvent_CheckKeyAndGetFrames@InputEventOwner@@QAEXK@Z.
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
#define FABLE_RETAIL_AMBIENT_EMITTER_ADDCELL
#include "libpk/CAmbientEvent.h"

void CAmbientEmitter::AddCell(unsigned long index)
{
    if (index < Cells.GetCapacity())
        Cells.Add(index);
}