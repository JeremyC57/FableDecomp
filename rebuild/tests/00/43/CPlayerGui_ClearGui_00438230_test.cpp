// Behaviour test of 0x00438230, run on the object of the row: the five effects are cleared, every draw object is marked not drawing and gets Clear (slot 0), then the subtitles
#define ROW "00438230"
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
static void __fastcall Slot0(void* self, int) { Did('0', (long)self); }
static void __fastcall Slot1(void* self, int) { Did('1', (long)self); }
static void* g_table[2] = { (void*)Slot0, (void*)Slot1 };
class CPlayerGui;
class CSubtitleRenderer;
namespace NPlayerGui { class CDrawBase; }
namespace std { template <class, class> class mem_fun_t; }
namespace NPlayerGui { class CDrawMeleeActionButtonEffects; }
namespace NPlayerGui { class CDrawQuickAccessIcons; }
namespace NPlayerGui { class CDrawAbilityButtons; }
namespace NPlayerGui { class CDrawStamina; }
namespace NPlayerGui { class CDrawHealth; }
class CPlayerGui { public: void ClearGui();  friend int __cdecl ::main(); };
class CSubtitleRenderer { public: void Clear(bool a0);  friend int __cdecl ::main(); };
namespace std { template<> class mem_fun_t<void, NPlayerGui::CDrawBase> {  public: void (__fastcall* Pfn)(void*, int); mem_fun_t(const mem_fun_t& other) : Pfn(other.Pfn) { } friend int __cdecl ::main(); }; }
namespace NPlayerGui { class CDrawMeleeActionButtonEffects { public: void ClearEffects();  friend int __cdecl ::main(); }; }
namespace NPlayerGui { class CDrawQuickAccessIcons { public: void ClearEffects();  friend int __cdecl ::main(); }; }
namespace NPlayerGui { class CDrawAbilityButtons { public: void ClearEffects();  friend int __cdecl ::main(); }; }
namespace NPlayerGui { class CDrawStamina { public: void ClearEffects();  friend int __cdecl ::main(); }; }
namespace NPlayerGui { class CDrawHealth { public: void ClearEffects();  friend int __cdecl ::main(); }; }
void CSubtitleRenderer::Clear(bool a0) { Did('c', (long)this, a0); }
namespace std { template <class A0, class A1> std::mem_fun_t<void, NPlayerGui::CDrawBase> __fastcall for_each(NPlayerGui::CDrawBase ** a0, NPlayerGui::CDrawBase ** a1, std::mem_fun_t<void, NPlayerGui::CDrawBase> a2); }
namespace std { template<> std::mem_fun_t<void, NPlayerGui::CDrawBase> __fastcall for_each<NPlayerGui::CDrawBase **, std::mem_fun_t<void, NPlayerGui::CDrawBase> >(NPlayerGui::CDrawBase ** a0, NPlayerGui::CDrawBase ** a1, std::mem_fun_t<void, NPlayerGui::CDrawBase> a2) { Did('e', (long)a0, (long)a1); for (; a0 != a1; ++a0) a2.Pfn(*a0, 0); return a2; } }
void NPlayerGui::CDrawMeleeActionButtonEffects::ClearEffects() { Did('m', (long)this); }
void NPlayerGui::CDrawQuickAccessIcons::ClearEffects() { Did('q', (long)this); }
void NPlayerGui::CDrawAbilityButtons::ClearEffects() { Did('a', (long)this); }
void NPlayerGui::CDrawStamina::ClearEffects() { Did('s', (long)this); }
void NPlayerGui::CDrawHealth::ClearEffects() { Did('h', (long)this); }
int main()
{
    static long gui[0x340 / 4]; static long base[2][8]; void* list[2] = { base[0], base[1] }; int i;
    for (i = 0; i < 2; ++i) { base[i][0] = (long)g_table; base[i][6] = 0x55555555; }
    for (i = 0x140; i < 0x2c0; i += 4) W(gui, i) = 0x1000 + i; W(gui, 0x2c0) = (long)list; W(gui, 0x2c4) = (long)(list + 2);

    ((CPlayerGui*)gui)->ClearGui();
    WAS 'h', 0x1140); WAS 's', 0x1148); WAS 'a', 0x1200); WAS 'q', 0x11d8); WAS 'm', 0x1220); WAS 'e', (long)list, (long)(list + 2)); WAS '0', (long)base[0]); WAS '0', (long)base[1]); WAS 'c', (long)gui + 0x18, 1); END;
    CHECK(base[0][6] == 0x55555500 && base[1][6] == 0x55555500); W(gui, 0x2c4) = (long)list; base[0][6] = 7; ((CPlayerGui*)gui)->ClearGui(); g_read = 5; WAS 'e', (long)list, (long)list); WAS 'c', (long)gui + 0x18, 1); END; CHECK(base[0][6] == 7);
    if (g_bad) { printf("00438230 FAIL\n"); return 1; }
    printf("00438230_TEST PASS\n");
    return 0;
}
