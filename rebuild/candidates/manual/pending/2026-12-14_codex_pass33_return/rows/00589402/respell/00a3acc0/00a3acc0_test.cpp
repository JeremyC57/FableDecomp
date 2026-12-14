#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "rebuild_abi.h"
#define FABLE_RETAIL_CAFILE_ERRORCALLBACK
#include "engine/CAFile.h"
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}


#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#include "engine/CCompressorZlib.h"

static unsigned state, initialised, ended, inflates, deflates, errors, reads;
static bool shortRead;
static unsigned char inBuffer[8], outBuffer[8];
inline CACompressor::CACompressor(long n) : Workspace(0), WorkspaceSize(n), CompressionOn(false), OwnWorkspace(state & 8 ? 24 : 0)
{
    assert(n == 0);
}
inline void CACompressor::CompressAsImage(void*,unsigned long,void*,unsigned long,long,long,long,CCompressionInfo&) { abort(); }
inline void CACompressor::Compress(void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
inline void CACompressor::Decompress(void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
inline void CACompressor::SetQuality(float) { abort(); }
inline void CCompressorZlib::Compress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
inline void CCompressorZlib::CompressAsImage(const void*,unsigned long,void*,unsigned long,long,long,long,CCompressionInfo&) { abort(); }
inline void CCompressorZlib::Decompress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
inline unsigned long FABLE_FASTCALL CCompressorZlib::GetRequiredWorkspaceSize() { return 0; }
inline void CCompressorZlib::Initialise()
{
    ++initialised;
    ZlibInitialised = (state & 1) != 0;
    Compressing = (state & 2) != 0;
    Stream.next_in = inBuffer;
    Stream.avail_in = sizeof(inBuffer);
    Stream.next_out = outBuffer;
    Stream.avail_out = sizeof(outBuffer);
}
static void checkStream(z_stream_s* s)
{
    assert(s->next_in == inBuffer && s->avail_in == sizeof(inBuffer));
    assert(s->next_out == outBuffer && s->avail_out == sizeof(outBuffer));
}
extern "C" inline int FABLE_CDECL z_inflateEnd(z_stream_s* s) { checkStream(s); ++inflates; return 0; }
extern "C" inline int FABLE_CDECL z_deflateEnd(z_stream_s* s) { checkStream(s); ++deflates; return 0; }

int main()
{
    z_stream_s sample = {0};
    sample.next_in = inBuffer;
    sample.next_out = outBuffer;
    sample.avail_in = sizeof(inBuffer);
    sample.avail_out = sizeof(outBuffer);
    assert(z_inflateEnd(&sample) == 0 && z_deflateEnd(&sample) == 0);
    assert(inflates == 1 && deflates == 1);
    for (unsigned i = 0; i != 8192; ++i) {
        state = i;
        const unsigned beforeInflate = inflates, beforeDeflate = deflates;
        { CCompressorZlib compressor; }
        assert(inflates == beforeInflate + unsigned((state & 3) == 1));
        assert(deflates == beforeDeflate + unsigned((state & 3) == 3));
        assert(initialised == i + 1);
    }
    puts("8192 linked stream fixture cases PASS");
    return 0;
}
