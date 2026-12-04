#include "engine/CImaAdpcmCodec.h"
#include <stdio.h>
#include <string.h>
static int failures;
#define CHECK(x) do { if (!(x)) { printf("line %d failed\n", __LINE__); ++failures; } } while (0)
CImaAdpcmCodec::CImaAdpcmCodec() {}
CImaAdpcmCodec::~CImaAdpcmCodec() {}
WORD __fastcall CImaAdpcmCodec::CalculateEncodeAlignment(WORD channels, WORD samples) {
    CHECK(channels == 1 && samples == 5); return 12;
}

void CImaAdpcmCodec::Reset() {
IMAADPCMWAVEFORMAT f; memset(&f,0,sizeof(f));
    f.wfx.wFormatTag=0x69;f.wfx.cbSize=2;f.wfx.nChannels=1;f.wfx.wBitsPerSample=4;
    f.wSamplesPerBlock=5;f.wfx.nBlockAlign=12;

    CHECK(IsValidImaAdpcmFormat(&f));f.wfx.wFormatTag=1;CHECK(!IsValidImaAdpcmFormat(&f));f.wfx.wFormatTag=0x69;
    f.wfx.cbSize=0;CHECK(!IsValidImaAdpcmFormat(&f));f.wfx.cbSize=2;
    f.wfx.nChannels=0;CHECK(!IsValidImaAdpcmFormat(&f));f.wfx.nChannels=3;CHECK(!IsValidImaAdpcmFormat(&f));f.wfx.nChannels=1;
    f.wfx.wBitsPerSample=8;CHECK(!IsValidImaAdpcmFormat(&f));f.wfx.wBitsPerSample=4;
    f.wfx.nBlockAlign=13;CHECK(!IsValidImaAdpcmFormat(&f));

}
int main() { CImaAdpcmCodec c; c.Reset(); if (failures) return 1; puts("00c5f110_TEST PASS SDK codec behavior"); return 0; }
