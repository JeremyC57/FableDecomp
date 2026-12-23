#pragma optimize("s", on)
// Leaf: ?DestroyElements_00471a4f@@YIXPAUAutoTinyActiveFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471A4F, 35 bytes: destroy the elements, then free the block.
// Callees: std::__destroy_aux<std::pair<unsigned long, CAnimationEntry>*> 0x00454404, free 0x00BFEA14.
// Name: DestroyElements_00471a4f is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names").
//   The function is std::vector<std::pair<unsigned long, CAnimationEntry> >::_M_clear (STLport 4.6 _vector.h): its caller 0x00471865 is this
//   vector's operator=, and it calls the element's __destroy_aux. The row cannot take that name yet: the landed rows 0x005E2B30, 0x005E2C20 and
//   0x005E31F0 hold copies of the member that are compiled for speed and differ from this size-mode body, and none matches without its copy.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#pragma optimize("s", on)
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
struct AutoTinyActiveFile {   // the vector's first two words
    CEntryPair* First;
    CEntryPair* Last;
};
void __fastcall DestroyElements_00471a4f(AutoTinyActiveFile* self)
{
    std::__destroy_aux(self->First, self->Last, std::__false_type());
    if (self->First != 0)
        free(self->First);
}
