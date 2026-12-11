#include <cassert>
#include <cstdio>
#include "engine/CImaAdpcmCodec.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "../00c425e0/00c425e0.cpp"
#else
long __fastcall DecodeXboxAdpcm(const void*,unsigned long,unsigned long,void*,unsigned long);
#endif

static int stage, constructed, destroyed, formatted, initialized, converted;
static CImaAdpcmCodec* active;
static unsigned char source[360], dest[1280];
static unsigned blocks, channels;

CImaAdpcmCodec::CImaAdpcmCodec() {
    assert(!active);active=this;++constructed;
}
CImaAdpcmCodec::~CImaAdpcmCodec() {
    assert(active==this);active=0;++destroyed;
}
void __fastcall CImaAdpcmCodec::CreateImaAdpcmFormat(WORD count,DWORD hz,WORD samples,LPIMAADPCMWAVEFORMAT format) {
    assert(active && count==channels && hz==44100 && samples==64);
    format->wfx.nChannels=count;
    ++formatted;
    if (stage==3) throw 103;
}
BOOL CImaAdpcmCodec::Initialize(LPCIMAADPCMWAVEFORMAT format,CODEC_MODE mode) {
    assert(active==this && mode==CODEC_MODE_DECODE && format->wfx.nChannels==channels);
    ++initialized;
    if (stage==4) throw 104;
    return stage!=1;
}
BOOL CImaAdpcmCodec::Convert(LPCVOID from,LPVOID to,UINT count) {
    assert(active==this && from==source && to==dest && count==blocks);
    ++converted;
    if (stage==5) throw 105;
    return stage!=2;
}

int main() {
    int cases=0,exceptions=0;
    for (channels=1;channels<=2;++channels) for (blocks=0;blocks<=4;++blocks)
    for (int partial=0;partial<2;++partial) for (int shortBuffer=0;shortBuffer<2;++shortBuffer)
    for (stage=0;stage<6;++stage) {
        unsigned required=blocks*channels*128;
        if (shortBuffer && !required) continue;
        constructed=destroyed=formatted=initialized=converted=0;
        long result=0;int seen=0;
        try {
            result=DecodeXboxAdpcm(source,blocks*channels*36+partial*(channels*36-1),channels,dest,required-shortBuffer);
        } catch (int code) { seen=code;++exceptions; }
        bool live=!shortBuffer;
        assert(!active && constructed==live && destroyed==live && formatted==live);
        assert(initialized==(live && stage!=3));
        assert(converted==(live && stage!=1 && stage!=3 && stage!=4));
        if (live && stage>=3) assert(seen==100+stage);
        else { assert(!seen); assert(result==((live && stage==0)?long(required):-1l)); }
        ++cases;
    }
    printf("%d decoder cases, %d exception cleanups\n",cases,exceptions);
    puts("012152d0_TEST PASS");
}
