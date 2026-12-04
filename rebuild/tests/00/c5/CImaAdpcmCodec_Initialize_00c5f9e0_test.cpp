#include "engine/CImaAdpcmCodec.h"
#include <stdio.h>
#include <string.h>
static int failures;
#define CHECK(x) do { if (!(x)) { printf("line %d failed\n", __LINE__); ++failures; } } while (0)
CImaAdpcmCodec::CImaAdpcmCodec() {}
CImaAdpcmCodec::~CImaAdpcmCodec() {}
BOOL __fastcall CImaAdpcmCodec::IsValidImaAdpcmFormat(LPCIMAADPCMWAVEFORMAT f) { return f->wfx.wFormatTag==0x69; }
BOOL __fastcall CImaAdpcmCodec::DecodeM16(LPBYTE,LPBYTE,UINT,UINT,UINT,LPINT,LPINT) { return 1; }
BOOL __fastcall CImaAdpcmCodec::DecodeS16(LPBYTE,LPBYTE,UINT,UINT,UINT,LPINT,LPINT) { return 2; }
BOOL __fastcall CImaAdpcmCodec::EncodeM16(LPBYTE,LPBYTE,UINT,UINT,UINT,LPINT,LPINT) { return 3; }
BOOL __fastcall CImaAdpcmCodec::EncodeS16(LPBYTE,LPBYTE,UINT,UINT,UINT,LPINT,LPINT) { return 4; }

void CImaAdpcmCodec::Reset() {
IMAADPCMWAVEFORMAT f; memset(&f,0,sizeof(f));
    f.wfx.wFormatTag=0x69;f.wfx.cbSize=2;f.wfx.nChannels=1;f.wfx.wBitsPerSample=4;
    f.wSamplesPerBlock=5;f.wfx.nBlockAlign=12;

    f.wfx.wFormatTag=0;CHECK(!Initialize(&f,CODEC_MODE_DECODE));f.wfx.wFormatTag=0x69;
    for (int mode=0;mode<4;++mode) for (int ch=1;ch<=2;++ch) {
        f.wfx.nChannels=(WORD)ch;m_nStepIndexL=85;m_nStepIndexR=71;
        CHECK(Initialize(&f,(CODEC_MODE)mode));CHECK(m_pfnConvert(0,0,0,0,0,0,0)==(mode?2:0)+ch);
        CHECK(m_cmCodecMode==mode && m_wfxEncode.wfx.nChannels==ch && m_nStepIndexL==0 && m_nStepIndexR==0);
    }

}
int main() { CImaAdpcmCodec c; c.Reset(); if (failures) return 1; puts("00c5f9e0_TEST PASS SDK codec behavior"); return 0; }
