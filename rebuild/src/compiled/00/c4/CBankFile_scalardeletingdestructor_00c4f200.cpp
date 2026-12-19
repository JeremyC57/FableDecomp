class CBankFile { public:
// Leaf: ?CBankFile_scalar_deleting_destructor@@YIPAXPAVCBankFile@@HI@Z
    void* vftable;
};

void __fastcall CBankFile_dtor_00c4f220(CBankFile* file);
#include "engine/CodaMemory.h"   // 0x00C3C370 CodaFree (the GameCODA SDK Memory.obj name the target row defines; C linkage)

void* __fastcall CBankFile_scalar_deleting_destructor(CBankFile* file, int edx_unused, unsigned int flags)
{
    CBankFile_dtor_00c4f220(file);
    if (flags & 1)
        CodaFree(file);
    return file;
}