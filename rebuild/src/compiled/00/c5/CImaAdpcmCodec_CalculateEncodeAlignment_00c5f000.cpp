// Leaf: ?CalculateEncodeAlignment@CImaAdpcmCodec@@CIGGG@Z
#include "engine/CImaAdpcmCodec.h"


WORD __fastcall CImaAdpcmCodec::CalculateEncodeAlignment(WORD nChannels, WORD nSamplesPerBlock)
{
    const WORD nEncodedSampleBits = nChannels * 4;    // IMAADPCM_BITS_PER_SAMPLE
    const WORD nHeaderBytes = nChannels * 4;          // IMAADPCM_HEADER_LENGTH
    int nBlockAlign;

    nBlockAlign = nSamplesPerBlock - 1;               // the first sample lives in the header
    nBlockAlign *= nEncodedSampleBits;
    nBlockAlign += 7;
    nBlockAlign /= 8;

    nBlockAlign += 7;                                 // the stereo encoder wants whole DWORD pairs
    nBlockAlign /= 8;
    nBlockAlign *= 8;

    nBlockAlign += nHeaderBytes;
    return (WORD)nBlockAlign;
}