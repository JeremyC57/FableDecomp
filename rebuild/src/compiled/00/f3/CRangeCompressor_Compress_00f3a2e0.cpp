// CRangeCompressor::Compress(const unsigned char* source, long count, long stride, unsigned char* dest, const CArray<CScriptEntry>& entries) -- write each column's script entry header (flags, bit width, bias, gap start, set mask, kept mask) and its count values, transformed by the entry and bit-packed into dwords, then the 0x80 end marker; returns the bytes written
// Leaf: ?Compress@CRangeCompressor@@AAEJPBEJJPAEABV?$CArray@UCScriptEntry@CRangeCompressor@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F3A2E0, length 752 bytes (ret 0x14); PDB
// ?Compress@CRangeCompressor@@AAEJPBEJJPAEABV?$CArray@UCScriptEntry@CRangeCompressor@@@@@Z.
// Callees: CalcShuffleOperations 0x00F39E50 (landed); data: the byte-width masks 0x013AC944 (CRangeCompressor::BlockSizeMasks).
// Layout: engine/CRangeCompressor.h (CScriptEntry: 24 bytes, Ego_r.pdb member names; CArray<T> is a public STLport vector). Column i of the source starts i * blockSize bytes in; its values are `stride` bytes apart.
// Shape: the entry is a `const CScriptEntry&` bound once per column (indexing entries[i] at every use re-reads the
// array's begin after each byte store to dest); the column's values are read at `source + j * stride` (a pointer local
// initialised before the loop is loaded ahead of the count test).
#define FABLE_RETAIL_CRANGECOMPRESSOR_BLOCKSIZEMASKS   // BlockSizeMasks 0x013AC944, ?BlockSizeMasks@CRangeCompressor@@0PAKA
#include "engine/CRangeCompressor.h"

// Inlined in retail (private members, Ego_r.pdb / FableWin.pdb).
inline long CRangeCompressor::GetBlockSizeFromFlags(unsigned long flags)
{
    if (flags & 0x40)
        return 4;
    return (flags & 0x20) ? 2 : 1;
}
inline unsigned long CRangeCompressor::ReadVarSizedUInt(const unsigned char* source, long bytes)
{
    if (bytes == 4)
        return *(const unsigned long*)source;
    if (bytes == 2)
        return *(const unsigned short*)source;
    return *source;
}
inline void CRangeCompressor::WriteVarSizedUInt(unsigned long value, unsigned char* dest, long bytes)
{
    if (bytes == 4)
        *(unsigned long*)dest = value;
    else if (bytes == 2)
        *(unsigned short*)dest = (unsigned short)value;
    else
        *dest = (unsigned char)value;
}

long CRangeCompressor::Compress(const unsigned char* source, long count, long stride, unsigned char* dest, const CArray<CScriptEntry>& entries)
{
    long pos = 0;
    unsigned long runMasks[16];
    unsigned long shifts[16];
    for (unsigned long i = 0; i < entries.size(); ++i) {
        const CScriptEntry& entry = entries[i];
        dest[pos] = (unsigned char)entry.Flags;
        dest[pos + 1] = (unsigned char)entry.BitCount;
        pos += 2;
        long runs = 0;
        long blockSize = GetBlockSizeFromFlags(entry.Flags);
        if (entry.Flags & 0x11) {
            WriteVarSizedUInt(entry.RangeBias, dest + pos, blockSize);
            pos += blockSize;
        }
        if (entry.Flags & 2) {
            dest[pos] = (unsigned char)entry.RangeShift;
            ++pos;
        }
        if (entry.Flags & 8) {
            WriteVarSizedUInt(entry.OrMask, dest + pos, blockSize);
            pos += blockSize;
        }
        if (entry.Flags & 4) {
            WriteVarSizedUInt(entry.ShuffleMask, dest + pos, blockSize);
            runs = CalcShuffleOperations(entry.ShuffleMask, runMasks, shifts);
            pos += blockSize;
        }
        long bits = entry.BitCount;
        if (bits > 0) {
            unsigned long acc = 0;
            long accBits = 0;
            for (long j = 0; j < count; ++j) {
                unsigned long value = ReadVarSizedUInt(source + j * stride, blockSize);
                unsigned long flags = entry.Flags;
                if (flags & 0x10)
                    value = (value - entry.RangeBias) & BlockSizeMasks[blockSize];
                if (flags & 8)
                    value &= ~entry.OrMask;
                if (flags & 2)
                    value >>= entry.RangeShift;
                else if (flags & 4) {
                    unsigned long packed = 0;
                    for (long r = 0; r < runs; ++r)
                        packed |= (runMasks[r] & value) >> shifts[r];
                    value = packed;
                }
                if (entry.Flags & 1)
                    value = (value - entry.RangeBias) & BlockSizeMasks[blockSize];
                if (bits == 32) {
                    *(unsigned long*)(dest + pos) = value;
                    pos += 4;
                } else {
                    acc |= value << accBits;
                    accBits += bits;
                    if (accBits >= 32) {
                        *(unsigned long*)(dest + pos) = acc;
                        acc = value >> (bits - accBits + 32);
                        pos += 4;
                        accBits -= 32;
                    }
                }
            }
            if (accBits > 0) {
                *(unsigned long*)(dest + pos) = acc;
                pos += 4;
            }
        }
        source += blockSize;
    }
    dest[pos] = 0x80;
    return pos + 1;
}