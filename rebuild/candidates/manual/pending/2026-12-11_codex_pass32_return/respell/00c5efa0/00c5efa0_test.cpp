#include "engine/CImaAdpcmCodec.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <new>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00c5efa0.cpp"
#endif
#ifndef FABLE_TEST_CODEC_DESTRUCTOR
CImaAdpcmCodec::~CImaAdpcmCodec() {}
#endif

int main()
{
    union Storage {
        unsigned long alignment;
        unsigned char bytes[sizeof(CImaAdpcmCodec)+16];
    } storage;
    unsigned char original[sizeof storage.bytes];
    assert(sizeof(CImaAdpcmCodec)==36);
    for (unsigned seed=0; seed<256; ++seed) {
        for (unsigned offset=0; offset<=16; offset+=4) {
            for (unsigned i=0; i<sizeof storage.bytes; ++i)
                original[i]=storage.bytes[i]=(unsigned char)(seed+i*37);
            CImaAdpcmCodec* codec=new (storage.bytes+offset) CImaAdpcmCodec;
            assert((void*)codec==(void*)(storage.bytes+offset));
            assert(memcmp(storage.bytes,original,sizeof original)==0);
            codec->~CImaAdpcmCodec();
            assert(memcmp(storage.bytes,original,sizeof original)==0);
        }
    }
    puts("1280 codec lifetimes with distinct object representations");
#ifdef FABLE_TEST_CODEC_DESTRUCTOR
    puts("00c5efb0_TEST PASS");
#else
    puts("00c5efa0_TEST PASS");
#endif
}
