// Behaviour test for 0x00460C33 std::vector<CSoundBankEntry>::_M_clear(): frees the block once when there is one, and nothing otherwise.
#include <stdio.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CSoundDef.h"
#pragma optimize("s", on)
// _M_clear is protected: reached through a derived class
struct CTestVector : public std::vector<CSoundBankEntry> { void Clear() { this->_M_clear(); } };

static int g_armed = 0;
static int g_frees = 0;
static void* g_freed = 0;
// Stands for the C runtime's free (0x00BFEA14): records while armed around the call under test and releases nothing.
extern "C" void __cdecl free(void* p)
{
    if (g_armed) { ++g_frees; g_freed = p; }
}

int main(void)
{
    static int block[4];
    void* storage[3] = { block, block, block };  // first, last, end of storage: an empty vector that owns a block
    g_armed = 1;
    ((CTestVector*)storage)->Clear();
    bool ok = g_frees == 1 && g_freed == block;
    storage[0] = storage[1] = storage[2] = 0;
    ((CTestVector*)storage)->Clear();
    g_armed = 0;
    ok = ok && g_frees == 1;
    if (!ok) { printf("FAIL_00460c33\n"); return 1; }
    printf("PASS_460c33\n");
    return 0;
}
