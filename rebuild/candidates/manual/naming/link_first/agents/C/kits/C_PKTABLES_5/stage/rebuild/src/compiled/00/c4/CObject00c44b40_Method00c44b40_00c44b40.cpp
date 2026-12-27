// CAmbientEmitter::ClearCells() -- empties the array of the cells the emitter plays in
// Leaf: ?ClearCells@CAmbientEmitter@@QAEXXZ
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ?Method_00c44b40@CObject_00c44b40@@QAEXXZ. Descriptive: libpk has no PDB or RTTI.
//   Its only caller 0x00C36240 is the visitor that CAmbientZone::ClearEmitterCells 0x00C36390 sends over the emitters, and the neighbour 0x00C44B50 is
//   CAmbientEmitter::AddCell, which appends to the same array.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44B40, 11 bytes: `add ecx,80h ; jmp 0x00C61C50`.
// Callee: CPKArray::RemoveAll 0x00C61C50, on the array at +0x80.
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
#define FABLE_RETAIL_AMBIENT_EMITTER_CLEARCELLS
#include "libpk/CAmbientEvent.h"

void CAmbientEmitter::ClearCells()
{
    Cells.RemoveAll();
}
