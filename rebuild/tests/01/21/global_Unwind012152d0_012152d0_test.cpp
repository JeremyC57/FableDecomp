// Test for 0x012152D0, DecodeXboxAdpcm's unwind funclet (C32X): the row object is the parent's TU, so this is the parent's
// landed link test (0x00C425E0); its throwing cases (stages 3-5) leave through this funclet, which must destroy the stack codec once.
// Test for 0x00C425E0 DecodeXboxAdpcm (C32X port of the Codex fixture test kept under rows/012152d0). FABLE_TEST_LINK_SUBJECT:
// DecodeXboxAdpcm runs from the row object. Its out-of-line callees are fixtures under their retail names from the shared
// engine/CImaAdpcmCodec.h: the empty SDK constructor / destructor (0x00C5EFA0 / 0x00C5EFB0), CreateImaAdpcmFormat 0x00C5F070,
// Initialize 0x00C5F9E0 and Convert 0x00C5FA50. They check the arguments the row passes (44100 Hz, 64 samples per block, the decode
// mode, the caller's buffers and the whole-block count), return the failure the case asks for, or throw an int so the row's /EHsc
// cleanup must destroy the stack codec exactly once.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include "rebuild_abi.h"
#include "engine/CImaAdpcmCodec.h"

long FABLE_FASTCALL DecodeXboxAdpcm(const void* source, unsigned long sourceBytes, unsigned long channels, void* destination,
                                    unsigned long capacity);

static int stage, constructed, destroyed, formatted, initialized, converted, failures;
static CImaAdpcmCodec* active;
static unsigned char source[360], dest[1280];
static unsigned blocks, channels;

static void check(bool ok, const char* what)
{
    if (!ok) { if (failures < 20) printf("FAIL %s (channels %u blocks %u stage %d)\n", what, channels, blocks, stage); ++failures; }
}

CImaAdpcmCodec::CImaAdpcmCodec()
{
    check(active == 0, "constructor with a live codec");
    active = this; ++constructed;
}
CImaAdpcmCodec::~CImaAdpcmCodec()
{
    check(active == this, "destructor on another object");
    active = 0; ++destroyed;
}
void __fastcall CImaAdpcmCodec::CreateImaAdpcmFormat(WORD count, DWORD hz, WORD samples, LPIMAADPCMWAVEFORMAT format)
{
    check(active != 0 && count == channels && hz == 44100 && samples == 64, "CreateImaAdpcmFormat arguments");
    format->wfx.nChannels = count;
    ++formatted;
    if (stage == 3) throw 103;
}
BOOL CImaAdpcmCodec::Initialize(LPCIMAADPCMWAVEFORMAT format, CODEC_MODE mode)
{
    check(active == this && mode == CODEC_MODE_DECODE && format->wfx.nChannels == channels, "Initialize arguments");
    ++initialized;
    if (stage == 4) throw 104;
    return stage != 1;
}
BOOL CImaAdpcmCodec::Convert(LPCVOID from, LPVOID to, UINT count)
{
    check(active == this && from == source && to == dest && count == blocks, "Convert arguments");
    ++converted;
    if (stage == 5) throw 105;
    return stage != 2;
}

int main()
{
    int cases = 0, exceptions = 0;
    for (channels = 1; channels <= 2; ++channels)
    for (blocks = 0; blocks <= 4; ++blocks)
    for (int partial = 0; partial < 2; ++partial)
    for (int shortBuffer = 0; shortBuffer < 2; ++shortBuffer)
    for (stage = 0; stage < 6; ++stage) {
        unsigned required = blocks * channels * 128;
        if (shortBuffer && !required) continue;
        constructed = destroyed = formatted = initialized = converted = 0;
        long result = 0; int seen = 0;
        try {
            result = DecodeXboxAdpcm(source, blocks * channels * 36 + partial * (channels * 36 - 1), channels, dest, required - shortBuffer);
        } catch (int code) { seen = code; ++exceptions; }
        bool live = !shortBuffer;
        check(active == 0 && constructed == (int)live && destroyed == (int)live && formatted == (int)live, "codec lifetime");
        check(initialized == (int)(live && stage != 3), "Initialize count");
        check(converted == (int)(live && stage != 1 && stage != 3 && stage != 4), "Convert count");
        if (live && stage >= 3) check(seen == 100 + stage, "exception passed through");
        else { check(seen == 0, "no exception"); check(result == ((live && stage == 0) ? long(required) : -1L), "result"); }
        ++cases;
    }
    printf("%d decoder cases, %d exception cleanups\n", cases, exceptions);
    if (failures || cases != 216 || exceptions != 60) { printf("FAIL %d\n", failures); return 1; }
    printf("012152d0_TEST PASS\n");
    return 0;
}