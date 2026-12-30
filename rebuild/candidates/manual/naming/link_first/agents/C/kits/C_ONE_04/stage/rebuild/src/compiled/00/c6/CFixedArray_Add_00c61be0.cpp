// Leaf: ?Add@CPKArray@@QAEXK@Z
// CPKArray::Add(unsigned long) -- appends a value to a preallocated array (no bounds check)
// Retail: Fable.exe @ 0x00C61BE0, 21 bytes, `ret 4`. Catalog label CCreatureActionBase::GetFramesRemaining is wrong: the body
// stores its argument at Data[Count] (+0x04/+0x08) and increments Count, returning nothing. Only caller 0x00C44B69.
// The name here is behavioural.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_AMBIENT_EMITTER_ADDCELL
#include "libpk/CAmbientEvent.h"

void CPKArray::Add(unsigned long key)
{
    Data[Count] = key;
    ++Count;
}
