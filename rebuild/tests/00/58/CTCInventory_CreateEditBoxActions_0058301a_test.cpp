// Behaviour test of 0x0058301A, run on the object of the row: the edit box is set up; enter in it, a click on the button and back give the first action, the click gives the second one too, which carries the box; the box joins the list
#define ROW "0058301a"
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
static void *g_boxTable[160], *g_buttonTable[160], *g_box, *g_button; static long g_params[2][3], g_size; static int g_actions;
static void __fastcall Bad(void* self, int) { CHECK(!"slot"); }
static void* __fastcall Find(void* self, int, long text) { Did('f', (long)self, text); return text == 2 ? g_box : g_button; }
static void __fastcall Password(void* self, int, unsigned char on) { Did('p', (long)self, on); }
static void __fastcall Length(void* self, int, long length) { Did('l', (long)self, length); }
static void __fastcall Text(void* self, int, long text) { Did('t', (long)self, text); }
static void __fastcall Active(void* self, int, unsigned char on) { Did('a', (long)self, on); }
static void __fastcall Allowed(void* self, int, long text) { Did('w', (long)self, text); }
static void __fastcall Enter(void* self, int, long** action) { Did('e', (long)self, **action); }
static void __fastcall Click(void* self, int, long** action) { Did('k', (long)self, **action); }
static void __fastcall Back(void* self, int, long** action) { Did('b', (long)self, **action); }
class CTCInventory;
namespace NUISystem { class CComponent; }
class CCharString;
class CWideString;
namespace NUISystem { class CAction; }
template <class> class CCountedPointer;
class CTCInventory { public: void CreateEditBoxActions(NUISystem::CComponent * a0, CCharString const & a1, CCharString const & a2, CWideString const & a3, bool a4, CWideString const & a5);  friend int __cdecl ::main(); };
class CCharString { public: CCharString(CCharString const & a0);  friend int __cdecl ::main(); };
namespace NUISystem { class CAction { public: CAction();  friend int __cdecl ::main(); }; }
template<> class CCountedPointer<NUISystem::CAction> { public: static void __fastcall DeleteData(void * a0); public: void ReleaseData();  friend int __cdecl ::main(); };
void __fastcall CCountedPointer<NUISystem::CAction>::DeleteData(void * a0) { }
void * __cdecl operator new(unsigned int a0) { g_size = a0; return malloc(a0); }
void CCountedPointer<NUISystem::CAction>::ReleaseData() { Did('r', **(long**)this); }
NUISystem::CAction::CAction() { Did('c', g_size); long* head = g_params[g_actions++]; head[0] = head[1] = (long)head; ((long*)this)[1] = (long)head; }
CCharString::CCharString(CCharString const & a0) { *(long*)this = *(const long*)&a0; }
int main()
{
    static long m[0x150 / 4], box[0x20 / 4], button[2], parent[1], head[3]; long texts[2] = { 1, 2 }; int i; for (i = 0; i < 160; ++i) g_boxTable[i] = g_buttonTable[i] = (void*)Bad; static void* parentTable[4] = { (void*)Bad, (void*)Bad, (void*)Bad, (void*)Find };
    g_boxTable[152] = (void*)Password; g_boxTable[153] = (void*)Length; g_boxTable[143] = (void*)Text; g_boxTable[150] = (void*)Active; g_boxTable[154] = (void*)Allowed; g_boxTable[148] = (void*)Enter; g_buttonTable[71] = (void*)Click; g_buttonTable[68] = (void*)Back;
    box[0] = (long)g_boxTable; button[0] = (long)g_buttonTable; parent[0] = (long)parentTable; g_box = box; g_button = button; head[0] = head[1] = (long)head; m[0x144 / 4] = (long)head;
    ((CTCInventory*)m)->CreateEditBoxActions((NUISystem::CComponent*)parent, *(CCharString*)&texts[0], *(CCharString*)&texts[1], *(CWideString*)0x33, true, *(CWideString*)0x44);
    WAS 'f', (long)parent, 2); WAS 'p', (long)box, 1); WAS 'l', (long)box, 25); WAS 't', (long)box, 0x33); WAS 'a', (long)box, 0); WAS 'w', (long)box, 0x44); WAS 'c', 16); WAS 'e', (long)box, 0xbcb); WAS 'f', (long)parent, 1); WAS 'c', 16);
    WAS 'k', (long)button, 0xbcb); WAS 'k', (long)button, 0xbca); WAS 'b', (long)button, 0xbcb); WAS 'r', 0xbca); WAS 'r', 0xbcb); END;
    long* n = (long*)head[0]; CHECK(n != head && n[0] == (long)head && n[2] == (long)box); n = (long*)g_params[1][0]; CHECK(n != g_params[1] && n[0] == (long)g_params[1] && n[2] == (long)box + 0x18); CHECK(g_params[0][0] == (long)g_params[0]);
    if (g_bad) { printf("0058301a FAIL\n"); return 1; }
    printf("0058301a_TEST PASS\n");
    return 0;
}
