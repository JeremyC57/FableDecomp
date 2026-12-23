// CRangeCompressor::Decompress(const unsigned char* data, long count, long stride, void* dest) -- undo Compress: a leading 0 byte means the data is stored raw (copied), else read each column's script entry header and unpack its count bit-packed values (unshuffle, set-mask, bias) into dest, stride bytes apart, until the 0x80 end marker; the time spent and the bytes produced are added to the decompression statistics
// Leaf: ?Decompress@CRangeCompressor@@QAEXPBEJJPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F39ED0, length 783 bytes (ret 0x10); PDB
// ?Decompress@CRangeCompressor@@QAEXPBEJJPAX@Z.
// Callees: the high-resolution clock 0x009E1BC0 (returns a double) at entry and exit, CalcShuffleOperations
// 0x00F39E50 (landed); data: the private statics TotalDecompressTime 0x0143E970 (double), TotalDecompressData 0x0143E978 and BlockSizeMasks
// 0x013AC944.
// Layout: the stream written by the sibling Compress 0x00F3A2E0.
// Shape: each value is written at `column + j * stride` (VC strength-reduces it into the ebx walking pointer; a named
// `out` pointer local moves the bit accumulator into ebx and spills the flags byte); the flags-bit tests in the value
// loop are hoisted by VC into the three byte locals; the bit-count check is a 64-bit range test of blockSize * 8 that
// returns without closing the timer.
#include <string.h>
double __fastcall GFGetTime();                                   // 0x009E1BC0

#define FABLE_RETAIL_CRANGECOMPRESSOR_BLOCKSIZEMASKS   // and TotalDecompressTime, TotalDecompressData: private statics, three PDBs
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
static inline bool IsValidBitCount(__int64 bits) { return bits >= 0 && bits <= 0x7fffffff; }

void CRangeCompressor::Decompress(const unsigned char* data, long count, long stride, void* dest)
{
    TotalDecompressTime -= GFGetTime();
    TotalDecompressData += count * stride;
    if (*data == 0) {
        memcpy(dest, data + 1, count * stride);
        TotalDecompressTime += GFGetTime();
        return;
    }
    ++data;
    unsigned char* column = (unsigned char*)dest;
    unsigned char flags = *data++;
    while (!(flags & 0x80)) {
        long blockSize = GetBlockSizeFromFlags(flags);
        if (!IsValidBitCount(blockSize * 8))
            return;
        long bits = *data++;
        unsigned long bias = 0;
        long gap = 0;
        unsigned long setMask = 0;
        long runs = 0;
        unsigned long runMasks[16];
        unsigned long shifts[16];
        if (flags & 0x11) {
            bias = ReadVarSizedUInt(data, blockSize);
            data += blockSize;
        }
        if (flags & 2)
            gap = *data++;
        if (flags & 8) {
            setMask = ReadVarSizedUInt(data, blockSize);
            data += blockSize;
        }
        if (flags & 4) {
            runs = CalcShuffleOperations(ReadVarSizedUInt(data, blockSize), runMasks, shifts);
            data += blockSize;
        }
        unsigned long mask = (1 << bits) - 1;
        long used = 32;
        if (bits == 0)
            used = 0;
        unsigned long acc = 0;
        for (long j = 0; j < count; ++j) {
            unsigned long value;
            if (bits == 32) {
                value = *(const unsigned long*)data;
                data += 4;
            } else {
                if (used == 32) {
                    acc = *(const unsigned long*)data;
                    data += 4;
                    used = 0;
                }
                value = (acc >> used) & mask;
                used += bits;
                if (used > 32) {
                    acc = *(const unsigned long*)data;
                    value |= (acc << (bits - used + 32)) & mask;
                    data += 4;
                    used -= 32;
                }
            }
            if (flags & 1)
                value = (value + bias) & BlockSizeMasks[blockSize];
            value <<= gap;
            if (flags & 4) {
                unsigned long unpacked = 0;
                for (long r = 0; r < runs; ++r)
                    unpacked |= (value << shifts[r]) & runMasks[r];
                value = unpacked;
            }
            value |= setMask;
            if (flags & 0x10)
                value = (value + bias) & BlockSizeMasks[blockSize];
            WriteVarSizedUInt(value, column + j * stride, blockSize);
        }
        column += blockSize;
        flags = *data++;
    }
    TotalDecompressTime += GFGetTime();
}