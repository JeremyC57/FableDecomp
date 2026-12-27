// Behaviour test for 0x005DCF70, CAnimationSet::Remove(name). It links the row's object.
// It takes out the entries that have the name's checksum and the set's default group. Each entry taken out gives back its components once. As in Fable.exe the
// entry directly behind one that was taken out moves into its place and is not looked at; so when the very last entry is taken out, the walk passes the end of the
// list (0x005DD02B..0x005DD06E). That is Fable.exe's own code, which nothing calls; the test never takes out the last entry.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Remove@12=?Remove@CAnimationSet@@QAEXABVCCharString@@@Z")
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=@Checksum@12")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_table")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@TableString@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??8CDefString@@QBE_NABVCCharString@@@Z=@SameString@12")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")
#pragma comment(linker, "/alternatename:??3@YAXPAX@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; unsigned long Length; };
struct Components { void** Table; long Count; int Deleted; };
struct Entry { unsigned long Key; long BankIndex, AnimName, GroupName; Components* Parts; };
struct Set { Entry *First, *Last, *End; long Compare; long Flags, Transition, Delay, DefaultGroup; };
extern "C" void __fastcall Remove(Set* set, int, Data** name);

static int g_live, g_bad;
static Data g_group = { "group", 5 };
extern "C" int g_table = 0;
extern "C" const char g_nullChar = 0;
extern "C" unsigned long __fastcall Checksum(unsigned long start, const char* text, unsigned long length)
{
    if (start != 0) g_bad = 1;
    if (length == 0) return text == &g_nullChar ? 77 : 78;
    return text[0] * 256 + length;
}
extern "C" Data** __fastcall TableString(int* table, int, Data** result, long position) { if (table != &g_table || position != 4) g_bad = 1; ++g_live; *result = &g_group; return result; }
extern "C" Data** __fastcall CopyString(Data** to, int, Data** from) { if (*from != &g_group) g_bad = 1; ++g_live; *to = *from; return to; }
extern "C" void __fastcall StringDestructor(Data** string) { if (*string != &g_group) g_bad = 1; --g_live; *string = 0; }
extern "C" bool __fastcall SameString(long* position, int, Data** text) { if (*text != &g_group) g_bad = 1; return *position == 4; }
static void __fastcall NotCalled(Components*) { g_bad = 1; }
static void __fastcall Delete(Components* parts) { if (parts->Count != 0) g_bad = 1; ++parts->Deleted; }
static void* g_parts[] = { (void*)&NotCalled, (void*)&Delete };

static const unsigned long KEY = 'w' * 256 + 4;
// kinds: x = to be taken out, k = same name in another group, g = other name in the default group, - = neither; the string `left` gives the kinds that must stay
static bool Run(const char* kinds, const char* left, bool shared, Data* name, unsigned long key)
{
    int n = (int)std::strlen(kinds), m = (int)std::strlen(left);
    Entry entries[8]; Components parts[8]; Set set;
    std::memset(entries, 0xCD, sizeof entries); std::memset(&set, 0xCD, sizeof set);
    for (int i = 0; i < n; ++i) {
        parts[i].Table = g_parts; parts[i].Count = shared ? 2 : 1; parts[i].Deleted = 0;
        Entry e = { kinds[i] == 'x' || kinds[i] == 'k' ? key : key + 1 + i, 100 + i, 200 + i, kinds[i] == 'x' || kinds[i] == 'g' ? 4 : 5, i == 6 ? 0 : &parts[i] };
        entries[i] = e;
    }
    set.First = entries; set.Last = entries + n; set.End = entries + 8; set.DefaultGroup = 4; g_live = 0;
    Remove(&set, 0, &name);
    if (g_bad || g_live != 0 || set.First != entries || set.Last != entries + m || set.End != entries + 8) return false;
    int at = 0;
    for (int i = 0; i < n; ++i) {
        bool stays = at < m && entries[at].BankIndex == 100 + i;
        if (stays) {
            if (kinds[i] != left[at] || entries[at].AnimName != 200 + i || entries[at].Parts != (i == 6 ? 0 : &parts[i])) return false;
            ++at;
        }
        if (i == 6) continue;
        if (parts[i].Count != (shared ? 2 : 1) - (stays ? 0 : 1) || parts[i].Deleted != (stays || shared ? 0 : 1)) return false;
    }
    return at == m;
}

int main()
{
    static const struct { const char* Before; const char* After; } cases[] = {
        { "", "" }, { "x-", "-" }, { "-kg", "-kg" }, { "x-kg", "-kg" }, { "k", "k" }, { "-xk", "-k" }, { "-x-x-g", "---g" }, { "xx", "x" }, { "-xxxk", "-xk" }, { "-----k-", "-----k-" }, { "-x----g", "-----g" } };
    Data walk = { "walk", 4 }, empty = { "", 0 };
    for (int i = 0; i < 11; ++i) for (int shared = 0; shared < 2; ++shared)
        if (!Run(cases[i].Before, cases[i].After, shared != 0, &walk, KEY)) { std::printf("005dcf70_TEST FAIL case %d\n", i); return 1; }
    if (!Run("-x-", "--", false, 0, 77) || !Run("-x-", "--", false, &empty, 78)) { std::printf("005dcf70_TEST FAIL empty name\n"); return 1; }
    std::printf("005dcf70_TEST PASS\n");
    return 0;
}
