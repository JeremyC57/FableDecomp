// CScratchBuffer::Lock(void**) -- gives the buffer's memory out once: false while it is locked
// Leaf: ?Lock@CScratchBuffer@@QAE_NPAPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F4980.
// Name: as in the PDB name sets.
class CScratchBuffer { public:
    int   field_0;
    int   field_4;
    void* Data;           // +0x08 (name descriptive)
    bool  Locked;         // +0x0c (name descriptive)

    bool Lock(void** data);
};

bool CScratchBuffer::Lock(void** data)
{
    if (!Locked) {
        *data = Data;
        Locked = true;
        return true;
    }
    return false;
}
