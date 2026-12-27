// CProgressDisplay::IsActive() const -- whether the display is initialised
// Leaf: ?IsActive@CProgressDisplay@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049B460, slot 6 of the class table 0x012388B4.
// Both PDBs have the name (progress_debug_display.obj).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "fable_string.h"
#include "engine/CProgressDisplay.h"

bool CProgressDisplay::IsActive() const
{
    return Initialised;
}
