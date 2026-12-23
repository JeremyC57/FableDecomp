// Flags: 
// CRangeCompressor::TestRangeBias(const CArray<unsigned long>& in, CArray<unsigned long>& out, CScriptEntry& entry, long bytes) -- find the unsigned and the sign-extended (to `bytes` wide) value ranges of the input, pick the bias that gives the smaller range, write the biased, masked values to `out`, and record the bias in the script entry (flagging it as biased unless flag 0x10 is set)
// Leaf: ?TestRangeBias@CRangeCompressor@@AAEXABV?$CArray@K@@AAV2@AAUCScriptEntry@1@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F3A5D0, length 320 bytes (`ret 10h`). FableWin.pdb
// ?TestRangeBias@CRangeCompressor@@AAEXABV?$CArray@K@@AAV2@AAUCScriptEntry@1@J@Z; CScriptEntry is 24 bytes
// {Flags, BitCount, RangeBias, RangeShift, ShuffleMask, OrMask} (PDB). CArray<unsigned long> is the 12-byte
// retail STLport vector {first, last, end}; resize() is inlined (erase tail through the memmove copy-down
// helper @ 0x00BFEAE6, grow via _M_fill_insert @ 0x004649A3). The byte masks {0, 0xff, 0xffff, 0xffffff,
// 0xffffffff} are CRangeCompressor::BlockSizeMasks 0x013AC944.
// Shape: signed-first declarations (minS, then maxS, minU, maxU copied from it; this order gives the register map and
// sets ebx before the maxU spill), the `minU > value` comparison orientation, and the bias store written in both arms of
// the flag test (`if (!(Flags & 0x10)) { RangeBias = bias; Flags |= 1; } else RangeBias = bias;`): VC7.1 tail-merges
// the store above the branch and keeps the callee-saved pops after the join (a single store before the `if` lets it
// hoist the pops between the test and the store).
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27          // copies of vector<unsigned long>::erase 0x0046496F and
#define FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS   // resize 0x00464931 as retail has them (size-optimized)
#define FABLE_RETAIL_CRANGECOMPRESSOR_BLOCKSIZEMASKS   // BlockSizeMasks 0x013AC944, ?BlockSizeMasks@CRangeCompressor@@0PAKA
#include "engine/CRangeCompressor.h"

void CRangeCompressor::TestRangeBias(const CArray<unsigned long>& in, CArray<unsigned long>& out, CScriptEntry& entry, long bytes)
{
    long minS = in[0];
    long maxS = minS;
    unsigned long minU = minS;
    unsigned long maxU = minS;
    for (unsigned long i = 0; i < in.size(); ++i) {
        unsigned long value = in[i];
        long extended = (value << ((4 - bytes) * 8)) >> ((4 - bytes) * 8);
        if (minU > value)
            minU = value;
        if (maxU < value)
            maxU = value;
        if (minS > extended)
            minS = extended;
        if (maxS < extended)
            maxS = extended;
    }
    unsigned long bias = minU;
    if (maxU - minU > (unsigned long)(maxS - minS))
        bias = minS & BlockSizeMasks[bytes];
    out.resize(in.size());
    for (unsigned long j = 0; j < in.size(); ++j)
        out[j] = (in[j] - bias) & BlockSizeMasks[bytes];
    if (!(entry.Flags & 0x10)) {
        entry.RangeBias = bias;
        entry.Flags |= 1;
    }
    else
        entry.RangeBias = bias;
}