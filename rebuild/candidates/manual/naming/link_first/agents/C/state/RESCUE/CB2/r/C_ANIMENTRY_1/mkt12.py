# mkt12.py : b/ROW.cpp of twelve rows (tests that link the row's object); a common front part, one body each
import os
A=os.environ['L']+'/r/C_ANIMENTRY_1/'
E='U?$pair@KVCAnimationEntry@@@std@@'; LESS='V?$CKeyPairCompareLess@KVCAnimationEntry@@@@'; VEC='?$vector@'+E+'V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@'
DA='//@K ??$__destroy_aux@PAU?$pair@KVCAnimationEntry@@@std@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0ABU__false_type@0@@Z _malloc _free\n'
UP='??$__unguarded_partition@PA'+E+'U12@'+LESS+'@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@0U10@'+LESS+'@Z'
PS='??$__partial_sort@PA'+E+'U12@'+LESS+'@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@000'+LESS+'@Z'
LI='??$__linear_insert@PA'+E+'U12@'+LESS+'@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0U10@'+LESS+'@Z'
OV='?_M_insert_overflow@'+VEC+'IAEXPAU?$pair@KVCAnimationEntry@@@2@ABU32@ABU__false_type@2@I_N@Z'
FRONT='''struct Components { void** Table; long Count; int Deleted; };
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
'''
MAIN='''
int main()
{
    int failed = Run();
    if (failed || g_bad) { std::printf("%s_TEST FAIL at %%d, bad call %%d\\n", failed, g_bad); return 1; }
    std::printf("%s_TEST PASS\\n");
    return 0;
}
'''
T={}
T['005e0e20']=('''// Behaviour test for 0x005E0E20, the implicit assignment of std::pair<unsigned long, CAnimationEntry>. It links the row's object.
// Key and three words are copied; when the component map differs, the old one gives back a count (deleted at zero) and the new one gets one.
//@T @Assign@12 ??4?$pair@KVCAnimationEntry@@@std@@QAEAAU01@ABU01@@Z
''','''extern "C" Entry* __fastcall Assign(Entry* to, int, const Entry* from);

static int Run()
{
    Entry e[4]; Fresh(); std::memset(e, 0xCD, sizeof e);
    e[1] = Make(5, 1); e[2] = Make(9, 2);
    if (Assign(&e[1], 0, &e[2]) != &e[1] || !Is(e[1], 9, 2) || !Is(e[2], 9, 2) || !Held(1, 0, 1) || !Held(2, 2, 0)) return 1;   // the last user goes
    Fresh(); e[1] = Make(5, 1); e[0] = Make(5, 1); e[2] = Make(9, 2);
    if (Assign(&e[1], 0, &e[2]) != &e[1] || !Held(1, 1, 0) || !Held(2, 2, 0)) return 2;                                      // one of two users goes
    Fresh(); e[1] = Make(5, 1); e[2] = Make(9, 2); e[2].Parts = &g_parts[1]; g_parts[2].Count = 0; g_parts[1].Count = 2;
    if (Assign(&e[1], 0, &e[2]) != &e[1] || e[1].Key != 9 || e[1].BankIndex != 102 || !Held(1, 2, 0)) return 3;                // the same map
    Fresh(); e[1] = Make(5, 39); e[2] = Make(9, 2);
    if (Assign(&e[1], 0, &e[2]) != &e[1] || !Is(e[1], 9, 2) || !Held(2, 2, 0)) return 4;
    Fresh(); e[1] = Make(5, 1); e[2] = Make(9, 39);
    if (Assign(&e[1], 0, &e[2]) != &e[1] || !Is(e[1], 9, 39) || !Held(1, 0, 1)) return 5;
    std::memset(e, 0xCD, sizeof e); Fresh(); e[1] = Make(5, 1); e[2] = Make(9, 2); Assign(&e[1], 0, &e[2]);
    return Untouched(&e[0], sizeof e[0]) && Untouched(&e[3], sizeof e[3]) ? 0 : 6;
}
''')
T['005e1020']=('''// Behaviour test for 0x005E1020, std::swap of two pair<unsigned long, CAnimationEntry>. It links the row's object.
// The two entries change places; every component map ends with the count it had and none is deleted, also when each has one user only.
//@T @Swap@8 ??$swap@U?$pair@KVCAnimationEntry@@@std@@@std@@YIXAAU?$pair@KVCAnimationEntry@@@0@0@Z
''','''extern "C" void __fastcall Swap(Entry* a, Entry* b);

static int Run()
{
    static const int ids[][2] = { { 1, 2 }, { 39, 2 }, { 1, 39 }, { 39, 39 }, { 3, 3 } };
    for (int i = 0; i < 5; ++i) {
        Entry e[4]; Fresh(); std::memset(e, 0xCD, sizeof e);
        int a = ids[i][0], b = ids[i][1];
        e[1] = Make(7, a); e[2] = Make(0x80000001UL, b);
        Swap(&e[1], &e[2]);
        if (!Is(e[1], 0x80000001UL, b) || !Is(e[2], 7, a)) return 1 + i;
        if (a == b ? a != 39 && !Held(a, 2, 0) : (a != 39 && !Held(a, 1, 0)) || (b != 39 && !Held(b, 1, 0))) return 11 + i;
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[3], sizeof e[3])) return 21 + i;
    }
    return 0;
}
''')
T['005e1740']=('''// Behaviour test for 0x005E1740, std::__uninitialized_fill_n over pair<unsigned long, CAnimationEntry>. It links the row's object.
// n copies of the value are built in raw memory (what stood there is not looked at), each holds one count; the end of the copies comes back.
//@T @Fill@16 ??$__uninitialized_fill_n@PAU?$pair@KVCAnimationEntry@@@std@@IU12@@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@IABU10@ABU__false_type@0@@Z
''','''extern "C" Entry* __fastcall Fill(Entry* first, unsigned n, const Entry* value, const char* tag);

static int Run()
{
    for (unsigned n = 0; n < 5; ++n) for (int id = 1; id < 40; id += 38) {
        Entry e[7]; char tag = 0; Fresh(); std::memset(e, 0xCD, sizeof e);
        Entry value = Make(0x90000000UL, id);
        if (Fill(&e[1], n, &value, &tag) != &e[1] + n) return 1;
        for (unsigned i = 0; i < n; ++i) if (!Is(e[1 + i], 0x90000000UL, id)) return 2;
        if (!Is(value, 0x90000000UL, id) || (id != 39 && !Held(id, 1 + (long)n, 0))) return 3;
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[1 + n], (6 - n) * sizeof e[0])) return 4;
    }
    return 0;
}
''')
T['005e1820']=('''// Behaviour test for 0x005E1820, std::fill over pair<unsigned long, CAnimationEntry>. It links the row's object.
// Every entry of [first, last) is assigned the value: its old component map gives back a count, the value's gets one; an entry that holds the value's map keeps it.
//@T @Fill@12 ??$fill@PAU?$pair@KVCAnimationEntry@@@std@@U12@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0ABU10@@Z
''','''extern "C" void __fastcall Fill(Entry* first, Entry* last, const Entry* value);

static int Run()
{
    for (int n = 0; n < 5; ++n) for (int id = 1; id < 40; id += 38) {
        Entry e[7]; Fresh(); std::memset(e, 0xCD, sizeof e);
        for (int i = 0; i < 6; ++i) e[1 + i] = Make(i, i == 1 ? id : i == 2 ? 39 : 10 + i);
        Entry value = Make(77, id); long before = id == 39 ? 0 : g_parts[id].Count;
        Fill(&e[1], &e[1] + n, &value);
        for (int i = 0; i < 6; ++i) if (!(i < n ? Is(e[1 + i], 77, id) : Is(e[1 + i], i, i == 1 ? id : i == 2 ? 39 : 10 + i))) return 1;
        for (int i = 0; i < 6; ++i) if (i != 1 && i != 2 && !Held(10 + i, i < n ? 0 : 1, i < n ? 1 : 0)) return 2;
        if (id != 39 && !Held(id, before + (n > 1 ? n - 1 : n), 0)) return 3;
        if (!Is(value, 77, id) || !Untouched(&e[0], sizeof e[0])) return 4;
    }
    return 0;
}
''')
T['005e18b0']=('''// Behaviour test for 0x005E18B0, std::__copy over pair<unsigned long, CAnimationEntry>. It links the row's object.
// [first, last) is assigned forward to result, also over itself further down (erase does that); the entries written over give back their count.
//@T @Copy@20 ??$__copy@PAU?$pair@KVCAnimationEntry@@@std@@PAU12@H@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
''','''extern "C" Entry* __fastcall Copy(Entry* first, Entry* last, Entry* result, const char* tag, int*);

static int Run()
{
    for (int gap = 1; gap < 4; ++gap) for (int n = 0; n + gap < 8; ++n) {
        Entry e[10]; char tag = 0; Fresh(); std::memset(e, 0xCD, sizeof e);
        for (int i = 0; i < n + gap; ++i) e[1 + i] = Make(50 + i, i == 3 ? 39 : i);
        if (Copy(&e[1 + gap], &e[1 + gap + n], &e[1], &tag, 0) != &e[1 + n]) return 1;
        int held[40] = { 0 };
        for (int i = 0; i < n + gap; ++i) {
            int from = i < n ? i + gap : i;
            if (!Is(e[1 + i], 50 + from, from == 3 ? 39 : from)) return 2;
            ++held[from];
        }
        for (int i = 0; i < n + gap; ++i) if (i != 3 && !Held(i, held[i], held[i] ? 0 : 1)) return 3;
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[1 + n + gap], sizeof e[0])) return 4;
    }
    return 0;
}
''')
T['005e2100']=('''// Behaviour test for 0x005E2100, std::__unguarded_partition over pair<unsigned long, CAnimationEntry>. It links the row's object.
// The entries below the pivot come in front (keys without a sign), the place where the rest begins comes back; the pivot's own count is given back, all others stay.
//@T @Partition@32 '''+UP+'''
''','''extern "C" Entry* __fastcall Partition(Entry* first, Entry* last, Entry pivot, int less);

static int Run()
{
    static const unsigned long keys[4] = { 0, 5, 0x80000000UL, 0xF0000000UL };
    for (int n = 3; n < 7; ++n) for (int c = 0; c < (1 << 2 * n); ++c) {
        Entry e[8]; Fresh(); std::memset(e, 0xCD, sizeof e);
        int count[4] = { 0, 0, 0, 0 }, low = 0;
        for (int i = 0; i < n; ++i) { int k = c >> 2 * i & 3; ++count[k]; e[1 + i] = Make(keys[k], i); }
        int p = c >> 2 & 3;                       // the pivot is the key of entry 1; the scan needs one entry on each side that stops it
        if (count[p] + (p == 3 ? 0 : p == 2 ? count[3] : p == 1 ? count[2] + count[3] : count[1] + count[2] + count[3]) < 1) continue;
        for (int k = 0; k < p; ++k) low += count[k];
        Entry pivot = Make(keys[p], 20);
        Entry* cut = Partition(&e[1], &e[1 + n], pivot, 0);
        if (cut < &e[1] || cut > &e[1 + n] || cut - &e[1] < low || cut - &e[1] > low + count[p]) return 1;
        int seen = 0;
        for (int i = 0; i < n; ++i) {
            int id = e[1 + i].BankIndex - 100;
            if (id < 0 || id >= n || !Is(e[1 + i], keys[c >> 2 * id & 3], id) || !Held(id, 1, 0)) return 2;
            if (&e[1 + i] < cut ? e[1 + i].Key > keys[p] : e[1 + i].Key < keys[p]) return 3;
            seen |= 1 << id;
        }
        if (seen != (1 << n) - 1 || !Held(20, 0, 1)) return 4;
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[1 + n], sizeof e[0])) return 5;
    }
    return 0;
}
''')
T['005e2e50']=('''// Behaviour test for 0x005E2E50, std::__insertion_sort over pair<unsigned long, CAnimationEntry>. It links the row's object.
// For every entry behind the first, in order, __linear_insert gets the start, the entry's place and a copy of the entry that holds its own count.
//@T @Sort@12 ??$__insertion_sort@PA'''+E+LESS+'''@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0'''+LESS+'''@Z
//@K '''+LI+'''
''','''extern "C" void __fastcall Sort(Entry* first, Entry* last, int less);

static Entry* g_first;
static int g_next;
class CAnimationEntry { public: long BankIndex, AnimName, GroupName; Components* Parts; };
template<class K, class V> class CKeyPairCompareLess { };
namespace std {
    template<class A, class B> struct pair { A first; B second; };
    template<class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C less);
}
typedef std::pair<unsigned long, CAnimationEntry> Pair;
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> Less;
template<> void __fastcall std::__linear_insert(Pair* from, Pair* to, Pair copy, Less)
{
    Entry* first = (Entry*)from; Entry* last = (Entry*)to; Entry& value = (Entry&)copy;
    int i = (int)(last - first);
    if (first != g_first || i != g_next++ || !Is(value, 30 - i, i == 2 ? 39 : i) || (i != 2 && !Held(i, 2, 0))) g_bad = 1;
    if (value.Parts) --value.Parts->Count;        // the copy is this function's own
}

static int Run()
{
    for (int n = 0; n < 6; ++n) {
        Entry e[7]; Fresh(); std::memset(e, 0xCD, sizeof e); g_first = &e[1]; g_next = 1;
        for (int i = 0; i < n; ++i) e[1 + i] = Make(30 - i, i == 2 ? 39 : i);
        Sort(&e[1], &e[1 + n], 0);
        if (g_next != (n < 1 ? 1 : n)) return 1 + n;
        for (int i = 0; i < n; ++i) if (!Is(e[1 + i], 30 - i, i == 2 ? 39 : i) || (i != 2 && !Held(i, 1, 0))) return 11 + n;
    }
    return 0;
}
''')
T['005e3b50']=('''// Behaviour test for 0x005E3B50, std::__introsort_loop over pair<unsigned long, CAnimationEntry>. It links the row's object.
// More than 16 entries are cut at the middle one of first, middle and last, the right part first, until 16 are left; at depth zero __partial_sort does the rest.
//@T @Loop@20 ??$__introsort_loop@PA'''+E+'U12@H'+LESS+'''@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@00H'''+LESS+'''@Z
//@K '''+UP+''' '''+PS+'''
''','''extern "C" void __fastcall Loop(Entry* first, Entry* last, Entry*, int depth, int less);

static int g_cuts, g_partial;
static unsigned long Middle(unsigned long a, unsigned long b, unsigned long c) { return a < b ? (b < c ? b : a < c ? c : a) : (a < c ? a : b < c ? c : b); }
class CAnimationEntry { public: long BankIndex, AnimName, GroupName; Components* Parts; };
template<class K, class V> class CKeyPairCompareLess { };
namespace std {
    template<class A, class B> struct pair { A first; B second; };
    template<class I, class T, class C> I __fastcall __unguarded_partition(I first, I last, T pivot, C less);
    template<class I, class T, class C> void __fastcall __partial_sort(I first, I middle, I last, T*, C less);
}
typedef std::pair<unsigned long, CAnimationEntry> Pair;
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> Less;
template<> Pair* __fastcall std::__unguarded_partition(Pair* from, Pair* to, Pair copy, Less)
{
    Entry* first = (Entry*)from; Entry* last = (Entry*)to; Entry& pivot = (Entry&)copy;
    ++g_cuts;
    if (last - first <= 16 || pivot.Key != Middle(first->Key, first[(last - first) / 2].Key, last[-1].Key) || !pivot.Parts || pivot.Parts->Count != 2) g_bad = 1;
    --pivot.Parts->Count;
    for (;;) {
        while (first->Key < pivot.Key) ++first;
        --last;
        while (pivot.Key < last->Key) --last;
        if (!(first < last)) return (Pair*)first;
        Entry t = *first; *first = *last; *last = t; ++first;
    }
}
template<> void __fastcall std::__partial_sort(Pair* from, Pair* middle, Pair* to, Pair*, Less)
{
    Entry* first = (Entry*)from; Entry* last = (Entry*)to;
    ++g_partial;
    if (middle != to || last - first <= 16) g_bad = 1;
    for (Entry* i = first; i != last; ++i) for (Entry* j = i; j != first && j->Key < j[-1].Key; --j) { Entry t = *j; *j = j[-1]; j[-1] = t; }
}

static int Run()
{
    static const int sizes[] = { 0, 1, 16, 17, 30, 39 };
    for (int s = 0; s < 6; ++s) for (int depth = 0; depth < 12; depth += depth < 2 ? 1 : 5) for (int step = 1; step < 38; step += 5) {
        Entry e[41]; Fresh(); std::memset(e, 0xCD, sizeof e); g_cuts = g_partial = 0;
        int n = sizes[s];
        for (int i = 0; i < n; ++i) e[1 + i] = Make((unsigned long)(i * step % 13) * 0x13000000UL, i);
        Loop(&e[1], &e[1 + n], 0, depth, 0);
        if (n <= 16 ? g_cuts || g_partial : depth == 0 ? g_cuts != 0 || g_partial != 1 : g_cuts == 0) return 1;
        if (depth == 11 && g_partial) return 2;
        if (n > 16 && depth == 1 && g_cuts != 1) return 6;
        unsigned char seen[40] = { 0 };
        for (int i = 0; i < n; ++i) {
            int id = e[1 + i].BankIndex - 100;
            if (id < 0 || id >= n || seen[id]++ || !Is(e[1 + i], (unsigned long)(id * step % 13) * 0x13000000UL, id) || !Held(id, 1, 0)) return 3;
            for (int j = i + 16; j < n; ++j) if (e[1 + j].Key < e[1 + i].Key) return 4;
        }
        if (!Untouched(&e[0], sizeof e[0]) || !Untouched(&e[1 + n], sizeof e[0])) return 5;
    }
    return 0;
}
''')
V='''struct Vector { Entry *First, *Last, *End; };
'''
T['005e32f0']=('''// Behaviour test for 0x005E32F0, vector<pair<unsigned long, CAnimationEntry> >::_M_fill_insert(position, n, value). It links the row's object.
// With room the entries from the position on move up and n copies come in, also when the value stands in the vector itself; without room
// _M_insert_overflow gets position, value, n and "not at the end". Every component map ends with one count for each entry that holds it.
//@T @Insert@20 ?_M_fill_insert@'''+VEC+'''QAEXPAU?$pair@KVCAnimationEntry@@@2@IABU32@@Z
//@S '''+OV+''' @Overflow@28
''',V+'''extern "C" void __fastcall Insert(Vector* vector, int, Entry* position, unsigned n, const Entry* value);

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
''')
GROW='''static int g_destroyed;
class CAnimationEntry { public: long BankIndex, AnimName, GroupName; Components* Parts; };
namespace std {
    template<class A, class B> struct pair { A first; B second; };
    struct __false_type { };
    template<class I> void __fastcall __destroy_aux(I first, I last, const __false_type&);
}
typedef std::pair<unsigned long, CAnimationEntry> Pair;
template<> void __fastcall std::__destroy_aux(Pair* from, Pair* to, const std::__false_type&)
{
    Entry* first = (Entry*)from; Entry* last = (Entry*)to;
    for (; first != last; ++first) { ++g_destroyed; if (first->Parts && --first->Parts->Count == 0) Delete(first->Parts); }
}
'''
T['005e38c0']=('''// Behaviour test for 0x005E38C0, CVectorMap<unsigned long, CAnimationEntry>::Insert(key, entry). It links the row's object.
// A pair of key and entry comes behind the last one and the map is marked as not sorted; a full map moves to twice the room, an empty one to room for one.
//@T @Insert@16 ?Insert@?$CVectorMap@KVCAnimationEntry@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@@QAEXABKABVCAnimationEntry@@@Z
'''+DA+'''''','''struct Map { Entry *First, *Last, *End; unsigned char Compare, Dirty, Rest[2]; };
extern "C" void __fastcall Insert(Map* map, int, const unsigned long* key, const long* entry);
'''+GROW+'''
static int Run()
{
    Map map; std::memset(&map, 0xCD, sizeof map); map.First = map.Last = map.End = 0;
    static const int room[] = { 1, 2, 4, 4, 8, 8, 8, 8, 16 };
    Fresh(); g_destroyed = 0; int moved = 0;
    for (int n = 0; n < 9; ++n) {
        Entry given = Make(0, n == 3 ? 39 : n); const unsigned long key = 0xF0000000UL - n;
        int full = map.Last == map.End ? n : 0; moved += full; map.Dirty = 0;
        Insert(&map, 0, &key, &given.BankIndex);
        if (map.Dirty != 1 || map.Compare != 0xCD || map.Rest[0] != 0xCD || map.Last != map.First + n + 1 || map.End != map.First + room[n] || g_destroyed != moved) return 1 + n;
        for (int i = 0; i <= n; ++i) if (!Is(map.First[i], 0xF0000000UL - i, i == 3 ? 39 : i) || (i != 3 && !Held(i, 2, 0))) return 11 + n;
    }
    return 0;
}
''')
T['005e36b0']=('''// Behaviour test for 0x005E36B0, vector<pair<unsigned long, CAnimationEntry> >::push_back(value). It links the row's object.
// The value is built behind the last entry; a full vector moves to twice the room (from none to one) and the old entries go.
//@T @PushBack@12 ?push_back@'''+VEC+'''QAEXABU?$pair@KVCAnimationEntry@@@2@@Z
'''+DA+'''''',V+'''extern "C" void __fastcall PushBack(Vector* vector, int, const Entry* value);
'''+GROW+'''
static int Run()
{
    Vector v = { 0, 0, 0 };
    static const int room[] = { 1, 2, 4, 4, 8, 8, 8, 8, 16 };
    Fresh(); g_destroyed = 0; int moved = 0;
    for (int n = 0; n < 9; ++n) {
        Entry given = Make(40 + n, n == 3 ? 39 : n);
        moved += v.Last == v.End ? n : 0;
        PushBack(&v, 0, &given);
        if (v.Last != v.First + n + 1 || v.End != v.First + room[n] || g_destroyed != moved) return 1 + n;
        for (int i = 0; i <= n; ++i) if (!Is(v.First[i], 40 + i, i == 3 ? 39 : i) || (i != 3 && !Held(i, 2, 0))) return 11 + n;
    }
    return 0;
}
''')
T['005e3c60']=('''// Behaviour test for 0x005E3C60, vector<pair<unsigned long, CAnimationEntry> >::resize(n). It links the row's object.
// A shorter vector gives its last entries to __destroy_aux; a longer one gets entries with key 0, both names -1 and no component map (the bank index is left as it is).
//@T @Resize@12 ?resize@'''+VEC+'''QAEXI@Z
'''+DA+'''''',V+'''extern "C" void __fastcall Resize(Vector* vector, int, unsigned n);
'''+GROW+'''
static int Run()
{
    for (int size = 0; size < 5; ++size) for (int room = 0; room < 4; ++room) for (int n = 0; n < 9; ++n) {
        Fresh(); g_destroyed = 0;
        Entry* e = (Entry*)std::malloc((size + room + 1) * sizeof(Entry)); std::memset(e, 0xCD, (size + room + 1) * sizeof(Entry));
        for (int i = 0; i < size; ++i) e[i] = Make(70 + i, i == 1 ? 39 : i);
        Vector v = { e, e + size, e + size + room };
        Resize(&v, 0, n);
        bool moved = n > size + room; int more = n - size;
        if (v.Last != v.First + n || v.End != v.First + (moved ? size + (size > more ? size : more) : size + room)) return 1;
        if (!moved && v.First != e) return 2;
        if (g_destroyed != (moved ? size : n < size ? size - n : 0)) return 3;
        for (int i = 0; i < n; ++i) {
            const Entry& x = v.First[i];
            if (i < size ? !Is(x, 70 + i, i == 1 ? 39 : i) : x.Key != 0 || x.AnimName != -1 || x.GroupName != -1 || x.Parts != 0) return 4;
        }
        for (int i = 0; i < size; ++i) if (i != 1 && !Held(i, i < n ? 1 : 0, i < n ? 0 : 1)) return 5;
        std::free(v.First);
    }
    return 0;
}
''')
for a,(h,b) in T.items():
    i=b.index('extern "C"') if b.startswith('extern') else 0
    open(A+'b/%s.cpp'%a,'w').write(h+FRONT+b+MAIN%(a,a))
print(len(T))
