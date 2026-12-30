GR='''// a skinning group: its bone, then the list of its blends as {first, end, end of the block}
struct SGroup { long Bone; char* First; char* End; char* Cap; };
static SGroup Group(long bone, int blends) { SGroup g; g.Bone = bone; g.First = blends ? (char*)malloc(blends * 8) : 0; g.End = g.Cap = g.First + blends * 8; for (int i = 0; i < blends * 8; ++i) g.First[i] = (char)(bone * 16 + i); return g; }
static bool Same(const SGroup& a, long bone, int blends) { if (a.Bone != bone || a.End - a.First != blends * 8) return false; for (int i = 0; i < blends * 8; ++i) if (a.First[i] != (char)(bone * 16 + i)) return false; return true; }
struct SGroups { SGroup* First; SGroup* End; SGroup* Cap; };
'''
CV={'std::vector::vector':"{ const SGroup* o = (const SGroup*)((const char*)&a0 - 4); SGroup* t = (SGroup*)((char*)this - 4); int n = o->End - o->First; Did('v', n / 8); t->First = n ? (char*)malloc(n) : 0; memcpy(t->First, o->First, n); t->End = t->Cap = t->First + n; }",'operator delete':"{ free(a0); }"}
GV='std::vector<C3DGroup2, std::allocator<C3DGroup2> >'
t('00ae81f0','a list of groups grows: what stands before the place, the copies of the new group, what stood behind it; every group is a copy of its own','''
    for (int at = 0; at < 4; ++at) for (int fill = 1; fill < 5; ++fill) for (int end = 0; end < 2; ++end) {
        if (end && at != 3) continue; SGroups v; v.First = (SGroup*)malloc(48); for (int i = 0; i < 3; ++i) v.First[i] = Group(i + 1, i + 1); v.End = v.Cap = v.First + 3; SGroup n = Group(6, 5); std::__false_type f; (('''+GV+'''*)&v)->_M_insert_overflow((C3DGroup2*)(v.First + at), *(C3DGroup2*)&n, f, fill, end != 0); int calls = 0; while (g_read < g_did) ++calls, ++g_read; CHECK(calls == 3 + fill); g_did = g_read = 0;
        SGroup* r = v.First; CHECK(r != 0 && v.End == r + 3 + fill && v.Cap == r + 3 + (fill > 3 ? fill : 3)); for (int i = 0; i < 3 + fill; ++i) { int w = i < at ? i : i < at + fill ? 3 : i - fill; CHECK(w == 3 ? Same(r[i], 6, 5) : Same(r[i], w + 1, w + 1)); for (int j = 0; j < i; ++j) CHECK(r[j].First != r[i].First); CHECK(r[i].First != n.First); } CHECK(Same(n, 6, 5));
    }
    { SGroups v = { 0, 0, 0 }; SGroup n = Group(6, 5); std::__false_type f; (('''+GV+'''*)&v)->_M_insert_overflow(0, *(C3DGroup2*)&n, f, 1, true); CHECK(v.First != 0 && v.End == v.First + 1 && v.Cap == v.End && Same(v.First[0], 6, 5)); }
''',CV,{'std::__false_type':'long v;'},pre=GR)
t('00ae83d0','a copy of the group stands at the end; a full list moves into a block of twice its size first','''
    SGroups v = { 0, 0, 0 }; int room = 0; for (int i = 0; i < 40; ++i) { SGroup n = Group(i + 1, i % 4); SGroup* was = v.First; bool full = v.End == v.Cap; (('''+GV+'''*)&v)->push_back(*(C3DGroup2*)&n); if (full) room = room ? room * 2 : 1; CHECK(v.End == v.First + i + 1 && v.Cap == v.First + room && (full || v.First == was)); int calls = g_did; g_did = 0; CHECK(calls == (full ? i + 1 : 1)); for (int k = 0; k <= i; ++k) CHECK(Same(v.First[k], k + 1, k % 4)); CHECK(Same(n, i + 1, i % 4) && (i % 4 == 0 || v.First[i].First != n.First)); }
    CHECK(room == 64);
''',CV,pre=GR)
t('00ae8490','a fresh group goes to the end of the list and is destroyed after that: a hundred thousand rounds with 32 KB each would else use up the memory of the process','''
    CArray<C3DGroup2>* list = (CArray<C3DGroup2>*)0x5000; list->push_back(); WAS 'c'); WAS 'p', 0x5000, 77, 1); END; g_empty = true; list->push_back(); WAS 'c'); WAS 'p', 0x5000, 77, 0); END; g_empty = false;
    for (int k = 0; k < 100000 && !g_bad; ++k) { list->push_back(); CHECK(g_calls[1].A[2] == 1); g_did = 0; }
''',{'std::vector::push_back':"{ const long* g = (const long*)&a0; Did('p', (long)this, g[0], g[1] && g[1] == g[2]); }",'C3DGroup2::C3DGroup2':"{ long* g = (long*)this; Did('c'); g[0] = 77; g[1] = g[2] = g[3] = g_empty ? 0 : (long)malloc(32768); }"},{'C3DGroup2':'long v[4];'},bases={'CArray<class C3DGroup2>':'public std::vector<C3DGroup2, std::allocator<C3DGroup2> >'},first=('C3DGroup2','std::vector<class C3DGroup2, class std::allocator<class C3DGroup2>>'),pre='static bool g_empty;\n')
t('00ae3920','the groups whose bone is in the table stay, in their order, with the new number of the bone; the table does not change','''
    // the table: 2 -> 20, 5 -> 0, 7 -> 3; its nodes are {colour, parent, left, right, key, value}
    static long head[4], n[3][6]; static const long key[3] = { 2, 5, 7 }, to[3] = { 20, 0, 3 }; for (int i = 0; i < 3; ++i) { n[i][0] = 1; n[i][1] = (long)(i == 1 ? head : n[1]); n[i][4] = key[i]; n[i][5] = to[i]; } n[1][2] = (long)n[0]; n[1][3] = (long)n[2]; head[1] = (long)n[1]; head[2] = (long)n[0]; head[3] = (long)n[2]; long map[3] = { (long)head, 3, 0 };
    static const long bone[7] = { 1, 2, 5, 6, 7, 2, 8 }; for (int count = 0; count < 8; ++count) { SGroups v = { 0, 0, 0 }; if (count) { v.First = (SGroup*)malloc(count * 16); for (int i = 0; i < count; ++i) v.First[i] = Group(bone[i], i % 3 + 1); v.End = v.Cap = v.First + count; }
        CParticleProgram::RemapBoneIndices(*(std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > >*)map, *(CArray<C3DGroup2>*)&v); int w = 0; for (int i = 0; i < count; ++i) for (int k = 0; k < 3; ++k) if (bone[i] == key[k]) { SGroup& g = v.First[w++]; CHECK(v.First + w <= v.End && g.Bone == to[k]); g.Bone = bone[i]; CHECK(Same(g, bone[i], i % 3 + 1)); } CHECK(v.End - v.First == w && v.Cap - v.First == count && map[1] == 3); }
    CHECK(n[0][5] == 20 && n[1][5] == 0 && n[2][5] == 3);
''',{'operator delete':"{ free(a0); }",'C3DGroup2::SetBoneIndex':"{ *(long*)this = a0; }"},pre=GR)
