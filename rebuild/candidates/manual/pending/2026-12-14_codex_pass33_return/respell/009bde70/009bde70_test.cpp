#define FABLE_TEST_LINK_SUBJECT
#include <new>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_SUBTITLE_CTOR_DECL_PASS33
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CSUBTITLE_STRUCT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCountedPointer.h"
#include "engine/CMovieSubtitles.h"

long CWideString::NoStrings;
long CCharString::NoStrings;
struct WideProbe : CWideString { static long count() { return NoStrings; } };
struct SoundProbe : CCharString { static long count() { return NoStrings; } };
#ifndef FABLE_TEST_WITH_STRING_CTORS
inline CWideString::CWideString() : PStringData(0) { ++NoStrings; }
inline CCharString::CCharString() : PStringData(0) { ++NoStrings; }
#endif
inline CWideString::~CWideString() { assert(!PStringData); --NoStrings; }
inline CCharString::~CCharString() { assert(!PStringData); --NoStrings; }

int main()
{
    assert(sizeof(CSubTitle)==28);
    CWideString formatted;
    CCharString sound;
    for (unsigned i=0; i<4096; ++i) {
        union Storage { double align; unsigned char data[40]; } image;
        memset(image.data,(int)(i&255),sizeof(image.data));
        CSubTitle* item = new (image.data+4) CSubTitle;
        assert(WideProbe::count()==2 && SoundProbe::count()==2);
        for (unsigned j=0; j<sizeof(image.data); ++j) {
            unsigned char expected=(j>=4 && j<16)?0:(unsigned char)i;
            assert(image.data[j]==expected);
        }
        item->~CSubTitle();
        assert(WideProbe::count()==1 && SoundProbe::count()==1);
    }
    puts("009bde70_TEST PASS 4096 subtitle lifetimes");
    return 0;
}
