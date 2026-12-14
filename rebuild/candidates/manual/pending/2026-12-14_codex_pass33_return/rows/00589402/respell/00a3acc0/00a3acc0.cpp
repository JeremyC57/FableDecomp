// Flags: /O2 /Oy /W3
// Leaf: ??1CCompressorZlib@@UAE@XZ
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CCOMPRESSORZLIB
#include "rebuild_abi.h"
#include "engine/CCompressorZlib.h"

extern "C" int FABLE_CDECL z_inflateEnd(z_stream_s*);
extern "C" int FABLE_CDECL z_deflateEnd(z_stream_s*);

CCompressorZlib::~CCompressorZlib()
{
    if (ZlibInitialised) {
        if (Compressing) {
            z_deflateEnd(&Stream);
            ZlibInitialised = false;
        } else {
            z_stream_s& stream = Stream;
            z_inflateEnd(&stream);
            stream.next_in = 0;
            stream.next_out = 0;
            stream.avail_in = 0;
            stream.avail_out = 0;
            ZlibInitialised = false;
        }
    }
}
