// Leaf: ?GetTrackHeight@CGridCursorWorld@@QAEMABUCGridCellKey@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: 00C36EA0 uses this spelling. Provider +D0, flag +CC, slot zero receives a by-value grid key.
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

float CGridCursorWorld::GetTrackHeight(const CGridCellKey& key)
{
    if (Provider && !ProviderDisabled)
        return Provider->GetHeight(key);
    return 0.0f;
}
