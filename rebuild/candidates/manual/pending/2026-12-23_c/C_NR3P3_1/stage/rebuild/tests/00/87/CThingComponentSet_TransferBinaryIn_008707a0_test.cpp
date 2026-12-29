// Behaviour test for 0x008707A0 CThingComponentSet::TransferBinaryIn(CMemoryDataInputStream&), linked with the row's object (the test only declares the
// function): the entry count is read, the vector resized to it with a default entry, the nine-byte entries read over the array and the four bytes of the
// end marker skipped. Every read takes the bytes from the current chunk when they fit, else it goes to ReadWithSrcChunkOverflow; a read that would end
// beyond position 0x7fffffff does nothing.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[64]; static void Log(char c) { int n = (int)strlen(g_log); if (n < 63) { g_log[n] = c; g_log[n + 1] = 0; } }
class CDataInputStream { friend class CMemoryDataInputStream; void ReadWithSrcChunkOverflow(unsigned char* buffer, long size); };
class CMemoryDataInputStream : public CDataInputStream { public:
    void* Vtable; unsigned long Position; long Pad08; const unsigned char* PData; long Pad10; long Remaining;
};
template <class T, long N> class CSmallVector { public: T* Start; signed char Size; void resize(long n, const T& fill); };
class CThingComponentSet { public:
    class CEntry { public: unsigned char Data[9]; };
    CSmallVector<CEntry, 8> Entries;
    void TransferBinaryIn(CMemoryDataInputStream& stream);
};
static unsigned char g_array[1200]; static long g_count = 0; static bool g_defaultFill = false; static void* g_vector = 0;
static unsigned char* g_buffer[4]; static long g_size[4]; static int g_overflows = 0; static unsigned char g_file[1400]; static CMemoryDataInputStream* g_stream = 0;
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size)                                              // 0x00993CA0
{
    Log('O'); if (g_overflows < 4) { g_buffer[g_overflows] = buffer; g_size[g_overflows] = size; } ++g_overflows;
    if ((void*)this != (void*)g_stream) Log('!');
    memcpy(buffer, g_file + g_stream->Position, size); g_stream->Position += size;
}
template <> void CSmallVector<CThingComponentSet::CEntry, 8>::resize(long n, const CThingComponentSet::CEntry& fill)            // 0x00870370
{
    static const unsigned char empty[9] = { 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 0 };
    Log('R'); g_count = n; g_vector = this; g_defaultFill = memcmp(fill.Data, empty, 9) == 0;
    if (n > 0) { Start = (CThingComponentSet::CEntry*)g_array; Size = (signed char)n; } else { Start = 0; Size = 0; }
}
static CMemoryDataInputStream s; static CThingComponentSet g_set;
static void Prepare(long count, long remaining)
{
    int i; for (i = 0; i < (int)sizeof(g_file); ++i) g_file[i] = (unsigned char)(i * 7 + 3);
    memcpy(g_file, &count, 4); memset(g_array, 0x5A, sizeof(g_array)); memset(&g_set, 0x5A, sizeof(g_set)); memset(&s, 0x11, sizeof(s));
    s.Position = 0; s.PData = g_file; s.Remaining = remaining; g_stream = &s; g_log[0] = 0; g_overflows = 0; g_count = -99; g_vector = 0; g_defaultFill = false;
}
static bool Array(int entries)
{
    if (entries > 0 && memcmp(g_array, g_file + 4, entries * 9) != 0) return false;
    for (int i = entries * 9; i < (int)sizeof(g_array); ++i) if (g_array[i] != 0x5A) return false;
    return s.Vtable == (void*)0x11111111 && s.Pad08 == 0x11111111 && s.Pad10 == 0x11111111;
}
int main()
{
    int n;
    for (n = 0; n <= 127; ++n) {                               // everything is in the chunk, the last read takes its last byte
        Prepare(n, 8 + 9 * n); g_set.TransferBinaryIn(s);
        CHECK(strcmp(g_log, "R") == 0 && g_count == n && g_defaultFill && g_vector == &g_set && Array(n));
        CHECK(s.Position == (unsigned long)(8 + 9 * n) && s.Remaining == 0 && s.PData == g_file + 8 + 9 * n);
    }
    Prepare(3, 100); g_set.TransferBinaryIn(s);
    CHECK(s.Position == 35 && s.Remaining == 65 && s.PData == g_file + 35 && Array(3));
    Prepare(3, 34); g_set.TransferBinaryIn(s);                 // the end marker does not fit: only its read overflows
    CHECK(strcmp(g_log, "RO") == 0 && g_size[0] == 4 && s.Remaining == 3 && s.PData == g_file + 31 && s.Position == 35 && Array(3));
    Prepare(3, 30); g_set.TransferBinaryIn(s);                 // the entries do not fit, one byte short; then the marker still finds the old chunk
    CHECK(strcmp(g_log, "RO") == 0 && g_buffer[0] == g_array && g_size[0] == 27 && s.Remaining == 22 && s.PData == g_file + 8 && s.Position == 35 && Array(3));
    Prepare(2, 3); g_set.TransferBinaryIn(s);                  // nothing fits
    CHECK(strcmp(g_log, "OROO") == 0 && g_count == 2 && g_size[0] == 4 && g_buffer[1] == g_array && g_size[1] == 18 && g_size[2] == 4 && s.Remaining == 3 && s.PData == g_file && s.Position == 26 && Array(2));
    Prepare(-5, 64); g_set.TransferBinaryIn(s);                // a negative count reads no entries
    CHECK(strcmp(g_log, "R") == 0 && g_count == -5 && s.Position == 8 && Array(0) && g_set.Entries.Start == 0 && g_set.Entries.Size == 0);
    Prepare(200, 64); g_set.TransferBinaryIn(s);               // the size of the vector counts, and it is a signed byte
    CHECK(strcmp(g_log, "R") == 0 && g_count == 200 && s.Position == 8 && Array(0));
    Prepare(200, 64); s.Position = 5000; g_set.TransferBinaryIn(s);         // the same further on in the stream, where a negative step would be a valid position
    CHECK(strcmp(g_log, "R") == 0 && s.Position == 5008 && s.Remaining == 56 && s.PData == g_file + 8 && Array(0));
    Prepare(3, 100); s.Position = 0x7ffffffb; g_set.TransferBinaryIn(s);    // the count ends at 0x7fffffff, the rest would go beyond
    CHECK(strcmp(g_log, "R") == 0 && g_count == 3 && s.Position == 0x7ffffffful && s.Remaining == 96 && Array(0));
    printf("008707a0_TEST PASS\n");
    return 0;
}
