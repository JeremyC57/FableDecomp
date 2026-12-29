// Links the row object: CPersistTraits<CIntelligentPointer<CThing> >::TransferBinaryOut writes the 64-bit identifier of the thing, 0 for no thing.
#include <stdio.h>
#include <string.h>
class CBaseObject; class CThing;
class __declspec(novtable) CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; };
template<class T> class CIntelligentPointer;
class CDataOutputStream { public: void WriteUHUGE(unsigned __int64 value); };
template<class T> class CPersistTraits { public: void TransferBinaryOut(CDataOutputStream& stream, T& value); };
static CBaseObject* g_item; static const void *g_asked, *g_stream; static unsigned __int64 g_value; static int g_writes;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { g_asked = this; return g_item; }
void CDataOutputStream::WriteUHUGE(unsigned __int64 value) { ++g_writes; g_stream = this; g_value = value; }
#define CHECK(x) if (!(x)) { printf("006c52d0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CPersistTraits<CIntelligentPointer<CThing> > traits;
    CIntelligentPointer<CThing>& pointer = *(CIntelligentPointer<CThing>*)0x01234560;
    CDataOutputStream& stream = *(CDataOutputStream*)0x02345670;
    static unsigned long thing[64];
    for (int i = 0; i < 64; ++i) thing[i] = 0x1000 + i;
    traits.TransferBinaryOut(stream, pointer);
    CHECK(g_writes == 1 && g_value == 0 && g_stream == &stream && g_asked == &pointer)
    g_item = (CBaseObject*)thing;
    traits.TransferBinaryOut(stream, pointer);
    CHECK(g_writes == 2 && (unsigned long)g_value == 0x1006 && (unsigned long)(g_value >> 32) == 0x1007)
    printf("006c52d0_TEST PASS\n");
    return 0;
}
