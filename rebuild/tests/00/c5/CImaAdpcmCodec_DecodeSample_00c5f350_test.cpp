#include "engine/CImaAdpcmCodec.h"
#include <stdio.h>
#include <string.h>
static int failures;
#define CHECK(x) do { if (!(x)) { printf("line %d failed\n", __LINE__); ++failures; } } while (0)
CImaAdpcmCodec::CImaAdpcmCodec() {}
CImaAdpcmCodec::~CImaAdpcmCodec() {}

void CImaAdpcmCodec::Reset() {

    CHECK(DecodeSample(0,10,8)==11);CHECK(DecodeSample(7,10,8)==25);
    CHECK(DecodeSample(15,10,8)==-5);CHECK(DecodeSample(2,0,16)==10);
    CHECK(DecodeSample(7,32760,32767)==32767);CHECK(DecodeSample(15,-32760,32767)==-32768);

}
int main() { CImaAdpcmCodec c; c.Reset(); if (failures) return 1; puts("00c5f350_TEST PASS SDK codec behavior"); return 0; }
