#ifndef FABLE_LIBPK_CRACBUFFER_H
#define FABLE_LIBPK_CRACBUFFER_H
// CRACBuffer (PKRACBuffer.cpp of libpk): a byte range seen as blocks of a device, 0x18 bytes, no class table. Descriptive names (libpk has no PDB); layout and
// members as the landed rows 0x00C4C080 (constructor) and 0x00C3BF30 (its user) have them.
class CRACBuffer {
public:
    unsigned char* m_pBase;                                     // +0x00
    unsigned long  m_size;                                      // +0x04
    unsigned long  m_offset;                                    // +0x08
    unsigned long  m_alignment;                                 // +0x0c
    unsigned long  m_headPadding;                               // +0x10 offset modulo the alignment
    unsigned long  m_tailPadding;                               // +0x14 bytes after head and size up to the next alignment boundary

    CRACBuffer(unsigned char* base, unsigned long size, unsigned long offset, unsigned long alignment);   // 0x00C4C080
    ~CRACBuffer();                                              // 0x00C4BF90
    bool IsAligned(unsigned long value);                        // 0x00C4BFA0
    unsigned long GetAlignment();                               // 0x00C4BFC0
    unsigned long GetAlignedSize(unsigned long count) const;    // 0x00C4BFF0
    unsigned char* GetPointer(unsigned long offset) const;      // 0x00C4C000
    bool IsAligned() const;                                     // 0x00C4C030
    bool IsRangeAligned() const;                                // 0x00C4C050
#ifdef FABLE_RETAIL_CRACBUFFER_BLOCKS
    // Opt-in (rows 0x00C4C010, 0x00C4C020, 0x00C4C1D0, 0x00C4C2C0, 0x00C4C2D0): the other members, with the names that 0x00C3BF30 calls. Declarations only.
    unsigned long GetHeadPadding();                             // 0x00C4C010
    unsigned long GetSize();                                    // 0x00C4C020
    unsigned long CheckAlignmentOffset(unsigned long bytes);    // 0x00C4C1D0 (bytes to blocks)
    unsigned long GetFirstBlock();                              // 0x00C4C2C0
    unsigned long GetBlockCount();                              // 0x00C4C2D0
#endif
};

#endif
