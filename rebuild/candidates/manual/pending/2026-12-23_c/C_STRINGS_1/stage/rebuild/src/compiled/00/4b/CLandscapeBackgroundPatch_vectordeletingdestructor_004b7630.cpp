#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
class CLandscapeBackgroundPatch { public:
// Leaf: ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z
    CWideString m_string;
};

void operator delete(void*);

void* __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor(CLandscapeBackgroundPatch* self, int edx_unused, unsigned int flags)
{
    self->m_string.~CWideString();
    if (flags & 1)
        operator delete(self);
    return self;
}
