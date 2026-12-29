// CScratchBuffer::Lock(void**) -- gives the buffer's memory out once: false while it is locked
// Leaf: ?Lock@CScratchBuffer@@QAE_NPAPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F4980.
// Name: as in the PDB name sets; base and members from Ego_r.pdb (20 bytes, no shared header yet).
#include "fable_compiler.h"
#include "engine/CInitBaseClass.h"
class CScratchBuffer : public CInitBaseClass { public:
    unsigned char* Buffer;     // +0x08
    bool Locked;               // +0x0c
    long NoBytes;              // +0x10

    bool Lock(void** data);
};

bool CScratchBuffer::Lock(void** data)
{
    if (!Locked) {
        *data = Buffer;
        Locked = true;
        return true;
    }
    return false;
}
