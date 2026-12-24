// LACING_ADJUST(long bytes) -- libvorbis 1.0.1 lib/bitrate.c, static: size of a packet with its lacing values
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C9CB60.
// Leaf: @LACING_ADJUST@4
// Vendor-proof: libvorbis-1.0.1(lib/bitrate.c) @LACING_ADJUST@4 -- 24 bytes verified against Fable.exe 0x00C9CB60
extern "C" long __fastcall LACING_ADJUST(long bytes)
{
    return bytes / 255 + 1 + bytes;
}
