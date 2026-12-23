// Behaviour test of CPersistContext::Transfer<CDefIndex> (0x004522F4): the CRC text, then the binary read (mode 2) or write (mode 3); nothing in any other mode.
// The three callees are recording stand-ins under their retail names.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CDefIndex.h"
#include "engine/CPersistTraits.h"
#include <cstdio>
#include <cstring>

static int g_crc = 0, g_in = 0, g_out = 0;
static const void* g_stream = 0;
static const CDefIndex* g_value = 0;
static long g_written = 0;

void CPersistContext::CheckCRC(const char* text) { if (text != 0 && text[0] == 0) ++g_crc; }                       // 0x00404500
void CDataOutputStream::WriteSLONG(long value) { ++g_out; g_stream = this; g_written = value; }                   // 0x00993EB0
template <> void CPersistTraits<CDefIndex>::TransferBinaryIn(CMemoryDataInputStream& stream, CDefIndex& value)    // 0x00452335
{
    ++g_in; g_stream = &stream; g_value = &value;
}

int main()
{
    static unsigned char context[0x200], input[0x100], output[0x100];
    CPersistContext& persist = *reinterpret_cast<CPersistContext*>(context);
    *reinterpret_cast<void**>(context + 0x24) = input;            // PLoadStream
    *reinterpret_cast<void**>(context + 0x28) = output;           // PSaveStream
    long word = 0x12345;
    CDefIndex& index = reinterpret_cast<CDefIndex&>(word);
    for (long mode = 0; mode < 5; ++mode) {
        g_crc = g_in = g_out = 0; g_stream = 0; g_value = 0; g_written = 0;
        *reinterpret_cast<long*>(context + 0x18) = mode;          // Mode
        persist.Transfer<CDefIndex>(index);
        bool ok = g_crc == 1 && g_in == (mode == 2) && g_out == (mode == 3);
        if (mode == 2) ok = ok && g_stream == input && g_value == &index;
        if (mode == 3) ok = ok && g_stream == output && g_written == 0x12345;
        if (!ok || word != 0x12345) { std::printf("FAIL mode %ld\n", mode); return 1; }
    }
    std::printf("CEngineLightingManager_004522f4_TEST PASS\n");
    return 0;
}
