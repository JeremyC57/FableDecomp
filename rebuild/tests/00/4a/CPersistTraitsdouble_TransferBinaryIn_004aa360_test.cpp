// Behaviour test for 0x004AA360, CPersistTraits<double>::TransferBinaryIn: the stream holds a 4-byte integer, the caller gets it as a double. It links the row's object.
// Checked: the value, the chunk pointer, the position and the bytes left; the call for the overflow when the chunk has less than 4 bytes; nothing is read when the position leaves 0 to 0x7FFFFFFF.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@TransferBinaryIn@16=?TransferBinaryIn@?$CPersistTraits@N@@QAEXAAVCMemoryDataInputStream@@AAN@Z")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")

extern "C" void __fastcall TransferBinaryIn(void* traits, int, void* stream, double* value);

// +0x04 position, +0x0C chunk pointer, +0x14 bytes left in the chunk
static unsigned long g_stream[8];
static unsigned char g_data[8];
static int g_overflows, g_bad;

extern "C" void __fastcall Overflow(void* stream, int, unsigned char* buffer, long size)
{
    ++g_overflows;
    if (stream != g_stream || size != 4) { g_bad = 1; return; }
    long value = -7;
    std::memcpy(buffer, &value, 4);
}

static void Set(long value, unsigned long position, long left)
{
    for (int i = 0; i < 8; ++i) g_stream[i] = 0xABABABAB;
    std::memcpy(g_data, &value, 4);
    g_stream[1] = position; g_stream[3] = (unsigned long)g_data; g_stream[5] = left;
}

static bool Others()
{
    return g_stream[0] == 0xABABABAB && g_stream[2] == 0xABABABAB && g_stream[4] == 0xABABABAB && g_stream[6] == 0xABABABAB && g_stream[7] == 0xABABABAB;
}

int main()
{
    static const long values[] = { 0, 1, -1, 123456789, 0x7fffffff, (long)0x80000000 };
    double value;
    for (int i = 0; i < 6; ++i) {
        Set(values[i], 100, 8); value = 0.5;
        TransferBinaryIn(0, 0, g_stream, &value);
        if (value != (double)values[i] || g_stream[1] != 104 || g_stream[3] != (unsigned long)(g_data + 4) || g_stream[5] != 4 || !Others()) { std::printf("004aa360_TEST FAIL value %d\n", i); return 1; }
    }
    // exactly 4 bytes left: still from the chunk
    Set(42, 0, 4); TransferBinaryIn(0, 0, g_stream, &value);
    if (value != 42.0 || g_stream[5] != 0 || g_overflows != 0) { std::printf("004aa360_TEST FAIL last bytes\n"); return 1; }
    // 3 bytes left: the overflow function reads
    Set(42, 0, 3); TransferBinaryIn(0, 0, g_stream, &value);
    if (value != -7.0 || g_overflows != 1 || g_bad || g_stream[1] != 0 || g_stream[3] != (unsigned long)g_data || g_stream[5] != 3) { std::printf("004aa360_TEST FAIL overflow\n"); return 1; }
    // the last allowed position, and the first one behind it, where the stream stays as it is
    Set(42, 0x7ffffffb, 8); TransferBinaryIn(0, 0, g_stream, &value);
    if (value != 42.0 || g_stream[1] != 0x7fffffff || g_stream[5] != 4) { std::printf("004aa360_TEST FAIL last position\n"); return 1; }
    Set(42, 0x7ffffffc, 8); TransferBinaryIn(0, 0, g_stream, &value);
    if (g_stream[1] != 0x7ffffffc || g_stream[3] != (unsigned long)g_data || g_stream[5] != 8 || g_overflows != 1 || !Others()) { std::printf("004aa360_TEST FAIL position outside\n"); return 1; }
    std::printf("004aa360_TEST PASS\n");
    return 0;
}
