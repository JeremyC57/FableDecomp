// Behaviour test for 0x00841FC0, vector<string>::erase(first, last): the tail moves down by assignment, a string is never assigned to itself, the blocks of the strings at the end are given back once. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
struct Text { char* First; char* Last; char* End; }; static const char* g_word[6] = { "", "a", "sword", "an iron sword", "0123456789012345678901234567890123456789", "Hero" }; static int g_assigned;
static void Make(Text* t, const char* s) { int n = (int)strlen(s); t->First = (char*)malloc(n + 1); memcpy(t->First, s, n + 1); t->Last = t->First + n; t->End = t->Last + 1; }
extern "C" Text* __fastcall Assign(Text* t, void*, char* first, char* last, const void*) { ++g_assigned; CHECK(first != t->First && SizeOf(first) == (unsigned)(last - first) + 1); int n = (int)(last - first); char* d = (char*)malloc(n + 1); memcpy(d, first, n); d[n] = 0; free(t->First); t->First = d; t->Last = d + n; t->End = d + n + 1; return t; }
namespace std { struct __false_type; template<class C> class char_traits; template<class T> class allocator; template<class C, class T, class A> class basic_string { template<class I> basic_string& _M_assign_dispatch(I first, I last, const __false_type&); };
template<class C, class T, class A> template<class I> basic_string<C, T, A>& basic_string<C, T, A>::_M_assign_dispatch(I first, I last, const __false_type&) { return *(basic_string*)Assign((Text*)this, 0, first, last, 0); }
template basic_string<char, char_traits<char>, allocator<char> >& basic_string<char, char_traits<char>, allocator<char> >::_M_assign_dispatch(char*, char*, const __false_type&); }
extern "C" Text* __fastcall Function(Vec* self, void*, Text* first, Text* last);
#pragma comment(linker, "/alternatename:@Function@16=?erase@?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAEPAV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@2@PAV32@0@Z")
int main()
{
    for (int turn = 0; turn < 4000; ++turn) {
        int n = Random(10), from = Random(n + 1), to = from + Random(n - from + 1), i; const char* key[10]; Text item[11]; FreshHeap(); g_assigned = 0; memset(item, 0x5B, sizeof item);
        for (i = 0; i < n; ++i) Make(&item[i], key[i] = g_word[Random(6)]);
        Vec v = { (char*)item, (char*)(item + n), (char*)(item + 11) }; CHECK(Function(&v, 0, item + from, item + to) == item + from);
        for (i = to; i < n; ++i) key[i - (to - from)] = key[i]; int left = n - (to - from);
        CHECK(v.First == (char*)item && v.Last == (char*)(item + left) && v.End == (char*)(item + 11) && g_assigned == (to == from ? 0 : n - to)); if (g_fails) break;
        for (i = 0; i < left; ++i) { CHECK(SizeOf(item[i].First) == strlen(key[i]) + 1 && !strcmp(item[i].First, key[i]) && item[i].Last == item[i].First + strlen(key[i])); free(item[i].First); }
        HeapIsEmpty();
    }
    printf(g_fails ? "00841fc0_TEST FAIL\n" : "00841fc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
