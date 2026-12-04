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

    IMAADPCMWAVEFORMAT f;memset(&f,0x5a,sizeof(f));CreateImaAdpcmFormat(1,22050,5,&f);
    CHECK(f.wfx.wFormatTag==0x69 && f.wfx.nChannels==1 && f.wfx.nSamplesPerSec==22050 && f.wfx.nAvgBytesPerSec==52920);
    CHECK(f.wfx.nBlockAlign==12 && f.wfx.wBitsPerSample==4 && f.wfx.cbSize==2 && f.wSamplesPerBlock==5);

}
int main() { CImaAdpcmCodec c; c.Reset(); if (failures) return 1; puts("00c5f070_TEST PASS SDK codec behavior"); return 0; }
