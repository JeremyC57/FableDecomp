NS='''class CHeroAbilityDef; template<class T> class CDefPointer; typedef CDefPointer<const CHeroAbilityDef> DefP;
namespace std { struct __false_type { }; struct random_access_iterator_tag { };
template<class I, class O> O __fastcall __uninitialized_copy(I, I, O, const __false_type&);
template<class I, class O, class D> O __fastcall __copy(I, I, O, const random_access_iterator_tag&, D*);
template<class I> void __fastcall __destroy_aux(I, I, const __false_type&); }
'''
MEM=POISON+'''static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
'''
DEF_=MEM+'''struct Def { void** Table; long Refs; int Index; };
static Def g_def[8]; static void* g_defTable[4];
static void __fastcall Gone(Def* d) { char b[16]; sprintf(b, "gone%d", d->Index); Log(b); }
static void Wrong() { ++g_fails; printf("wrong slot\\n"); exit(1); }
static void Defs(long refs) { g_defTable[0] = g_defTable[2] = g_defTable[3] = (void*)Wrong; g_defTable[1] = (void*)Gone; for (int i = 0; i < 8; ++i) { g_def[i].Table = g_defTable; g_def[i].Refs = refs; g_def[i].Index = i; } }
'''
T['005f847f']=(('std::__copy over CDefPointer<const CHeroAbilityDef>','Pairs of old and new definitions: the same one is left alone, an old one loses a reference and goes at zero, a new one gains one, nulls on either side.'),0,DEF_+'''
extern "C" Def** __fastcall Function(Def** first, Def** last, Def** result, void* tag, int* distance);
int main()
{
    static const signed char from[] = { 0, 1, -1, 3, 4, -1 }, to[] = { 0, 2, 5, -1, 6, -1 };
    for (int n = -1; n <= 6; ++n) for (int refs = 1; refs < 3; ++refs) {
        Defs(refs); Def* a[8]; Def* b[8]; long want[8]; int i; char expect[60] = ""; for (i = 0; i < 8; ++i) { a[i] = b[i] = (Def*)0x55; want[i] = refs; }
        for (i = 0; i < 6; ++i) { a[i] = from[i] < 0 ? 0 : &g_def[from[i]]; b[i] = to[i] < 0 ? 0 : &g_def[to[i]]; }
        for (i = 0; i < n; ++i) if (from[i] != to[i]) { if (to[i] >= 0 && --want[to[i]] == 0) sprintf(expect + strlen(expect), "gone%d ", to[i]); if (from[i] >= 0) ++want[from[i]]; }
        Poison(); CHECK(Function(a, a + n, b, 0, 0) == b + (n > 0 ? n : 0)); EXPECT(expect);
        for (i = 0; i < 6; ++i) { CHECK(a[i] == (from[i] < 0 ? 0 : &g_def[from[i]])); CHECK(b[i] == (i < n ? a[i] : to[i] < 0 ? 0 : &g_def[to[i]])); } CHECK(b[6] == (Def*)0x55); for (i = 0; i < 8; ++i) CHECK(g_def[i].Refs == want[i]);
    }
}
''')
T['005f8c0a']=(('std::__copy_ptrs over CDefPointer<const CHeroAbilityDef>','Hands the range, the target, an iterator tag and a null distance to __copy and returns its answer.'),0,POISON+'''
extern "C" void* __fastcall Function(void* first, void* last, void* result, void* tag);
static int g_calls;
'''+NS+'''template<> DefP* __fastcall std::__copy(const DefP* first, const DefP* last, DefP* result, const std::random_access_iterator_tag& tag, int* distance) { ++g_calls; CHECK(first == (void*)1 && last == (void*)2 && result == (void*)3 && &tag != 0 && distance == 0); return (DefP*)4; }
DEF ??$__copy@
int main()
{
    Poison(); CHECK(Function((void*)1, (void*)2, (void*)3, 0) == (void*)4); CHECK(g_calls == 1);
}
''')
AUX=NS+'''static char* g_from; static char* g_to; static int g_destroyed;
template<> void __fastcall std::__destroy_aux(DefP* first, DefP* last, const std::__false_type& tag) { ++g_destroyed; g_from = (char*)first; g_to = (char*)last; CHECK(&tag != 0); CHECK(g_frees == 0); }
DEF ??$__destroy_aux@
'''
T['005f9f37']=(('std::vector<CDefPointer<const CHeroAbilityDef> >::_M_clear()','The elements are destroyed first, then the block is freed; an empty vector without a block frees nothing.'),0,MEM+'''
extern "C" void __fastcall Function(Vec* self);
'''+AUX+'''int main()
{
    static char block[40]; Vec v = { block, block + 12, block + 40 }; Fresh(); Poison(); Function(&v); CHECK(g_destroyed == 1 && g_from == block && g_to == block + 12); CHECK(g_frees == 1 && g_freed[0] == block);
    Vec e = { 0, 0, 0 }; Fresh(); Poison(); Function(&e); CHECK(g_destroyed == 2 && g_from == 0 && g_to == 0 && g_frees == 0);
}
''')
UCOPY=NS+'''static int g_copies; static void* g_target;
template<> DefP* __fastcall std::__uninitialized_copy(const DefP* first, const DefP* last, DefP* result, const std::__false_type& tag) { int size = (const char*)last - (const char*)first; ++g_copies; g_target = result; CHECK(&tag != 0); memcpy(result, first, size); return (DefP*)((char*)result + size); }
DEF ??$__uninitialized_copy@
'''
T['005f83d7']=(('std::vector<CDefPointer<const CHeroAbilityDef> >::_M_allocate_and_copy','A block for n pointers is allocated and the range is copied into it; without elements nothing is allocated.'),0,MEM+'''
extern "C" char* __fastcall Function(Vec* self, void*, unsigned int n, char* first, char* last);
'''+UCOPY+'''int main()
{
    static char source[] = "abcdefghijkl"; Vec v = { 0, 0, 0 };
    for (unsigned int n = 1; n < 6; ++n) { Fresh(); g_copies = 0; Poison(); char* p = Function(&v, 0, n, source, source + 4); CHECK(g_mallocs == 1 && g_size == 4 * n); CHECK(g_copies == 1 && g_target == p && !memcmp(p, "abcd", 4)); }
    Fresh(); g_copies = 0; Poison(); CHECK(Function(&v, 0, 0, source, source) == 0); CHECK(g_mallocs == 0 && g_copies == 1 && g_target == 0);
}
''')
T['005f9f5a']=(('std::vector<CDefPointer<const CHeroAbilityDef> >::operator=','Growing takes a new block through _M_allocate_and_copy after which the old one is cleared; else the live pointers are assigned and the rest is destroyed or constructed. All sizes from 0 to 4 on both sides, and x = x.'),0,DEF_+'''
extern "C" Vec* __fastcall Function(Vec* self, void*, const Vec* x);
'''+UCOPY+AUX.replace(NS,'')+'''static Def* g_new[8];
namespace std { template<class T> class allocator; template<class T, class A> class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned int n, I first, I last); }; }
template<> template<> DefP* std::vector<DefP, std::allocator<DefP> >::_M_allocate_and_copy<const DefP*>(unsigned int n, const DefP* first, const DefP* last) { int size = (const char*)last - (const char*)first; CHECK(n == (unsigned int)size / 4); Log("allocate"); memcpy(g_new, first, size); return (DefP*)g_new; }
extern "C" void __fastcall Clear(Vec* self) { Log("clear"); }
DEF ??$_M_allocate_and_copy@
ALT ?_M_clear@ = Clear/0
int main()
{
    for (int have = 0; have <= 4; ++have) for (int room = have; room <= 4; ++room) for (int n = 0; n <= 4; ++n) {
        Defs(3); Def* a[5]; Def* b[5]; int i; for (i = 0; i < 5; ++i) { a[i] = &g_def[i]; b[i] = i & 1 ? 0 : &g_def[4 + i / 2]; }
        Vec v = { (char*)a, (char*)(a + have), (char*)(a + room) }, x = { (char*)b, (char*)(b + n), (char*)(b + 5) }; Fresh(); g_copies = g_destroyed = 0;
        Poison(); CHECK(Function(&v, 0, &x) == &v); EXPECT(n > room ? "allocate clear " : "");
        CHECK(v.First == (n > room ? (char*)g_new : (char*)a) && v.Last == v.First + 4 * n && v.End == (n > room ? v.First + 4 * n : (char*)(a + room))); for (i = 0; i < n; ++i) CHECK(((Def**)v.First)[i] == b[i]);
        bool shrink = n <= room && have >= n, extend = n <= room && have < n; CHECK(g_destroyed == shrink && g_copies == extend); if (shrink) CHECK(g_from == (char*)(a + n) && g_to == (char*)(a + have)); if (extend) CHECK(g_target == a + have);
        CHECK(x.First == (char*)b && x.Last == (char*)(b + n)); int over = n > room ? 0 : have < n ? have : n; for (i = 0; i < 4; ++i) CHECK(g_def[i].Refs == (i < over ? 2 : 3));
    }
    Vec v = { (char*)0x10, (char*)0x20, (char*)0x30 }; g_copies = g_destroyed = 0; CHECK(Function(&v, 0, &v) == &v); EXPECT(""); CHECK(v.First == (char*)0x10 && v.Last == (char*)0x20 && g_copies + g_destroyed == 0);
}
''')
T['005fa10a']=(('std::vector<CDefPointer<const CHeroAbilityDef> >::_M_insert_overflow','A new block of twice the size, or of the size and the new elements; prefix, n copies of x and, unless appending, the suffix; each pointer gains a reference; the old block is cleared before the new one goes in.'),0,DEF_+'''
extern "C" void __fastcall Function(Vec* self, void*, Def** position, Def* const* x, void* tag, unsigned int n, bool atEnd);
static Vec g_before; extern "C" void __fastcall Clear(Vec* self) { Log("clear"); CHECK(!memcmp(self, &g_before, sizeof g_before)); }
ALT ?_M_clear@ = Clear/0
int main()
{
    for (int have = 0; have <= 4; ++have) for (int at = 0; at <= have; ++at) for (int n = 0; n <= 5; ++n) for (int end = 0; end < 2; ++end) for (int none = 0; none < 2; ++none) {
        Defs(3); Def* a[4]; int i; for (i = 0; i < 4; ++i) a[i] = i == 2 ? 0 : &g_def[i]; Def* x = none ? 0 : &g_def[7]; Vec v = { (char*)a, (char*)(a + have), (char*)(a + have) }; g_before = v; Fresh(); int room = have + (have > n ? have : n);
        Poison(); Function(&v, 0, a + at, &x, 0, n, end != 0); EXPECT("clear "); CHECK(g_mallocs == (room != 0) && g_size == 4u * room && g_frees == 0);
        int count = at + n + (end ? 0 : have - at); CHECK(v.Last == v.First + 4 * count && v.End == v.First + 4 * room); CHECK(room ? v.First == g_heap + 0x4000 : v.First == 0);
        Def** p = (Def**)v.First; for (i = 0; i < at; ++i) CHECK(p[i] == a[i]); for (i = 0; i < n; ++i) CHECK(p[at + i] == x); if (!end) for (i = at; i < have; ++i) CHECK(p[n + i] == a[i]);
        for (i = 0; i < 4; ++i) CHECK(g_def[i].Refs == (i != 2 && i < have && (i < at || !end) ? 4 : 3)); CHECK(g_def[7].Refs == (none ? 3 : 3 + n));
    }
}
''')
T['005fa3a5']=(('std::vector<CDefPointer<const CHeroAbilityDef> >::push_back','With room the pointer is stored at the end and gains a reference; a full vector hands the end, the value, 1 and "at the end" to _M_insert_overflow.'),0,DEF_+'''
extern "C" void __fastcall Function(Vec* self, void*, Def* const* x);
static int g_grown; static Def* const* g_x;
extern "C" void __fastcall Overflow(Vec* self, void*, char* position, Def* const* x, void* tag, unsigned int n, bool atEnd) { ++g_grown; CHECK(position == self->Last && x == g_x && tag != 0 && n == 1 && atEnd); }
ALT ?_M_insert_overflow@ = Overflow/0
int main()
{
    for (int have = 0; have < 3; ++have) for (int none = 0; none < 2; ++none) {
        Defs(3); Def* a[3] = { (Def*)0x51, (Def*)0x52, (Def*)0x53 }; Def* x = none ? 0 : &g_def[1]; g_x = &x; Vec v = { (char*)a, (char*)(a + have), (char*)(a + 2) }; g_grown = 0; Poison(); Function(&v, 0, &x);
        CHECK(g_grown == (have == 2)); CHECK(v.First == (char*)a && v.End == (char*)(a + 2) && v.Last == (char*)(a + (have < 2 ? have + 1 : 2))); for (int i = 0; i < 3; ++i) CHECK(a[i] == (i == have && have < 2 ? x : (Def*)(0x51 + i))); CHECK(g_def[1].Refs == (none || have == 2 ? 3 : 4));
    }
}
''')
T['005f4c45']=(('CTCInventoryAbilities::GetAvailableAbilityDefs','Entries with every mix of level, definition and answer of IsAbilityPotentiallyAvailable: the definitions that count are appended in order, each with a reference more.'),0,DEF_+'''
extern "C" void __fastcall Function(char* self, void*, Vec* defs);
struct Entry { long Level; char* Def; }; static char g_self[0x180], g_ability[8][0x40]; static int g_asked, g_yes;
extern "C" int __fastcall Available(char* self, void*, long ability) { CHECK(self == g_self && ability >= 70 && ability < 78); ++g_asked; return 0xAA00 | (g_yes >> (ability - 70) & 1); }
extern "C" void __fastcall Overflow(Vec* self, void*, char* position, char* const* x, void* tag, unsigned int n, bool atEnd) { ++g_fails; printf("no growth is needed\\n"); }
ALT ?IsAbilityPotentiallyAvailable@ = Available/0
ALT ?_M_insert_overflow@ = Overflow/0
int main()
{
    static const long level[] = { 0, -1, 3, 0, -2, 1, 5, 0 }; int i;
    for (g_yes = 0; g_yes < 256; ++g_yes) for (int n = 0; n < 9; n += 4) {
        Entry e[9]; char* out[9]; char* want[9]; int count = 0, asked = 0; for (i = 0; i < 8; ++i) { memset(g_ability[i], 0, 0x40); At<long>(g_ability[i], 4) = 3; At<long>(g_ability[i], 0x3C) = 70 + i; e[i].Level = level[i]; e[i].Def = i == 3 ? 0 : g_ability[i]; }
        for (i = 0; i < n; ++i) if (level[i] > -1 && i != 3) { ++asked; if (g_yes >> i & 1) want[count++] = g_ability[i]; }
        At<Vec>(g_self, 0x160).First = (char*)e; At<Vec>(g_self, 0x160).Last = (char*)(e + n); Vec v = { (char*)out, (char*)(out + 1), (char*)(out + 9) }; out[0] = (char*)0x77; g_asked = 0;
        Poison(); Function(g_self, 0, &v); CHECK(g_asked == asked); CHECK(v.Last == (char*)(out + 1 + count) && out[0] == (char*)0x77); for (i = 0; i < count; ++i) CHECK(out[1 + i] == want[i] && At<long>(want[i], 4) == 4);
    }
}
''')
TREE=MEM+'''struct TNode { bool Color; TNode* Parent; TNode* Left; TNode* Right; KEYTYPE Key; VALUETYPE Value; };
struct Tree { TNode* Header; unsigned int Count; char Less; };
static TNode g_nodes[8]; static TNode g_header; static Tree g_tree;
static TNode* Half(int from, int to, TNode* parent) { if (from >= to) return 0; int k = (from + to) / 2; TNode* n = &g_nodes[k]; n->Parent = parent; n->Left = Half(from, k, n); n->Right = Half(k + 1, to, n); return n; }
static void BuildTree(int n) { g_tree.Header = &g_header; g_tree.Count = n; g_header.Parent = Half(0, n, &g_header); g_header.Left = n ? &g_nodes[0] : &g_header; g_header.Right = n ? &g_nodes[n - 1] : &g_header; g_header.Color = false; }
'''
def tree(k,v):return TREE.replace('KEYTYPE',k).replace('VALUETYPE',v)
T['005bacec']=(('the lower bound of the tree of map<EClothingSuitPart, bool>','Balanced trees of none to seven signed keys, asked for every key and for the ones beside it: the first node that is not less, or the header.'),0,tree('int','bool')+'''
extern "C" TNode* __fastcall Function(const Tree* self, void*, const int* key);
int main()
{
    for (int n = 0; n < 8; ++n) for (int k = -7; k < 12; ++k) {
        for (int i = 0; i < 8; ++i) g_nodes[i].Key = 2 * i - 5; BuildTree(n); TNode* want = &g_header; for (int j = n; j--; ) if (g_nodes[j].Key >= k) want = &g_nodes[j]; Poison(); CHECK(Function(&g_tree, 0, &k) == want);
    }
}
''')
T['00b2e830']=(('the lower bound of the tree of map<pair<long, long>, CEngineTextureMorph>','Trees of none to seven keys that share the first or the second number, asked for all pairs around them: the first node that is not less, or the header.'),0,'struct Pair { long First; long Second; };\n'+tree('Pair','int')+'''
extern "C" TNode* __fastcall Function(const Tree* self, void*, const Pair* key);
static bool Less(const Pair& a, const Pair& b) { return a.First != b.First ? a.First < b.First : a.Second < b.Second; }
int main()
{
    static const Pair keys[] = { { -3, 9 }, { 0, -4 }, { 0, 0 }, { 0, 5 }, { 2, -9 }, { 2, 1 }, { 7, 0 } };
    for (int n = 0; n < 8; ++n) for (int a = -4; a < 9; ++a) for (int b = -10; b < 11; ++b) {
        for (int i = 0; i < 7; ++i) g_nodes[i].Key = keys[i]; BuildTree(n); Pair k = { a, b }; TNode* want = &g_header; for (int j = n; j--; ) if (!Less(keys[j], k)) want = &g_nodes[j]; Poison(); CHECK(Function(&g_tree, 0, &k) == want);
    }
}
''')
T['0070a860']=(('find of the tree of map<long, CEngineTextureDecal>','Trees of none to seven keys, asked for every key and for the ones beside it: the node with the key, or the header.'),0,tree('long','int')+'''
extern "C" TNode** __fastcall Function(const Tree* self, void*, TNode** result, const long* key);
int main()
{
    for (int n = 0; n < 8; ++n) for (long k = -7; k < 12; ++k) {
        for (int i = 0; i < 8; ++i) g_nodes[i].Key = 2 * i - 5; BuildTree(n); TNode* want = &g_header; for (int j = 0; j < n; ++j) if (g_nodes[j].Key == k) want = &g_nodes[j]; TNode* found = 0; Poison(); CHECK(Function(&g_tree, 0, &found, &k) == &found); CHECK(found == want);
    }
}
''')
T['005bbc4e']=(('std::map<EClothingSuitPart, bool>::operator[]','Keys in several orders: a new key gets a node with the value false, a known one its old value, and the tree stays in order. _M_lower_bound and the balancing are the test\'s own.'),0,tree('int','bool')+'''
extern "C" bool* __fastcall Function(Tree* self, void*, const int* key);
extern "C" TNode* __fastcall LowerBound(const Tree* self, void*, const int* key) { TNode* y = self->Header; for (TNode* x = y->Parent; x; ) if (x->Key < *key) x = x->Right; else { y = x; x = x->Left; } return y; }
extern "C" void __cdecl Rebalance(TNode* x, TNode** root) { x->Color = false; }
ALT ?_M_lower_bound@ = LowerBound/0
ALTD ?_Rebalance@ = Rebalance
static TNode* Next(TNode* n) { if (n->Right) { n = n->Right; while (n->Left) n = n->Left; return n; } TNode* y = n->Parent; while (n == y->Right) { n = y; y = y->Parent; } return n->Right != y ? y : n; }
int main()
{
    static const int order[4][7] = { { 1, 2, 3, 4, 5, 6, 7 }, { 7, 6, 5, 4, 3, 2, 1 }, { 4, 2, 6, 1, 3, 5, 7 }, { 4, -1, 4, 9, 4, -1, 2 } };
    for (int k = 0; k < 4; ++k) {
        Fresh(); BuildTree(0); bool have[12] = { 0 }, value[12] = { 0 }; int count = 0;
        for (int i = 0; i < 7; ++i) { int key = order[k][i]; Poison(); bool* p = Function(&g_tree, 0, &key); CHECK(*(unsigned char*)p == (have[key + 1] && value[key + 1])); CHECK(*(int*)((char*)p - 4) == key); if (!have[key + 1]) { have[key + 1] = true; ++count; } *(int*)p = 0; *p = value[key + 1] = (i & 1) == 0; CHECK(g_tree.Count == (unsigned)count && g_mallocs == count); }
        int seen = 0, last = -99; for (TNode* n = g_header.Left; n != &g_header; n = Next(n)) { CHECK(n->Key > last && have[n->Key + 1] && n->Value == value[n->Key + 1]); last = n->Key; ++seen; } CHECK(seen == count && g_header.Right->Key == last);
    }
}
''')
T['0065f116']=(('CIsHornTaskWithThisHorn::operator()','The horn of the functor against the horn of the task, which is asked at +8; the by-value task loses its reference in every case, and the last one takes the task along.'),0,VIL+'''
struct Smart { void* Table; void* Data; };
extern "C" int __fastcall Function(const Smart* self, void*, Counted task);
struct HornTask { void* Table; long Refs; Smart Horn; }; static void* g_deleted; static int g_blocks; void __cdecl operator delete(void* p) { CHECK(p == &g_info[0]); ++g_blocks; }
extern "C" void* __fastcall Item(const Smart* p) { return p->Data; }
ALT ?GetPItem@ = Item/0
static void __fastcall DeleteTask(void* p) { g_deleted = p; }
int main()
{
    for (int same = 0; same < 2; ++same) for (long count = 1; count < 4; ++count) {
        Smart horn = { (void*)0x31, (void*)0x7001 }; HornTask t = { (void*)0x32, 5, { (void*)0x33, (void*)(same ? 0x7001 : 0x7002) } }; g_info[0].Count = count; g_info[0].Data = &t; g_info[0].Delete = DeleteTask; g_deleted = 0; g_blocks = 0; Counted c = { &t, &g_info[0] };
        Poison(); CHECK((Function(&horn, 0, c) & 0xFF) == same); CHECK(g_info[0].Count == count - 1); CHECK(g_deleted == (count == 1 ? &t : 0) && g_blocks == (count == 1));
    }
}
''')
