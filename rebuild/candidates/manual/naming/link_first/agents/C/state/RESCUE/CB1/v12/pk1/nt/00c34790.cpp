// CPKRiffReader deleting destructor (slot 0 of 0x012B4FAC).
// Leaf: ??_GCPKRiffReader@@UAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34790.
#define FABLE_RETAIL_CPKRIFFREADER_DTOR
#include "libpk/CPKRiffReader.h"
namespace {
CPKRiffReader* MakeOne()
{
    return new CPKRiffReader;
}
}
