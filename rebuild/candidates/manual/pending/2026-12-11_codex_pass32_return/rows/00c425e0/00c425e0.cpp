// Leaf: ?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z
// Flags: /EHsc
// DecodeXboxAdpcm is a descriptive name for the game's libpk wrapper.
#include "rebuild_abi.h"
#include "engine/CImaAdpcmCodec.h"

long FABLE_FASTCALL DecodeXboxAdpcm(const void* source, unsigned long sourceBytes,
                                    unsigned long channels, void* destination,
                                    unsigned long capacity)
{
    const unsigned long samplesPerBlock = 64;
    // Each channel stores a four-byte header and two four-bit samples per payload byte.
    const unsigned long compressedBlockBytes = channels * (4 + samplesPerBlock / 2);
    const unsigned long blocks = sourceBytes / compressedBlockBytes;
    const unsigned long decodedBlockBytes = channels * (samplesPerBlock * sizeof(short));
    const unsigned long decodedBytes = decodedBlockBytes * blocks;
    if (decodedBytes > capacity)
        return -1;

    CImaAdpcmCodec codec;
    IMAADPCMWAVEFORMAT format;
    CImaAdpcmCodec::CreateImaAdpcmFormat(static_cast<WORD>(channels), 44100, samplesPerBlock, &format);
    if (!codec.Initialize(&format, CODEC_MODE_DECODE))
        return -1;
    if (!codec.Convert(source, destination, blocks))
        return -1;
    return decodedBytes;
}
