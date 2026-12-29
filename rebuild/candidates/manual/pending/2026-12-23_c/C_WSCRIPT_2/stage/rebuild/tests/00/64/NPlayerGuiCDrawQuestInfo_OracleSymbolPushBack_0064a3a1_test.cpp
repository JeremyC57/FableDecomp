// Behaviour test for 0x0064A3A1: NPlayerGui::CDrawQuestInfo::OracleSymbolPushBack(const CCharString&)
// linked with the row's own object; GetScriptSpriteBySymbol is the test's own function. Only a sprite number above 0 goes into the list.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SNode { SNode* Next; SNode* Previous; long Sprite; };
struct SInfo { char Head[0x40]; SNode* Symbols; char Tail[0x20]; };                                                                              // std::list<long> OracleSymbols at +0x40
static SInfo g_info; static SNode g_end; static char g_symbol; static long g_sprite; static int g_asked;
extern "C" long __fastcall GetSprite(const SInfo* self, int, const void* symbol) { ++g_asked; CHECK(self == &g_info && symbol == &g_symbol); return g_sprite; }
#pragma comment(linker, "/alternatename:?GetScriptSpriteBySymbol@CDrawQuestInfo@NPlayerGui@@QBEJABVCCharString@@@Z=@GetSprite@12")
extern "C" void __fastcall Function(SInfo* self, int, const void* symbol);
#pragma comment(linker, "/alternatename:@Function@12=?OracleSymbolPushBack@CDrawQuestInfo@NPlayerGui@@QAEXABVCCharString@@@Z")
static void Push(long sprite, int count)
{
    SNode* last = g_end.Previous; g_asked = 0; g_sprite = sprite; Function(&g_info, 0, &g_symbol); CHECK(g_asked == 1);
    int n = 0; for (SNode* p = g_end.Next; p != &g_end; p = p->Next) { ++n; CHECK(p->Next->Previous == p); } CHECK(n == count);
    if (sprite > 0) CHECK(g_end.Previous != last && g_end.Previous->Sprite == sprite && g_end.Previous->Previous == last && last->Next == g_end.Previous); else CHECK(g_end.Previous == last);
    CHECK(g_info.Symbols == &g_end);
}
int main()
{
    g_end.Next = g_end.Previous = &g_end; g_info.Symbols = &g_end;
    Push(0, 0); Push(7, 1); Push(-1, 1); Push(1, 2); Push(0, 2); Push(0x7FFFFFFF, 3); Push((long)0x80000000, 3);
    printf(g_fails ? "0064a3a1_TEST FAIL\n" : "0064a3a1_TEST PASS\n");
    return g_fails ? 1 : 0;
}
