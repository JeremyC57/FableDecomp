// Behaviour test for 0x005E32F0, vector<pair<unsigned long, CAnimationEntry> >::_M_fill_insert(position, n, value). It links the row's object.
// With room the entries from the position on move up and n copies come in, also when the value stands in the vector itself; without room
// _M_insert_overflow gets position, value, n and "not at the end". Every component map ends with one count for each entry that holds it.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Insert@20=?_M_fill_insert@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXPAU?$pair@KVCAnimationEntry@@@2@IABU32@@Z")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@IAEXPAU?$pair@KVCAnimationEntry@@@2@ABU32@ABU__false_type@2@I_N@Z=@Overflow@28")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Components { void** Table; long Count; int Deleted; };
struct Entry { unsigned long Key; long BankIndex, AnimName, GroupName; Components* Parts; };
static int g_bad;
static void __fastcall NotCalled(Components*) { g_bad = 1; }
static void __fastcall Delete(Components* parts) { if (parts->Count != 0) g_bad = 1; ++parts->Deleted; }
static void* g_table[] = { (void*)&NotCalled, (void*)&Delete };
static Components g_parts[40];
static void Fresh() { g_bad = 0; for (int i = 0; i < 40; ++i) { Components c = { g_table, 0, 0 }; g_parts[i] = c; } }
// entry number id with this key; it holds one count of component map number id (id 39: an entry without one)
static Entry Make(unsigned long key, int id)
{
    Entry e = { key, 100 + id, 200 + id, 300 + id, id == 39 ? 0 : &g_parts[id] };
    if (e.Parts) ++e.Parts->Count;
    return e;
}
static bool Is(const Entry& e, unsigned long key, int id)
{
    return e.Key == key && e.BankIndex == 100 + id && e.AnimName == 200 + id && e.GroupName == 300 + id && e.Parts == (id == 39 ? 0 : &g_parts[id]);
}
static bool Held(int id, long count, int deleted) { return g_parts[id].Count == count && g_parts[id].Deleted == deleted; }
static bool Untouched(const void* p, unsigned n) { for (unsigned i = 0; i < n; ++i) if (((const unsigned char*)p)[i] != 0xCD) return false; return true; }
struct Vector { Entry *First, *Last, *End; };
extern "C" void __fastcall Insert(Vector* vector, int, Entry* position, unsigned n, const Entry* value);

static Vector* g_vector;
static Entry* g_position;
static const Entry* g_value;
static unsigned g_n;
static int g_calls;
extern "C" void __fastcall Overflow(Vector* vector, int, Entry* position, const Entry* value, const char*, unsigned n, int atEnd)
{
    ++g_calls;
    if (vector != g_vector || position != g_position || value != g_value || n != g_n || (atEnd & 0xFF) != 0) g_bad = 1;
}

static int Run()
{
    for (int size = 0; size < 6; ++size) for (int at = 0; at <= size; ++at) for (unsigned n = 0; n < 5; ++n) for (int inside = -1; inside < size; ++inside) for (int room = 0; room < 2; ++room) {
        Entry e[12]; Fresh(); std::memset(e, 0xCD, sizeof e);
        for (int i = 0; i < size; ++i) e[1 + i] = Make(60 + i, i == 1 ? 39 : i);
        Entry other = Make(99, 20);
        Vector v = { &e[1], &e[1 + size], &e[1 + size + n - (n && !room ? 1 : 0)] };
        const Entry* value = inside < 0 ? &other : &e[1 + inside];
        unsigned long key = inside < 0 ? 99 : 60 + inside; int id = inside < 0 ? 20 : inside == 1 ? 39 : inside;
        g_vector = &v; g_position = &e[1 + at]; g_value = value; g_n = n; g_calls = 0;
        Insert(&v, 0, &e[1 + at], n, value);
        bool full = n && !room; int now = size + (full ? 0 : (int)n);
        if (g_calls != (full ? 1 : 0) || v.First != &e[1] || v.Last != &e[1 + now]) return 1;
        int held[40] = { 0 }; held[20] = 1;
        for (int i = 0; i < now; ++i) {
            int from = full || i < at ? i : i < at + (int)n ? -1 : i - (int)n, who = from < 0 ? id : from == 1 ? 39 : from;
            if (!Is(e[1 + i], from < 0 ? key : 60 + from, who)) return 2;
            ++held[who];
        }
        for (int i = 0; i < 39; ++i) if (!Held(i, held[i], 0)) return 3;
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[1 + now], sizeof e[0])) return 4;
    }
    return 0;
}

int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("005e32f0_TEST FAIL at %d, bad call %d\n", failed, g_bad); return 1; }
    std::printf("005e32f0_TEST PASS\n");
    return 0;
}
