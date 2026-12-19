// CVtable_012b8ed4::LockChunk() -- slot 7 of the OpenAL streaming output: the chunk to fill is the object's own inline frame buffer (+0x04)
// Leaf: ?LockChunk@CVtable_012b8ed4@@UAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C574A0, 4 bytes, thiscall, plain `ret`: `lea eax,[ecx+4] ; ret`; slot 7 of 0x012B8ED4 (cell 0x012B8EF0)
//   and of the derived 0x012B8E20 (cell 0x012B8E3C); int3 padding to 0x00C574B0.
// Name (descriptive): the CSalOutput FrameLock slot (CSalOutputDs::FrameLock 0x00C570D0 is slot 7 of 0x012B8D98, CSalOutputNull's
//   inline frame is the same first member). Spelt in this class's landed style, between IsChunkReady 0x00C57AF0 (slot 6) and UnlockChunk
//   0x00C57D80 (slot 8), whose argument is the pointer this returns.
// Layout: the 0x600-byte inline frame at +0x04, as the landed UnlockChunk model has it (+0x604 count, +0x608 OpenAL source).
class CVtable_012b8ed4 {                            // vtable 0x012B8ED4 (no RTTI)
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06();
    virtual void* LockChunk();                      // slot 7
    unsigned char  m_frame[0x600];                  // +0x04
    unsigned long  m_604;                           // +0x604
    unsigned long  m_source;                        // +0x608 OpenAL source name
};

void* CVtable_012b8ed4::LockChunk()
{
    return m_frame;
}
