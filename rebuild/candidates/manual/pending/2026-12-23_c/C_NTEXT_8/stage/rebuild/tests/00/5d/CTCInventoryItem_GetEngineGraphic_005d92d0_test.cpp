// Behaviour test of 0x005D92D0, run on the object of the row: the graphic at +0x25 of the held definition; the holder is counted up and down again, and one without another user ends
#define ROW "005d92d0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static void __fastcall Destroy(void* self, int) { Did('D', (long)self); }
class CTCInventoryItem;
class CEngineGraphic;
class CTCInventoryItem { public: CEngineGraphic const & GetEngineGraphic() const;  friend int __cdecl ::main(); };
int main()
{
    long def[16], item[4]; static void* table[2] = { 0, (void*)Destroy }; def[0] = (long)table; const CTCInventoryItem* p = (CTCInventoryItem*)item; item[3] = (long)def;
    def[1] = 5; CHECK((long)&p->GetEngineGraphic() == (long)def + 0x25); END; CHECK(def[1] == 5); def[1] = 0; CHECK((long)&p->GetEngineGraphic() == (long)def + 0x25); WAS 'D', (long)def); END; CHECK(def[1] == 0);
    item[3] = 0; CHECK((long)&p->GetEngineGraphic() == 0x25); END;
    if (g_bad) { printf("005d92d0 FAIL\n"); return 1; }
    printf("OK_0x005d92d0\n");
    return 0;
}
