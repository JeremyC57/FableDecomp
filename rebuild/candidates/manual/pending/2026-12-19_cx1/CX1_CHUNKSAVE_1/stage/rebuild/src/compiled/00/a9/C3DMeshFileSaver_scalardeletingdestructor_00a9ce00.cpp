// Leaf: ?C3DMeshFileSaver_scalar_deleting_destructor@@YIPAXPAUC3DMeshFileSaver@@HI@Z
#define FABLE_RETAIL_CCHUNKEDFILESAVER
#include "engine/CChunkedFile.h"                // CChunkedFileSaver: the shared Ego_r.pdb model (vftable 0x0129E46C, destructor 0x00AA7580)

struct C3DMeshFileSaver : CChunkedFileSaver {
};
void operator delete(void*);

void* __fastcall C3DMeshFileSaver_scalar_deleting_destructor(C3DMeshFileSaver* saver, int edx_unused, unsigned int flags)
{
    saver->CChunkedFileSaver::~CChunkedFileSaver();   // the base destructor 0x00AA7580, called directly (the derived destructor adds nothing)
    if (flags & 1)
        operator delete(saver);
    return saver;
}