// Behaviour test for CCompressedMemoryDataInputStream::InternalReadUnbuffered (0x00994A40); runs the row's own code: the compressor at +0x20 unpacks into the
// caller's block; a wrong count calls the error callback, when one is installed.
#define FABLE_RETAIL_CAFILE_SETCALLBACKS   // CAFile::SetErrorCallback, for this test
#include "../src/compiled/00/99/CCompressedMemoryDataInputStream_InternalReadUnbuffered_00994a40.cpp"      // the row's own code
#include <cstdio>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("00994a40 FAIL: %s\n", #x); return 1; }
CAFile::ErrorCallbackType CAFile::m_errorCallback;
static long g_errors, g_calls; static unsigned long g_produce, g_size; static void* g_to; static void* g_self; static bool g_end;
static unsigned char out[16]; static void __fastcall OnError() { ++g_errors; }
void CCompressedMemoryDataInputStream::SetPosition(unsigned long size) { CCompressedMemoryDataInputStream::InternalReadUnbuffered(out, size); }   // the way in: the method is private
unsigned long CCompressorZlib::DecompressStream(void* to, unsigned long size, bool& end) { ++g_calls; g_self = this; g_to = to; g_size = size; g_end = end; end = true; return g_produce; }
int main()
{
    static long object[9]; static char zlib[4]; object[8] = reinterpret_cast<long>(zlib);
    CCompressedMemoryDataInputStream* stream = reinterpret_cast<CCompressedMemoryDataInputStream*>(object);
    CAFile::SetErrorCallback(OnError); g_end = true;
    g_produce = 16; stream->CCompressedMemoryDataInputStream::SetPosition(16);
    CHECK(g_calls == 1 && g_self == zlib && g_to == out && g_size == 16 && !g_end && g_errors == 0);
    g_produce = 15; stream->CCompressedMemoryDataInputStream::SetPosition(16); CHECK(g_errors == 1);
    CAFile::SetErrorCallback(0); stream->CCompressedMemoryDataInputStream::SetPosition(16); CHECK(g_errors == 1 && g_calls == 3);
    std::printf("00994a40_TEST PASS\n");
    return 0;
}
