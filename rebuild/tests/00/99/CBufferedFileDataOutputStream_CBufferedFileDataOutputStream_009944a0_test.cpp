// Behaviour test for CBufferedFileDataOutputStream::CBufferedFileDataOutputStream (0x009944A0); runs the row's own code: the line end is CR LF,
// the buffer has the asked size and both positions come from slot 7 of the file, asked once.
#include "../src/compiled/00/99/CBufferedFileDataOutputStream_CBufferedFileDataOutputStream_009944a0.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bases, g_strings, g_allocations, g_positions, g_others; static const char* g_text; static long g_textLength; static const void* g_string; static unsigned int g_size;
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_bases; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CCharString::CCharString(const char* text, long length) { ++g_strings; g_string = this; g_text = text; g_textLength = length; }
void* __cdecl operator new[](unsigned int size) { ++g_allocations; g_size = size; return std::malloc(size); }
struct SFile {                                              // a class table of its own: slot 7 answers the position, slot 9 the length
    virtual long Slot0() { ++g_others; return 1; } virtual long Slot1() { ++g_others; return 1; } virtual long Slot2() { ++g_others; return 1; }
    virtual long Slot3() { ++g_others; return 1; } virtual long Slot4() { ++g_others; return 1; } virtual long Slot5() { ++g_others; return 1; }
    virtual long Slot6() { ++g_others; return 1; } virtual long Slot7() { ++g_positions; return 4096; } virtual long Slot8() { ++g_others; return 1; }
    virtual long Slot9() { ++g_others; return 9999; }
};
#define CHECK(x) if (!(x)) { std::printf("009944a0 FAIL: %s\n", #x); return 1; }
int main()
{
    SFile raw; CAFile& file = reinterpret_cast<CAFile&>(raw);
    CBufferedFileDataOutputStream stream(&file, 256);
    CHECK(g_bases == 1 && g_strings == 1 && g_string == reinterpret_cast<char*>(&stream) + 4);
    CHECK(std::strcmp(g_text, "\r\n") == 0 && g_textLength == -1);
    CHECK(stream.File == &file && g_allocations == 1 && g_size == 256 && stream.Buffer != 0 && stream.BufferSize == 256);
    CHECK(stream.BufferDataSize == 0 && stream.DataStartFilePtr == 0);
    CHECK(g_positions == 1 && g_others == 0 && stream.FileSize == 4096 && stream.FilePos == 4096);
    std::free(stream.Buffer);
    std::printf("009944a0_TEST PASS\n");
    return 0;
}
