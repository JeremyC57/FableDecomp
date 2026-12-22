// FindFirstSetBit(unsigned long mask, unsigned long numBytes) -- index of the lowest set bit among the first numBytes*8 bits of mask, -1 when none
// Leaf: ?FindFirstSetBit@@YIHKK@Z
// Retail: Fable.exe @ 0x00A3F860, 40 bytes. Descriptive name (no PDB name found). __fastcall: both callers (0x00AABE0B,
//   0x00AAC03B, a channel-mask walk) load the mask into ecx and the byte width 0x10 into edx, then use the result as a
//   shift count.
// Shape: the bit count is `numBytes << 3` (`shl edx,3`); unsigned index and bound (`jbe` entry test, `jb` back edge);
//   each probe rebuilds `1 << i` (`mov edi,1 ; mov ecx,eax ; shl edi,cl ; test esi,edi`); the miss falls into `or eax,-1`.
// Selection: an inline function in retail: CSoundManagerLH::NewAtmos 0x00A3F140 and the emitter rows 0x00AABD50 and 0x00AABF60 expand it in place,
//   and the two emitter rows also call it. Defined inline here too, so that this copy and theirs are pick-any (a strong copy here is an LNK2005).
// Fidelity: the helper below is scaffolding, not retail: it takes the address, so that VC7.1 emits the function. Never called.
inline int __fastcall FindFirstSetBit(unsigned long mask, unsigned long numBytes)
{
    for (unsigned long i = 0; i < numBytes * 8; ++i)
        if (mask & (1 << i))
            return (int)i;
    return -1;
}

namespace {
int (__fastcall* EmitFindFirstSetBit())(unsigned long mask, unsigned long numBytes)
{
    return FindFirstSetBit;
}
}
