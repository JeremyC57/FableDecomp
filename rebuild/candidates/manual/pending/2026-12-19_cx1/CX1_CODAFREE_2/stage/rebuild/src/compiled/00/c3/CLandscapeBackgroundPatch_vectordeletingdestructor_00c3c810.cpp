// Leaf: ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z
class CLandscapeBackgroundPatch { public:
    void* vftable;
};

void __fastcall CLandscapeBackgroundPatch_dtor_00c331a0(CLandscapeBackgroundPatch* self);
#include "engine/CodaMemory.h"   // 0x00C3C370 CodaFree (the GameCODA SDK Memory.obj name the target row defines; C linkage)

void* __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor(CLandscapeBackgroundPatch* self, int edx_unused, unsigned int flags)
{
    CLandscapeBackgroundPatch_dtor_00c331a0(self);
    if (flags & 1)
        CodaFree(self);
    return self;
}