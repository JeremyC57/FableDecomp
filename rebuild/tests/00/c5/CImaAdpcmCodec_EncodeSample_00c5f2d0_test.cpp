#include "engine/CImaAdpcmCodec.h"
#include <stdio.h>
#include <string.h>
static int failures;
#define CHECK(x) do { if (!(x)) { printf("line %d failed\n", __LINE__); ++failures; } } while (0)
CImaAdpcmCodec::CImaAdpcmCodec() {}
CImaAdpcmCodec::~CImaAdpcmCodec() {}

void CImaAdpcmCodec::Reset() {

    int p=100;CHECK(EncodeSample(100,&p,16)==0 && p==102);
    p=0;CHECK(EncodeSample(32767,&p,16)==7 && p==30);
    p=0;CHECK(EncodeSample(-32768,&p,16)==15 && p==-30);
    p=32766;EncodeSample(32767,&p,32);CHECK(p==32767);
    p=-32767;EncodeSample(-32768,&p,32);CHECK(p==-32768);

}
int main() { CImaAdpcmCodec c; c.Reset(); if (failures) return 1; puts("00c5f2d0_TEST PASS SDK codec behavior"); return 0; }
