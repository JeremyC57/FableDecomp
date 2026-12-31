// Behaviour test for 0x0045228F CPersistContext::Transfer<CDefString>(CDefString&): links the row's object; its three callees are defined here.
// CheckCRC("") comes first in every mode; mode 2 reads the value from PLoadStream (+0x24), mode 3 writes TablePos to PSaveStream (+0x28), any other mode does nothing more.
#include <stdio.h>
#include <string.h>
class CDataInputStream; class CDataOutputStream { public: void WriteSLONG(long); };
class CDefString { public: long TablePos; void TransferBinaryIn(CDataInputStream&); };
class CPersistContext { public: unsigned char Bytes[0x40]; template <class T> void Transfer(T& value); protected: void CheckCRC(const char*); };

static char g_log[8]; static int g_n; static const void* g_this[8]; static const void* g_arg[8]; static long g_value;
static void Note(char c, const void* t, const void* a) { if (g_n < 7) { g_log[g_n] = c; g_this[g_n] = t; g_arg[g_n] = a; } ++g_n; }
void CPersistContext::CheckCRC(const char* name) { Note(name && !strcmp(name, "") ? 'c' : '?', this, 0); }
void CDefString::TransferBinaryIn(CDataInputStream& stream) { Note('i', this, &stream); TablePos = 4711; }
void CDataOutputStream::WriteSLONG(long v) { Note('o', this, 0); g_value = v; }
#define CHECK(x) if (!(x)) { printf("FAIL mode %ld line %d\n", mode, __LINE__); return 1; }

int main()
{
    char in[4], out[4];
    for (long mode = -2; mode <= 12; ++mode) {
        CPersistContext m, before; for (int i = 0; i < (int)sizeof m.Bytes; ++i) m.Bytes[i] = (unsigned char)(i * 7 + mode);
        *(long*)(m.Bytes + 0x18) = mode; *(void**)(m.Bytes + 0x24) = in; *(void**)(m.Bytes + 0x28) = out; before = m;
        CDefString value; value.TablePos = 1000 + mode; g_n = 0; memset(g_log, 0, sizeof g_log); g_value = -1;
        m.Transfer<CDefString>(value);
        CHECK(g_log[0] == 'c' && g_this[0] == &m && memcmp(&m, &before, sizeof m) == 0);
        if (mode == 2) { CHECK(g_n == 2 && g_log[1] == 'i' && g_this[1] == &value && g_arg[1] == in && value.TablePos == 4711); }
        else {
            CHECK(value.TablePos == 1000 + mode);
            if (mode == 3) { CHECK(g_n == 2 && g_log[1] == 'o' && g_this[1] == out && g_value == 1003); }
            else CHECK(g_n == 1);
        }
    }
    puts("CEngineLightingManager_0045228f_TEST PASS");
    return 0;
}
