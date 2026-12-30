T['0047b330']=(('CHeroLogBookEntry\'s scalar deleting destructor','The three texts go last to first; the entry goes to operator delete only with bit 0 of the flags; the entry is the answer.'),0,POISON+'''
extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
static char g_entry[0xC]; extern "C" void __fastcall Free(char* text) { char b[20]; sprintf(b, "text%d", (int)(text - g_entry)); Log(b); }
void __cdecl operator delete(void* p) { CHECK(p == g_entry); Log("delete"); }
ALT ??1CWideString@@ = Free/0
int main()
{
    for (unsigned int flags = 0; flags < 5; ++flags) { Poison(); CHECK(Function(g_entry, 0, flags) == g_entry); EXPECT(flags & 1 ? "text8 text4 text0 delete " : "text8 text4 text0 "); }
}
''')
BLENDS=MEM+'''struct Blend { long Texture; long Type; long Diffuse; long Specular; }; struct Blends { Blend* First; Blend* Last; Blend* End; }; struct Decal { long Texture; long Id; Blends List; };
static int g_copies;
static void SetDecal(Decal* d, int k, Blend* blends) { d->Texture = 100 + k; d->Id = 200 + k; d->List.First = blends; d->List.Last = blends + 1 + k % 3; d->List.End = d->List.Last; for (int i = 0; i < 3; ++i) { blends[i].Texture = 1000 * k + i; blends[i].Type = i; blends[i].Diffuse = 7 * k; blends[i].Specular = ~k; } }
static bool SameBlends(const Blends& a, const Blends& b) { int n = b.Last - b.First; return a.Last - a.First == n && (n == 0 || a.First != b.First) && !memcmp(a.First, b.First, n * sizeof(Blend)); }
static bool SameDecal(const Decal& a, const Decal& b) { return a.Texture == b.Texture && a.Id == b.Id && SameBlends(a.List, b.List); }
'''
COPYL='''extern "C" Blends* __fastcall CopyBlends(Blends* self, void*, const Blends* x) { ++g_copies; int n = x->Last - x->First; self->First = n ? (Blend*)malloc(n * sizeof(Blend)) : 0; self->Last = self->End = self->First + n; if (n) memcpy(self->First, x->First, n * sizeof(Blend)); return self; }
ALT ??0?$vector@VCCompositeBlendDesc@ = CopyBlends/0
'''
COPYB='''extern "C" Blend* __fastcall CopyBlend(Blend* self, void*, const Blend* x) { ++g_copies; memcpy(self, x, sizeof *self); return self; }
ALT ??0CCompositeBlendDesc@@ = CopyBlend/0
'''
T['006cb010']=(('std::vector<CCompositeBlendDesc>::push_back','The blend goes to the end; a full vector gets a block of twice the size (one place for none), the old block is freed.'),0,BLENDS+'''
extern "C" void __fastcall Function(Blends* self, void*, const Blend* x);
int main()
{
    for (int have = 0; have < 5; ++have) for (int room = have; room < 6; ++room) {
        Blend a[6]; int i; for (i = 0; i < 6; ++i) { a[i].Texture = 10 * i; a[i].Type = 10 * i + 1; a[i].Diffuse = 10 * i + 2; a[i].Specular = 10 * i + 3; } Blend x = { 91, 92, 93, 94 }; Blends v = { room ? a : 0, (room ? a : 0) + have, (room ? a : 0) + room }; bool full = have == room; int size = full ? have ? 2 * have : 1 : room;
        Fresh(); Poison(); Function(&v, 0, &x); CHECK(g_mallocs == full && g_frees == (full && room)); if (full) CHECK(g_size == 16u * size && (char*)v.First == g_heap + 0x4000); else CHECK(v.First == a); if (g_frees) CHECK(g_freed[0] == a); CHECK(v.Last == v.First + have + 1 && v.End == v.First + size);
        for (i = 0; i < have; ++i) CHECK(v.First[i].Texture == 10 * i && v.First[i].Type == 10 * i + 1 && v.First[i].Diffuse == 10 * i + 2 && v.First[i].Specular == 10 * i + 3); CHECK(!memcmp(v.First + have, &x, sizeof x)); if (!full && have + 1 < 6) CHECK(a[have + 1].Texture == 10 * (have + 1));
    }
}
''')
T['0070aaf0']=(('std::__uninitialized_fill_n over CEngineTextureDecal','n decals with the numbers of x and a blend list of their own each; the end is the answer, the place behind it stays as it was.'),0,BLENDS+'''
extern "C" Decal* __fastcall Function(Decal* first, unsigned int n, const Decal* x, const void* tag);
'''+COPYB+'''int main()
{
    Blend b[3]; for (int k = 0; k < 4; ++k) for (unsigned int n = 0; n < 5; ++n) { Decal x; SetDecal(&x, k, b); if (k == 3) x.List.First = x.List.Last = x.List.End = 0; int each = x.List.Last - x.List.First; Decal d[6]; memset(d, 0x5B, sizeof d); g_copies = 0; Fresh(); Poison(); CHECK(Function(d, n, &x, 0) == d + n); CHECK(g_copies == (int)n * each && g_mallocs == (each ? (int)n : 0)); for (unsigned int i = 0; i < n; ++i) CHECK(SameDecal(d[i], x) && d[i].List.End == d[i].List.Last); CHECK(d[n].Texture == 0x5B5B5B5B); }
}
''')
T['0070b240']=(('std::vector<CEngineTextureDecal>::_M_insert_overflow','A new block of twice the size, or of the size and the new decals; prefix, n copies of x and, unless appending, the suffix; every old list and the old block are freed.'),0,BLENDS+'''
extern "C" void __fastcall Function(Vec* self, void*, Decal* position, const Decal* x, const void* tag, unsigned int n, bool atEnd);
'''+COPYL+'''int main()
{
    static Blend b[6][3];
    for (int have = 0; have < 4; ++have) for (int at = 0; at <= have; ++at) for (int n = 0; n < 5; ++n) for (int end = 0; end < 2; ++end) {
        Decal a[4], x; int i; for (i = 0; i < 4; ++i) SetDecal(&a[i], i, b[i]); SetDecal(&x, 5, b[5]); Vec v = { have ? (char*)a : 0, (have ? (char*)a : 0) + 20 * have, (have ? (char*)a : 0) + 20 * have }; Decal* old = have ? a : 0; int room = have + (have > n ? have : n), count = at + n + (end ? 0 : have - at);
        g_copies = 0; Fresh(); Poison(); Function(&v, 0, old + at, &x, 0, n, end != 0); CHECK(g_copies == count && g_mallocs == count + (room != 0)); CHECK(v.First == (room ? g_heap + 0x4000 : 0) && v.Last == v.First + 20 * count && v.End == v.First + 20 * room);
        Decal* p = (Decal*)v.First; for (i = 0; i < at; ++i) CHECK(SameDecal(p[i], a[i])); for (i = 0; i < n; ++i) CHECK(SameDecal(p[at + i], x)); if (!end) for (i = at; i < have; ++i) CHECK(SameDecal(p[n + i], a[i])); CHECK(g_frees == have + (have != 0)); for (i = 0; i < have; ++i) CHECK(g_freed[i] == b[i]); if (have) CHECK(g_freed[have] == a);
    }
}
''')
PUSH='''extern "C" void __fastcall Overflow(Vec* self, void*, char* position, const void* x, const void* tag, unsigned int n, bool atEnd) { ++g_grown; CHECK(position == self->Last && x == g_x && tag != 0 && n == 1 && atEnd); }
ALT ?_M_insert_overflow@ = Overflow/0
'''
T['0070b350']=(('std::vector<CEngineTextureDecal>::push_back','With room the decal is copied to the end; a full vector hands the end, the decal, 1 and "at the end" to _M_insert_overflow.'),0,BLENDS+'''
extern "C" void __fastcall Function(Vec* self, void*, const Decal* x);
static int g_grown; static const void* g_x;
'''+COPYL+PUSH+'''int main()
{
    Blend b[3]; Decal x; SetDecal(&x, 5, b); g_x = &x; for (int have = 0; have < 4; ++have) { Decal a[4]; memset(a, 0x5B, sizeof a); Vec v = { (char*)a, (char*)(a + have), (char*)(a + 3) }; g_copies = g_grown = 0; Fresh(); Poison(); Function(&v, 0, &x); bool full = have == 3; CHECK(g_grown == full && g_copies == !full); CHECK(v.First == (char*)a && v.Last == (char*)(a + (full ? 3 : have + 1)) && v.End == (char*)(a + 3)); for (int i = 0; i < 4; ++i) CHECK(i == have && !full ? SameDecal(a[i], x) : a[i].Texture == 0x5B5B5B5B); }
}
''')
T['00bef9c0']=(('std::vector<pair<pair<long, long>, CEngineTextureDecal> >::push_back','With room the key and the decal are copied to the end; a full vector hands the end, the entry, 1 and "at the end" to _M_insert_overflow.'),0,BLENDS+'''struct Entry { long First; long Second; Decal Value; };
extern "C" void __fastcall Function(Vec* self, void*, const Entry* x);
static int g_grown; static const void* g_x;
'''+COPYL+PUSH+'''int main()
{
    Blend b[3]; Entry x; x.First = 31; x.Second = 32; SetDecal(&x.Value, 5, b); g_x = &x; for (int have = 0; have < 4; ++have) { Entry a[4]; memset(a, 0x5B, sizeof a); Vec v = { (char*)a, (char*)(a + have), (char*)(a + 3) }; g_copies = g_grown = 0; Fresh(); Poison(); Function(&v, 0, &x); bool full = have == 3; CHECK(g_grown == full && g_copies == !full); CHECK(v.First == (char*)a && v.Last == (char*)(a + (full ? 3 : have + 1)) && v.End == (char*)(a + 3)); for (int i = 0; i < 4; ++i) CHECK(i == have && !full ? a[i].First == 31 && a[i].Second == 32 && SameDecal(a[i].Value, x.Value) : a[i].First == 0x5B5B5B5B); }
}
''')
T['00befbc0']=(('CVectorMap<pair<long, long>, CEngineTextureDecal, ..>::Insert','Key and decal go to push_back as one entry, whose copy of the blends is released afterwards; the map is marked as unsorted.'),0,BLENDS+'''struct Entry { long First; long Second; Decal Value; };
extern "C" void __fastcall Function(char* map, void*, const long* key, const Decal* value);
static char g_map[0x14]; static int g_pushed; static const Decal* g_value;
'''+COPYL+'''extern "C" void __fastcall Push(char* map, void*, const Entry* x) { ++g_pushed; CHECK(map == g_map && x->First == 41 && x->Second == 42 && SameDecal(x->Value, *g_value)); CHECK(g_frees == 0 && g_map[0xD] == 0); }
ALT ?push_back@ = Push/0
int main()
{
    long key[2] = { 41, 42 }; Blend b[3]; for (int k = 0; k < 3; ++k) { Decal d; SetDecal(&d, k, b); if (k == 2) d.List.First = d.List.Last = d.List.End = 0; g_value = &d; memset(g_map, 0, sizeof g_map); g_pushed = g_copies = 0; Fresh(); Poison(); Function(g_map, 0, key, &d); CHECK(g_pushed == 1 && g_copies == 1 && g_mallocs == (k < 2) && g_frees == (k < 2)); for (int i = 0; i < 0x14; ++i) CHECK(g_map[i] == (i == 0xD)); if (k < 2) CHECK(g_freed[0] == g_heap + 0x4000); }
}
''')
T['00b2ef70']=(('_M_create_node of the tree of map<pair<long, long>, CEngineTextureMorph>','A node of 44 bytes with the key, the numbers and a copy of the blends at +10h; the links are left alone.'),0,BLENDS+'''struct Value { long First; long Second; Decal Morph; }; struct Node { char Links[0x10]; Value Pair; };
extern "C" Node* __fastcall Function(void* self, void*, const Value* x);
'''+COPYL+'''int main()
{
    Blend b[3]; for (int k = 0; k < 3; ++k) { Value x; x.First = 51 + k; x.Second = 61 + k; SetDecal(&x.Morph, k, b); g_copies = 0; Fresh(); Poison(); Node* n = Function(0, 0, &x); CHECK((char*)n == g_heap + 0x4000 && g_mallocs == 2 && g_frees == 0 && g_copies == 1); CHECK(n->Pair.First == 51 + k && n->Pair.Second == 61 + k && SameDecal(n->Pair.Morph, x.Morph) && (char*)n->Pair.Morph.List.First == (char*)n + 64); for (int i = 0; i < 0x10; ++i) CHECK(n->Links[i] == 0x5B); }
}
''')
T['00b2f5e0']=(('std::map<pair<long, long>, CEngineTextureMorph>::operator[]','A known key gives its record; a new one is put in with an empty record before the first key that is not less, also behind the last one.'),0,BLENDS+'''struct Pair { long First; long Second; };
struct TNode { bool Color; TNode* Parent; TNode* Left; TNode* Right; Pair Key; Decal Value; }; struct Tree { TNode* Header; unsigned int Count; };
extern "C" Decal* __fastcall Function(Tree* self, void*, const Pair* key);
static TNode g_header, g_nodes[6], g_new; static Tree g_tree = { &g_header, 6 }; static TNode* g_bound; static const Pair* g_key; static int g_inserted;
extern "C" TNode* __fastcall LowerBound(Tree* self, void*, const Pair* key) { CHECK(self == &g_tree && key == g_key); return g_bound; }
struct Value { Pair Key; Decal Morph; };
extern "C" TNode** __fastcall Insert(Tree* self, void*, TNode** result, TNode* position, const Value* x) { ++g_inserted; CHECK(self == &g_tree && position == g_bound && x->Key.First == g_key->First && x->Key.Second == g_key->Second); CHECK(x->Morph.Texture == 0 && x->Morph.Id == 0 && x->Morph.List.First == 0 && x->Morph.List.Last == 0 && x->Morph.List.End == 0); *result = &g_new; return result; }
ALT ?_M_lower_bound@ = LowerBound/0
ALT ?insert_unique@ = Insert/0
int main()
{
    static const Pair keys[] = { { -3, 9 }, { 0, -4 }, { 0, 0 }, { 0, 5 }, { 2, -9 }, { 2, 1 } }; int i; for (i = 0; i < 6; ++i) g_nodes[i].Key = keys[i];
    for (int a = -4; a < 5; ++a) for (int b = -10; b < 11; ++b) { Pair k = { a, b }; g_key = &k; g_bound = &g_header; bool known = false; for (i = 6; i--; ) if (keys[i].First > a || (keys[i].First == a && keys[i].Second >= b)) g_bound = &g_nodes[i]; if (g_bound != &g_header) known = g_bound->Key.First == a && g_bound->Key.Second == b; g_inserted = 0; Fresh(); Poison(); CHECK(Function(&g_tree, 0, &k) == (known ? &g_bound->Value : &g_new.Value)); CHECK(g_inserted == !known && g_mallocs == g_frees); }
}
''')
KEY=MEM+'''struct Key { long Numbers[12]; long Name; long Last; }; static int g_copies, g_gone;
static void SetKey(Key* k, int n) { for (int i = 0; i < 12; ++i) k->Numbers[i] = 100 * n + i; k->Name = 1000 + n; k->Last = 5000 + n; }
static bool Is(const Key& k, int n) { Key w; SetKey(&w, n); return !memcmp(&k, &w, sizeof w); }
extern "C" Key* __fastcall CopyKey(Key* self, void*, const Key* x) { ++g_copies; CHECK(x->Name != 0); memcpy(self, x, sizeof *self); return self; }
extern "C" void __fastcall FreeName(long* name) { ++g_gone; CHECK(*name != 0); *name = 0; }
ALT ??1CCharString@@QAE@XZ = FreeName/0
ALT ??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABV01@@Z = CopyKey/0
'''
T['0075f860']=(('std::vector<CKeyCamera>::_M_insert_overflow','A new block of twice the size, or of the size and the new keys; prefix, n copies of x and, unless appending, the suffix; every old name and the old block are released.'),0,'KEY'.replace('KEY',KEY)+'''
extern "C" void __fastcall Function(Vec* self, void*, Key* position, const Key* x, const void* tag, unsigned int n, bool atEnd);
int main()
{
    for (int have = 0; have < 5; ++have) for (int at = 0; at <= have; ++at) for (int n = 0; n < 6; ++n) for (int end = 0; end < 2; ++end) {
        Key a[5], x; int i; for (i = 0; i < 5; ++i) SetKey(&a[i], i); SetKey(&x, 9); Key* old = have ? a : 0; Vec v = { (char*)old, (char*)(old + have), (char*)(old + have) }; int room = have + (have > n ? have : n), count = at + n + (end ? 0 : have - at);
        g_copies = g_gone = 0; Fresh(); Poison(); Function(&v, 0, old + at, &x, 0, n, end != 0); CHECK(g_copies == count && g_gone == have && g_mallocs == (room != 0) && g_size == 56u * room && g_frees == (have != 0)); if (have) CHECK(g_freed[0] == a); CHECK(v.First == (room ? g_heap + 0x4000 : 0) && v.Last == v.First + 56 * count && v.End == v.First + 56 * room);
        Key* p = (Key*)v.First; for (i = 0; i < at; ++i) CHECK(Is(p[i], i)); for (i = 0; i < n; ++i) CHECK(Is(p[at + i], 9)); if (!end) for (i = at; i < have; ++i) CHECK(Is(p[n + i], i)); for (i = 0; i < 5; ++i) CHECK((a[i].Name == 0) == (i < have)); CHECK(Is(x, 9));
    }
}
''')
T['0075faa0']=(('std::vector<CKeyCamera>::push_back','With room the key is copied to the end; a full vector grows to twice the size, the old keys are released.'),0,KEY+'''
extern "C" void __fastcall Function(Vec* self, void*, const Key* x);
int main()
{
    for (int have = 0; have < 5; ++have) for (int room = have; room < 6; ++room) {
        Key a[6], x; int i; for (i = 0; i < 6; ++i) SetKey(&a[i], i); SetKey(&x, 9); Key* old = room ? a : 0; Vec v = { (char*)old, (char*)(old + have), (char*)(old + room) }; bool full = have == room; int size = full ? have ? 2 * have : 1 : room; g_copies = g_gone = 0; Fresh(); Poison(); Function(&v, 0, &x);
        CHECK(g_copies == (full ? have + 1 : 1) && g_gone == (full ? have : 0) && g_mallocs == full && g_frees == (full && room)); CHECK(v.First == (full ? g_heap + 0x4000 : (char*)a) && v.Last == v.First + 56 * (have + 1) && v.End == v.First + 56 * size); Key* p = (Key*)v.First; for (i = 0; i < have; ++i) CHECK(Is(p[i], i)); CHECK(Is(p[have], 9)); if (!full && have < 5) CHECK(Is(a[have + 1], have + 1));
    }
}
''')
T['0075fae0']=(('std::vector<CKeyCamera>::insert(iterator, const CKeyCamera&)','Every place in vectors of none to four keys, with and without room, the new key from outside or out of the vector itself; the place of the new key is the answer.'),0,KEY+'''
extern "C" char* __fastcall Function(Vec* self, void*, Key* position, const Key* x);
extern "C" Key* __fastcall Assign(Key* self, void*, const Key* x) { CHECK(self->Name != 0 && x->Name != 0); memcpy(self, x, sizeof *self); return self; }
ALT ??4CKeyCamera@ = Assign/0
int main()
{
    for (int have = 0; have < 5; ++have) for (int full = 0; full < 2; ++full) for (int at = 0; at <= have; ++at) for (int from = -1; from < have; ++from) {
        Key a[6], x; int i; for (i = 0; i < 6; ++i) SetKey(&a[i], i); SetKey(&x, 9); Vec v = { (char*)a, (char*)(a + have), (char*)(a + (full ? have : 6)) }; int n = from < 0 ? 9 : from; g_copies = g_gone = 0; Fresh(); Poison(); char* place = Function(&v, 0, a + at, from < 0 ? &x : a + from);
        CHECK(place == v.First + 56 * at && v.Last == v.First + 56 * (have + 1)); CHECK(v.First == (full ? g_heap + 0x4000 : (char*)a) && v.End == v.First + 56 * (full ? have ? 2 * have : 1 : 6)); CHECK(g_copies - g_gone == 1 && g_mallocs == full && g_frees == full);
        Key* p = (Key*)v.First; for (i = 0; i <= have; ++i) CHECK(Is(p[i], i < at ? i : i == at ? n : i - 1)); if (!full && have < 5) CHECK(Is(a[have + 1], have + 1));
    }
}
''')
T['0075e460']=(('CTCCameraPointScriptedSpline::EditUpdateInsert','A key of the camera\'s place and direction with the two numbers of the selected key goes in before that key and is the selected one then; without a selection only the splines are rebuilt.'),0,POISON+'''struct Key { float Numbers[12]; long Name; long Last; }; static char g_self[0x80], g_camera[0x40]; static Key g_keys[3];
extern "C" void __fastcall Function(char* self, void*, void* camera);
extern "C" Key* __fastcall MakeKey(Key* self, void*, void* place, void* direction, float view, float speed, float a, float b, float c) { CHECK(place == g_camera && direction == g_camera + 0x18 && view == 0.75f && speed == 3.5f && a == 1 && b == 2 && c == 0); self->Name = 77; Log("key"); return self; }
extern "C" Key* __fastcall Insert(void* keys, void*, Key* position, const Key* x) { CHECK(keys == g_self + 0x68 && position == &g_keys[1] && x->Name == 77); Log("insert"); return &g_keys[2]; }
extern "C" void __fastcall FreeName(long* name) { CHECK(*name == 77); Log("name"); }
extern "C" void __fastcall Splines(char* self) { CHECK(self == g_self); Log("splines"); }
ALT ??0CKeyCamera@ = MakeKey/0
ALT ?insert@ = Insert/0
ALT ??1CCharString@@ = FreeName/0
ALT ?UpdateSplines@ = Splines/0
int main()
{
    g_keys[1].Numbers[7] = 0.75f; g_keys[1].Numbers[9] = 3.5f; At<Key*>(g_self, 0x68) = g_keys; At<Key*>(g_self, 0x6C) = g_keys + 3; At<Key*>(g_self, 0x74) = g_keys + 1; Poison(); Function(g_self, 0, g_camera); EXPECT("key insert name splines "); CHECK(At<Key*>(g_self, 0x74) == g_keys + 2);
    At<Key*>(g_self, 0x74) = g_keys + 3; Poison(); Function(g_self, 0, g_camera); EXPECT("splines "); CHECK(At<Key*>(g_self, 0x74) == g_keys + 3);
}
''')
LIP=MEM+'''struct Phoneme { long Symbol; long A; long B; }; struct Frame { Phoneme* First; Phoneme* Last; Phoneme* End; }; static int g_live, g_blocks;       // how many symbols and phoneme lists there are
extern "C" long* __fastcall CopySymbol(long* self, void*, const long* x) { ++g_live; CHECK(*x != 0); *self = *x; return self; }
extern "C" void __fastcall FreeSymbol(long* self) { --g_live; CHECK(*self != 0); *self = 0; }
static void SetFrame(Frame* f, int k) { int n = k % 3 + 1; f->First = (Phoneme*)malloc(n * 12); f->Last = f->End = f->First + n; for (int i = 0; i < n; ++i) { f->First[i].Symbol = 10 * k + i + 1; f->First[i].A = k; f->First[i].B = ~k; ++g_live; } }
static bool Is(const Frame& f, int k) { int n = k % 3 + 1; if (f.Last - f.First != n) return false; for (int i = 0; i < n; ++i) if (f.First[i].Symbol != 10 * k + i + 1 || f.First[i].A != k || f.First[i].B != ~k) return false; return true; }
'''
LIPE='''extern "C" Frame* __fastcall Assign(Frame* self, void*, const Frame* x)
{
    if (self == x) return self; for (Phoneme* p = self->First; p != self->Last; ++p) FreeSymbol(&p->Symbol); if (self->First) free(self->First); int n = x->Last - x->First; self->First = n ? (Phoneme*)malloc(n * 12) : 0; self->Last = self->End = self->First + n; for (int i = 0; i < n; ++i) { self->First[i] = x->First[i]; ++g_live; } return self;
}
ALT ??0CCharString@@QAE@ABV0@@Z = CopySymbol/0
ALT ??1CCharString@@QAE@XZ = FreeSymbol/0
ALT ??4?$vector@VCLipSyncPhoneme@ = Assign/0
'''
T['006e54d0']=(('CLipSyncFrameData::~CLipSyncFrameData()','Every symbol goes, first to last, then the block; without a block nothing is freed.'),0,LIP+'''
extern "C" void __fastcall Function(Frame* self);
ALT ??1CCharString@@QAE@XZ = FreeSymbol/0
int main()
{
    for (int k = 0; k < 3; ++k) { Frame f; Fresh(); g_live = 0; SetFrame(&f, k); Phoneme* block = f.First; Poison(); Function(&f); CHECK(g_live == 0 && g_frees == 1 && g_freed[0] == block); for (int i = 0; i <= k; ++i) CHECK(block[i].Symbol == 0); }
    Frame e = { 0, 0, 0 }; Fresh(); g_live = 0; Function(&e); CHECK(g_live == 0 && g_frees == 0);
}
''')
T['00a4b020']=(('std::vector<CLipSyncFrameData>::_M_fill_insert','n copies of a frame at every place of vectors of none to four frames, with room and without; the frames behind move up, and no symbol or block is lost or freed twice.'),0,LIP+'''
extern "C" void __fastcall Function(Vec* self, void*, Frame* position, unsigned int n, const Frame* x);
'''+LIPE+'''int main()
{
    for (int have = 0; have < 5; ++have) for (int at = 0; at <= have; ++at) for (int n = 0; n < 5; ++n) for (int room = have; room < 10; ++room) {
        Fresh(); g_live = 0; g_on = 1; static Frame a[10]; memset(a, 0x5B, sizeof a); Frame x; int i; for (i = 0; i < have; ++i) SetFrame(&a[i], i); SetFrame(&x, 7); Vec v = { (char*)a, (char*)(a + have), (char*)(a + room) }; bool grows = room - have < n; int mallocs = g_mallocs; Poison(); Function(&v, 0, a + at, n, &x);
        CHECK(v.Last == v.First + 12 * (have + n)); CHECK((v.First == (char*)a) == !grows); CHECK(v.End == v.First + 12 * (grows ? have + (have > n ? have : n) : room)); Frame* p = (Frame*)v.First; int symbols = 2; CHECK(Is(x, 7)); for (i = 0; i < have + n; ++i) { int k = i < at ? i : i < at + n ? 7 : i - n; CHECK(Is(p[i], k)); symbols += k % 3 + 1; } CHECK(g_live == symbols);
        CHECK(g_mallocs - g_frees == have + n + 1 + (grows ? 0 : 0)); if (n == 0) CHECK(g_mallocs == mallocs); if (!grows) for (i = have + n; i < 10; ++i) CHECK((long)a[i].First == 0x5B5B5B5B); for (i = 1; i < have + n; ++i) CHECK(p[i].First != p[i - 1].First);
    }
}
''')
T['00a4b1d0']=(('std::vector<CLipSyncFrameData>::resize(size_type)','From none to four frames to none to six: frames beyond the new size are released, new ones are empty.'),0,LIP+'''
extern "C" void __fastcall Function(Vec* self, void*, unsigned int size);
'''+LIPE+'''int main()
{
    for (int have = 0; have < 5; ++have) for (int size = 0; size < 7; ++size) for (int room = have; room < 8; ++room) {
        Fresh(); g_live = 0; g_on = 1; static Frame a[8]; memset(a, 0x5B, sizeof a); int i; for (i = 0; i < have; ++i) SetFrame(&a[i], i); Vec v = { (char*)a, (char*)(a + have), (char*)(a + room) }; Poison(); Function(&v, 0, size); CHECK(v.Last == v.First + 12 * size && (v.First == (char*)a) == (size <= room)); Frame* p = (Frame*)v.First; int symbols = 0;
        for (i = 0; i < size; ++i) if (i < have) { CHECK(Is(p[i], i)); symbols += i % 3 + 1; } else CHECK(p[i].First == 0 && p[i].Last == 0 && p[i].End == 0); CHECK(g_live == symbols);
    }
}
''')
T['0070a570']=(('CTCTextureDecal::PeekEngineDecals','Decals over up to three textures in every order: one engine decal per texture, sorted by texture, the blends in the order of the decals; an unchanged object gives its list at once. The tree and the vectors are the test\'s own.'),0,BLENDS+'''struct TNode { bool Color; TNode* Parent; TNode* Left; TNode* Right; long Key; Decal Value; }; struct Tree { TNode* Header; unsigned int Count; };
extern "C" Vec* __fastcall Function(char* self); static TNode* g_treeHeader;
class CEngineTextureDecal; namespace std { template<class A, class B> struct pair; template<class T> struct _Select1st; template<class T> struct less; template<class T> class allocator; template<class T> struct _Nonconst_traits; template<class T, class R> struct _Rb_tree_iterator { void* At; _Rb_tree_iterator(void* at) : At(at) { } };
template<class K, class V, class S, class L, class A> class _Rb_tree { public: template<class Q> _Rb_tree_iterator<V, _Nonconst_traits<V> > find(const Q& key); }; }
typedef std::pair<const long, CEngineTextureDecal> Value; typedef std::_Rb_tree<long, Value, std::_Select1st<Value>, std::less<long>, std::allocator<Value> > StdTree; typedef std::_Rb_tree_iterator<Value, std::_Nonconst_traits<Value> > StdIt;
template<> template<> StdIt StdTree::find<long>(const long& key) { Tree* t = (Tree*)this; TNode* n = t->Header->Parent; while (n && n->Key != key) n = key < n->Key ? n->Left : n->Right; return StdIt(n ? n : t->Header); }
DEF ??$find@J@
'''+COPYL+'''struct Item { long Key; Decal Value; };
extern "C" TNode** __fastcall InsertUnique(Tree* t, void*, TNode** result, const Item* x) { if (!t->Header->Parent) { CHECK(t->Count == 0 && t->Header->Color == false && t->Header->Left == t->Header && t->Header->Right == t->Header); g_treeHeader = t->Header; } TNode* y = t->Header; bool left = true; for (TNode* n = y->Parent; n; ) { y = n; left = x->Key < n->Key; CHECK(x->Key != n->Key); n = left ? n->Left : n->Right; } TNode* z = (TNode*)malloc(sizeof(TNode)); z->Color = true; z->Left = z->Right = 0; z->Parent = y; z->Key = x->Key; z->Value.Texture = x->Value.Texture; z->Value.Id = x->Value.Id; CopyBlends(&z->Value.List, 0, &x->Value.List);
    TNode* h = t->Header; if (y == h) h->Parent = h->Left = h->Right = z; else if (left) { y->Left = z; if (y == h->Left) h->Left = z; } else { y->Right = z; if (y == h->Right) h->Right = z; } ++t->Count; result[0] = z; ((char*)result)[4] = 1; return result; }
extern "C" void __fastcall EraseTree(Tree* t, void*, TNode* n) { while (n) { EraseTree(t, 0, n->Right); TNode* l = n->Left; free(n->Value.List.First); free(n); n = l; } }
extern "C" void __fastcall PushBlend(Blends* v, void*, const Blend* x) { int n = v->Last - v->First; if (v->Last == v->End) { Blend* p = (Blend*)malloc((n + 2) * sizeof(Blend)); if (n) { memcpy(p, v->First, n * sizeof(Blend)); free(v->First); } v->First = p; v->Last = p + n; v->End = p + n + 2; } *v->Last++ = *x; }
extern "C" Decal* __fastcall EraseRange(Vec* v, void*, Decal* first, Decal* last) { CHECK((char*)first == v->First && (char*)last == v->Last); for (Decal* d = first; d != last; ++d) free(d->List.First); v->Last = (char*)first; Log("cleared"); return first; }
static Decal g_storage[8]; static int g_grown;
extern "C" void __fastcall Overflow(Vec* v, void*, Decal* position, const Decal* x, const void* tag, unsigned int n, bool atEnd) { CHECK((char*)position == v->Last && tag != 0 && n == 1 && atEnd); ++g_grown; int have = (v->Last - v->First) / 20; memmove(g_storage, v->First, 20 * have); v->First = (char*)g_storage; v->Last = v->First + 20 * have; v->End = v->Last + 40; Decal* d = (Decal*)v->Last; d->Texture = x->Texture; d->Id = x->Id; CopyBlends(&d->List, 0, &x->List); v->Last += 20; }
ALT ?insert_unique@ = InsertUnique/0
ALT ?_M_erase@ = EraseTree/0
ALT ?push_back@ = PushBlend/0
ALT ?erase@ = EraseRange/0
ALT ?_M_insert_overflow@ = Overflow/0
struct Node { Node* Next; Node* Prev; long EntryId; long Texture; Blend Value; };
int main()
{
    for (int n = 0; n < 6; ++n) { int all = 1, i; for (i = 0; i < n; ++i) all *= 3; for (int code = 0; code < all; ++code) for (int old = 0; old < 2; ++old) {
        char self[0x24]; Node head, d[5]; head.Next = head.Prev = &head; int c = code; for (i = 0; i < n; ++i, c /= 3) { d[i].EntryId = 900 + i; d[i].Texture = 60 - 7 * (c % 3); d[i].Value.Texture = 10 + i; d[i].Value.Type = i; d[i].Value.Diffuse = i * i; d[i].Value.Specular = ~i; d[i].Prev = head.Prev; d[i].Next = &head; head.Prev->Next = &d[i]; head.Prev = &d[i]; }
        Decal first[3]; Fresh(); g_on = 1; for (i = 0; i < old; ++i) { first[i].Texture = 5; first[i].List.First = (Blend*)malloc(16); first[i].List.Last = first[i].List.End = first[i].List.First + 1; } At<Node*>(self, 0xC) = &head; Vec* v = &At<Vec>(self, 0x10); v->First = (char*)first; v->Last = (char*)(first + old); v->End = (char*)(first + 1); At<long>(self, 0x1C) = 3; self[0x20] = 1; g_grown = 0;
        g_treeHeader = 0; Poison(); CHECK(Function(self) == v); EXPECT("cleared "); if (n) CHECK(g_treeHeader && g_freed[g_frees - 1] == g_treeHeader && g_treeHeader->Parent == 0 && g_treeHeader->Left == g_treeHeader && g_treeHeader->Right == g_treeHeader); CHECK(self[0x20] == 0 && At<long>(self, 0x1C) == 3); Decal* p = (Decal*)v->First; int count = 0; for (int t = 46; t <= 60; t += 7) { int k = 0; for (i = 0; i < n; ++i) if (d[i].Texture == t) { CHECK((char*)&p[count] < v->Last && p[count].Texture == t && p[count].Id == 0 && k < p[count].List.Last - p[count].List.First && !memcmp(&p[count].List.First[k], &d[i].Value, sizeof(Blend))); ++k; } if (k) { CHECK(p[count].List.Last - p[count].List.First == k); ++count; } }
        CHECK(v->Last == (char*)(p + count) && g_grown == (count > 1 ? count > 3 ? 2 : 1 : 0)); CHECK(g_mallocs - g_frees == count);
        Fresh(); Poison(); CHECK(Function(self) == v); EXPECT(""); CHECK(v->Last == (char*)(p + count) && g_mallocs + g_frees == 0);
    } }
}
''')
T['0065b854']=(('CTCVillage::AddThingToVillage','Every kind of thing with every switch that counts: which list takes it, guards and limbo, doors and house lights by tavern, day and the hours of the definition, torches by day and night, tasks by the definition.'),0,POISON+'''extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void*, unsigned long, unsigned long, unsigned long); static char* g_thing;          // above 16 MB, so that no byte of its address is 0
static char g_village[0xC0], g_wrong[0x20], g_def[0xE0], g_owner[0x10], g_member[4], g_light[4], g_physics[4], g_world[0x20], g_clock[4]; static void* g_table[64]; static void* g_physicsTable[96]; static void* g_defTable[4]; static void* g_objectTable[64];
extern "C" void __fastcall Function(void* self, void*, void* thing);
struct Smart { void* Table; char* Item; }; struct Entry { long Type; void* Object; }; struct Counted { void* Data; void* Block; }; struct Node { Node* Next; Node* Prev; Smart Item; };
static void* g_current; static unsigned long g_bits, g_property; static bool g_script, g_day, g_between, g_noText; static int g_smart, g_counted; static Entry g_parts[10]; static char g_object[4][0x100]; static unsigned long g_objectBits[4]; static Node g_owned[5]; static const char* g_track = "patrol";
static void Has(char* thing, long type) { At<unsigned long>(thing, 0x20 + type / 32 * 4) |= 1ul << type % 32; }
extern "C" bool __fastcall Test(const unsigned long* bits, void*, unsigned int bit) { return bits[bit >> 5] >> (bit & 31) & 1; }
extern "C" void* __fastcall GetVillage(void* member) { CHECK(member == g_member); return g_current; }
extern "C" void __fastcall SetVillage(void* member, void*, void* village) { CHECK(member == g_member); g_current = village; Log("join"); }
extern "C" Smart* __fastcall MakeSmart(Smart* self, void*, char* item) { CHECK(item == g_thing); ++g_smart; self->Item = item; return self; }
extern "C" void __fastcall FreeSmart(Smart* self) { CHECK(self->Item == g_thing); --g_smart; self->Item = 0; }
extern "C" char* __fastcall Item(const Smart* self) { return self->Item; }
extern "C" void __fastcall PushThing(char* list, void*, const Smart* x) { CHECK(x->Item == g_thing); char b[20]; sprintf(b, "list%x", (int)(list - g_village)); Log(b); }
extern "C" void __fastcall PushTask(char* list, void*, const Counted* x) { CHECK(x->Data == g_owner); char b[20]; sprintf(b, "tasks%x", (int)(list - g_village)); Log(b); }
extern "C" Counted* __fastcall MakeCounted(Counted* self, void*, void* task) { ++g_counted; self->Data = task; return self; }
extern "C" void __fastcall FreeCounted(Counted* self) { CHECK(self->Data == g_owner); --g_counted; }
extern "C" void* __fastcall MakePatrol(void* self, void*, void* thing) { CHECK(thing == g_thing); Log("patrol"); return self; }
extern "C" void* __fastcall MakeCrops(void* self, void*, void* thing) { CHECK(thing == g_thing); Log("crops"); return self; }
static unsigned int g_newSize; void* __cdecl operator new(unsigned int size) { g_newSize = size; return g_owner; }
extern "C" char** __fastcall DefText(void* self, void*, const char** result) { CHECK(self == g_def + 0x34); *result = g_noText ? 0 : g_track; return (char**)result; }
extern "C" int __fastcall SameText(const char* self, void*, const char* x) { return 0x5500 | (int)!strcmp(self, x); }
static int g_texts; extern "C" void __fastcall FreeText(const char** text) { ++g_texts; CHECK(*text == (g_noText ? 0 : g_track)); }
extern "C" unsigned long __fastcall Property(void* self) { CHECK(self == g_thing); return g_property; }
extern "C" int __fastcall HasScript(void* self) { return 0x5500 | (int)g_script; }
extern "C" void __fastcall Limbo(void* self, void*, bool in) { CHECK(self == g_thing && in); Log("limbo"); }
extern "C" void __fastcall Doors(void* self, void*, bool lock, bool now) { CHECK(self == g_thing && lock && !now); CHECK((g_thing[0xD4] & 1) == 1); Log("doors"); }
extern "C" void* __fastcall World(void* self) { CHECK(self == g_village); return g_world; }
extern "C" int __fastcall IsDay(void* clock) { CHECK(clock == g_clock); return 0x5500 | (int)g_day; }
extern "C" int __fastcall Between(void* clock, void*, long from, long to) { CHECK(clock == g_clock && from == 1900 && to == 600 && At<long>(g_def, 4) == 7); return 0x5500 | (int)g_between; }
extern "C" void __fastcall Light(char* light, void*, bool on) { char b[20]; sprintf(b, "%s%d", on ? "on" : "off", (int)(light - g_light)); Log(b); }
static void __fastcall Mesh(void* self) { CHECK(self == g_physics); Log("mesh"); }
static unsigned long __fastcall Bits(void* self) { return self == g_thing ? g_bits : g_objectBits[((char*)self - g_object[0]) / 0x100]; }
class CThing; template<class T> class CIntelligentPointer; template<class T> bool __fastcall IS_THING_ALIVE(const T&); template<> bool __fastcall IS_THING_ALIVE(const CIntelligentPointer<CThing>& p) { return ((const Smart&)p).Table != 0; }
DEF ??$IS_THING_ALIVE@
ALT ?test@?$bitset@ = Test/0
ALT ?GetPVillage@ = GetVillage/0
ALT ?SetPVillage@ = SetVillage/0
ALT ??1CBaseIntelligentPointer@@ = FreeSmart/0
ALT ?GetPItem@ = Item/0
ALT ??BCDefString@@ = DefText/0
ALT ??8?$CBasicString@ = SameText/0
ALT ??1CCharString@@ = FreeText/0
ALT ??0CVillageTaskPatrol@@ = MakePatrol/0
ALT ??0CVillageTaskPickCrops@@ = MakeCrops/0
ALT ?GetProperty@ = Property/0
ALT ?HasScriptThing@ = HasScript/0
ALT ?SetInLimbo@ = Limbo/0
ALT ?LockAllDoors@ = Doors/0
ALT ?PeekWorld@CTCBase@@ = World/0
ALT ?IsDay@ = IsDay/0
ALT ?IsTimeBetween@ = Between/0
ALT ?SetActive@CTCLight@@ = Light/0
'''+''.join('ALT ??0?$CIntelligentPointer@V%s@@@@ = MakeSmart/0\nALT ?push_back@?$list@V?$CIntelligentPointer@V%s@@@@ = PushThing/0\n'%(c,c) for c in('CThing','CThingMarker','CThingTrackNode','CThingObject','CThingBuilding','CThingAICreature'))+''.join('ALT ??0?$CCountedPointer@V%s@@@@ = MakeCounted/0\nALT ?push_back@?$list@V?$CCountedPointer@V%s@@@@ = PushTask/0\nALT ?ReleaseData@?$CCountedPointer@V%s@@@@ = FreeCounted/0\n'%(c,c,c) for c in('CVillageTaskPatrol','CVillageTaskPickCrops'))+'''static long g_tasks[6];
static void Setup(int type, int tasks)                           // tasks: which kinds the definition lists, as bits
{
    memset(g_village, 0, sizeof g_village); memset(g_thing, 0, 0x100); memset(g_def, 0, sizeof g_def); g_current = 0; g_bits = 0; g_property = 0; g_script = false; g_texts = 0; g_thing[0x10] = (char)type; At<void*>(g_thing, 0) = g_table; g_table[0xC0 / 4] = g_objectTable[0xC0 / 4] = (void*)Bits; At<void*>(g_thing, 0x60) = g_physics; At<void*>(g_physics, 0) = g_physicsTable; g_physicsTable[0x174 / 4] = (void*)Mesh;
    int n = 0; g_tasks[n++] = 9; g_tasks[n++] = 8; g_tasks[n++] = 7; g_tasks[n++] = 5; for (int i = 1; i < 3; ++i) if (tasks & i) g_tasks[n++] = i; At<void*>(g_village, 0x94) = g_def; At<void*>(g_def, 0) = g_defTable; At<long>(g_def, 4) = 5; At<long*>(g_def, 0x28) = g_tasks; At<long*>(g_def, 0x2C) = g_tasks + n; At<long>(g_def, 0xCC) = 1900; At<long>(g_def, 0xD0) = 600; At<void*>(g_world, 0x1C) = g_clock;
    Has(g_thing, 35); static const long near[] = { 32, 34, 35, 36, 38, 40 }; for (int k = 0; k < 6; ++k) { g_parts[k].Type = near[k]; g_parts[k].Object = k == 2 ? g_member : g_wrong; } At<Entry*>(g_thing, 0x44) = g_parts; At<Entry*>(g_thing, 0x48) = g_parts + 6;          // entries beside every kind that is looked up
}
static void Add(long type, void* object) { Entry* e = At<Entry*>(g_thing, 0x48)++; for (; e != g_parts && e[-1].Type > type; --e) *e = e[-1]; e->Type = type; e->Object = object; Has(g_thing, type); }          // sorted by kind
static void Run(const char* want) { Poison(); Function(g_village, 0, g_thing); char all[200] = "join "; strcat(all, want); EXPECT(all); CHECK(g_current == g_village && g_smart == 0 && g_counted == 0 && At<long>(g_def, 4) == 5); }
int main()
{
    int i, k; g_thing = (char*)VirtualAlloc((void*)0x7B5B0000, 0x1000, 0x3000, 4); if (!g_thing) g_thing = (char*)VirtualAlloc(0, 0x1000, 0x103000, 4); CHECK((unsigned long)g_thing >> 24); Setup(1, 3); g_current = g_village; Poison(); Function(g_village, 0, g_thing); EXPECT("");
    for (k = 0; k < 32; ++k) { Setup(1, 3); g_property = k & 1 ? 3 : 2; g_village[0xB3] = k >> 1 & 1; g_script = (k & 4) != 0; if (k & 8) Has(g_thing, 31); g_village[0x88] = 6; g_village[0xB2] = 1; bool limbo = (k & 2) && (k & 12) != 12; Run(limbo ? "list2c limbo " : "list2c "); CHECK(At<long>(g_village, 0x88) == (k & 1 ? 7 : 6) && g_thing[0x92] == (limbo ? 0x40 : 0)); }
    for (k = 0; k < 4; ++k) { Setup(11, k); Run("list70 "); Setup(13, k); Run(""); Setup(4, k); Run(""); Setup(4, k); Has(g_thing, 214); Run("list74 "); Setup(6, k); Has(g_thing, 214); Run("list74 "); }
    static char low[0x100]; char* high = g_thing; CHECK((unsigned long)low >> 24 == 0);
    for (int where = 0; where < 2; ++where) for (k = 0; k < 4; ++k) for (i = 0; i < 6; ++i) { g_thing = where ? low : high; Setup(10, k); g_noText = i == 5; static char other[] = "patrol"; g_thing[0xEC] = i != 0; At<const char*>(g_thing, 0xE8) = i == 2 ? other : i == 3 ? "path" : i == 4 ? 0 : g_track; Run(i == 0 || i > 2 || !(k & 1) ? "" : "list48 patrol tasks54 "); CHECK(g_texts == (i != 0)); if (k & 1 && i == 1) CHECK(g_newSize == 0x1C); }
    g_thing = high;
    static const struct { int Bit; const char* List; } kinds[] = { { 24, "list34 " }, { 28, "list38 " }, { 3, "list40 " }, { 14, "list44 " }, { 2, "" }, { 5, "" } };
    for (i = 0; i < 6; ++i) for (int more = i; more < 6; ++more) { Setup(5, 3); g_bits = 1ul << kinds[i].Bit | 1ul << kinds[more].Bit; Run(kinds[i].List); }
    for (k = 0; k < 4; ++k) { Setup(5, k); g_bits = 2 | 1ul << 24; Run(k & 2 ? "list3c crops tasks58 " : "list3c "); if (k & 2) CHECK(g_newSize == 0x18); }
    for (k = 0; k < 24; ++k) { Setup(5, 3); g_bits = k & 16 ? 0x100 : 0x202; g_day = k & 1; if (k & 2) Add(39, g_light); g_thing[0x91] = k & 4 ? 0x5B : 0x5A; Add(k & 8 ? 41 : 30, g_member); Run(!(k & 2) || (k & 4) ? "list30 " : g_day ? "list30 off0 " : "list30 on0 "); }
    for (k = 0; k < 64; ++k) {
        Setup(3, 3); g_day = k & 1; g_between = (k & 2) != 0; g_village[0xB3] = k >> 2 & 1; if (k & 8) Has(g_thing, 171); if (k & 16) Add(33, g_owner); static Entry parts[4][3]; g_owned[4].Next = g_owned; g_owned[4].Prev = g_owned + 3; At<Node*>(g_owner, 0xC) = &g_owned[4]; if (k & 32) g_owned[4].Next = &g_owned[4];
        for (i = 0; i < 4; ++i) { g_owned[i].Next = &g_owned[i + 1]; g_owned[i].Item.Table = i == 1 ? 0 : g_table; char* o = g_object[i]; memset(o, 0, 0x100); g_owned[i].Item.Item = o; At<void*>(o, 0) = g_objectTable; o[0x10] = 5; for (int near = 0; near < 3; ++near) { parts[i][near].Type = 38 + near; parts[i][near].Object = near == 1 ? g_light + i : g_wrong; } At<Entry*>(o, 0x44) = parts[i]; At<Entry*>(o, 0x48) = parts[i] + 3; Has(o, 39); g_objectBits[i] = i == 3 ? 0x200 : 0x100; }
        for (int spoil = 0; spoil < 4; ++spoil) { if (spoil) { At<void*>(g_village, 0x94) = g_def; g_current = 0; g_thing[0xD4] = 0; } if (spoil == 1) g_object[2][0x10] = 4; if (spoil == 2) { g_object[2][0x10] = 5; g_objectBits[2] = 0xFFFFFCFF; } if (spoil == 3) { g_objectBits[2] = 0x100; memset(g_object[2] + 0x20, 0, 36); }
            bool on = k & 8 ? !g_day : g_between; char want[100]; sprintf(want, "list28 mesh %s", k & 4 ? "doors " : ""); if ((k & 48) == 16) for (i = 0; i < 4; ++i) if (i != 1 && !(spoil && i == 2)) sprintf(want + strlen(want), "%s%d ", on ? "on" : "off", i); Run(want); CHECK((g_thing[0xD4] & 1) == (k >> 2 & 1)); }
    }
}
''')
