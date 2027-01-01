//T vector<string>::erase(first, last): the tail moves down by assignment, a string is never assigned to itself, the blocks of the strings at the end are given back once
//P heap
struct Text { char* First; char* Last; char* End; }; static const char* g_word[6] = { "", "a", "sword", "an iron sword", "0123456789012345678901234567890123456789", "Hero" }; static int g_assigned;
static void Make(Text* t, const char* s) { int n = (int)strlen(s); t->First = (char*)malloc(n + 1); memcpy(t->First, s, n + 1); t->Last = t->First + n; t->End = t->Last + 1; }
extern "C" Text* __fastcall Assign(Text* t, void*, char* first, char* last, const void*) { ++g_assigned; CHECK(first != t->First && SizeOf(first) == (unsigned)(last - first) + 1); int n = (int)(last - first); char* d = (char*)malloc(n + 1); memcpy(d, first, n); d[n] = 0; free(t->First); t->First = d; t->Last = d + n; t->End = d + n + 1; return t; }
namespace std { struct __false_type; template<class C> class char_traits; template<class T> class allocator; template<class C, class T, class A> class basic_string { template<class I> basic_string& _M_assign_dispatch(I first, I last, const __false_type&); };
template<class C, class T, class A> template<class I> basic_string<C, T, A>& basic_string<C, T, A>::_M_assign_dispatch(I first, I last, const __false_type&) { return *(basic_string*)Assign((Text*)this, 0, first, last, 0); }
template basic_string<char, char_traits<char>, allocator<char> >& basic_string<char, char_traits<char>, allocator<char> >::_M_assign_dispatch(char*, char*, const __false_type&); }
//D ??$_M_assign_dispatch@PAD@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEAAV01@PAD0ABU__false_type@1@@Z
extern "C" Text* __fastcall Function(Vec* self, void*, Text* first, Text* last);
//OWN 16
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
