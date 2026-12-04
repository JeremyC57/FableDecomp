#include "engine/CImaAdpcmCodec.h"
#include <stdio.h>
#include <string.h>
static int failures;
#define CHECK(x) do { if (!(x)) { printf("line %d failed\n", __LINE__); ++failures; } } while (0)
CImaAdpcmCodec::CImaAdpcmCodec() {}
CImaAdpcmCodec::~CImaAdpcmCodec() {}

void CImaAdpcmCodec::Reset() {

    CHECK(CalculateEncodeAlignment(1,1)==4);CHECK(CalculateEncodeAlignment(2,1)==8);
    CHECK(CalculateEncodeAlignment(1,2)==12);CHECK(CalculateEncodeAlignment(1,17)==12);
    CHECK(CalculateEncodeAlignment(1,18)==20);CHECK(CalculateEncodeAlignment(2,64)==72);

}
int main() { CImaAdpcmCodec c; c.Reset(); if (failures) return 1; puts("00c5f000_TEST PASS SDK codec behavior"); return 0; }
