// Behaviour test of 0x00438460, run on the object of the row: every draw object gets PrepareForLoad (slot 1), seal, quest info, map and subtitles are told, a live gui is turned off, the flags are set
#define ROW "00438460"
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
namespace NPlayerGui { class CDrawMiniMap; }
namespace NPlayerGui { class CDrawQuestInfo; }
namespace NPlayerGui { class CDrawGuildSeal; }
namespace NPlayerGui { class CDrawBase; }
namespace std { template <class, class> class mem_fun_t; }
class CPlayerGui { public: void PrepareForLoad(); public: void ToggleLiveGui();  friend int __cdecl ::main(); };
class CSubtitleRenderer { public: void PrepareForLoad();  friend int __cdecl ::main(); };
namespace NPlayerGui { class CDrawMiniMap { public: void SetAsActive(bool a0);  friend int __cdecl ::main(); }; }
namespace NPlayerGui { class CDrawQuestInfo { public: void Clear();  friend int __cdecl ::main(); }; }
namespace NPlayerGui { class CDrawGuildSeal { public: void ClearMessages();  friend int __cdecl ::main(); }; }
namespace std { template<> class mem_fun_t<void, NPlayerGui::CDrawBase> {  public: void (__fastcall* Pfn)(void*, int); mem_fun_t(const mem_fun_t& other) : Pfn(other.Pfn) { } friend int __cdecl ::main(); }; }
void CPlayerGui::ToggleLiveGui() { Did('t', (long)this); }
void CSubtitleRenderer::PrepareForLoad() { Did('s', (long)this); }
void NPlayerGui::CDrawMiniMap::SetAsActive(bool a0) { Did('m', (long)this, a0); }
void NPlayerGui::CDrawQuestInfo::Clear() { Did('q', (long)this); }
void NPlayerGui::CDrawGuildSeal::ClearMessages() { Did('g', (long)this); }
namespace std { template <class A0, class A1> std::mem_fun_t<void, NPlayerGui::CDrawBase> __fastcall for_each(NPlayerGui::CDrawBase ** a0, NPlayerGui::CDrawBase ** a1, std::mem_fun_t<void, NPlayerGui::CDrawBase> a2); }
namespace std { template<> std::mem_fun_t<void, NPlayerGui::CDrawBase> __fastcall for_each<NPlayerGui::CDrawBase **, std::mem_fun_t<void, NPlayerGui::CDrawBase> >(NPlayerGui::CDrawBase ** a0, NPlayerGui::CDrawBase ** a1, std::mem_fun_t<void, NPlayerGui::CDrawBase> a2) { Did('e', (long)a0, (long)a1); for (; a0 != a1; ++a0) a2.Pfn(*a0, 0); return a2; } }
int main()
{
    static long gui[0x340 / 4]; static long base[2][8]; void* list[2] = { base[0], base[1] }; int i;
    for (i = 0; i < 2; ++i) { base[i][0] = (long)g_table; base[i][6] = 0x55555555; }
    for (i = 0x140; i < 0x2c0; i += 4) W(gui, i) = 0x1000 + i; W(gui, 0x2c0) = (long)list; W(gui, 0x2c4) = (long)(list + 2);

    for (i = 0; i < 2; ++i) {
        memset((char*)gui + 0x29c, 0x55, 0x2c0 - 0x29c); W(gui, 0x330) = 0x55555555; ((char*)gui)[0x2be] = (char)i; ((CPlayerGui*)gui)->PrepareForLoad();
        WAS 'e', (long)list, (long)(list + 2)); WAS '1', (long)base[0]); WAS '1', (long)base[1]); WAS 'g', 0x11d0); WAS 'q', 0x11c8); WAS 'm', 0x1160, 1); WAS 's', (long)gui + 0x18); if (i) WAS 't', (long)gui); END;
        CHECK(W(gui, 0x29c) == 0x55000100 && W(gui, 0x2bc) == (0x55000001 | i << 16) && W(gui, 0x330) == 0x55555501 && W(gui, 0x2a0) == 0x55555555);
    }
    if (g_bad) { printf("00438460 FAIL\n"); return 1; }
    printf("00438460_TEST PASS\n");
    return 0;
}
