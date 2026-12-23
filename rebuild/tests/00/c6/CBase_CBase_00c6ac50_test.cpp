// Behaviour test of 0x00C6AC50: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CCodaObjectBase { public: virtual ~CCodaObjectBase(); static void operator delete(void*) { } };
class CSalBaseReverb : public CCodaObjectBase { public: virtual ~CSalBaseReverb(); unsigned char m_raw[0x21c]; };
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static unsigned char* Raw(void* p, int offset) { return (unsigned char*)p + offset; }
static void* g_freed = 0;
extern "C" void __cdecl CodaFree(void* p) { g_freed = p; }
int main()
{
    static double block[0x220 / 8];
    memset(block, 0xAB, sizeof(block));
    ((CSalBaseReverb*)block)->CSalBaseReverb::~CSalBaseReverb();
    CHECK(*(unsigned int*)block != 0xABABABABu);
    for (int i = 4; i < 0x220; ++i) CHECK(*Raw(block, i) == 0xAB);
    delete (CCodaObjectBase*)block;                                             // the table left behind is that of CCodaObjectBase: its slot 0 only frees
    CHECK(g_freed == (void*)block);
    if (g_fail) return 1;
    printf("PASS_00c6ac50\n");
    return 0;
}
