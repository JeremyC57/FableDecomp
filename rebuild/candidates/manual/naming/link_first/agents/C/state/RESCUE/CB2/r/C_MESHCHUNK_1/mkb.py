# mkb.py : the behaviour tests of the 17 rows (b/ROW.cpp, gen.py adds the linker lines)
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MESHCHUNK_1/'; ns={}; exec(open(K+'heads.py').read(),ns); X=ns['X']
Q='@CChunkedFileSuperChunk@@'; CF='?$CCountedPointer@VCChunkedFileChunk@@@@'
SF={'c':'?FindFirstSubChunkOfType'+Q+'QBE?BV'+CF+'PBD@Z','n':'?FindFirstSubChunkOfType'+Q+'QAE?AV'+CF+'PBD@Z'}
SN={'c':'?FindNextSubChunkOfType'+Q+'QBE?BV'+CF+'ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z','n':'?FindNextSubChunkOfType'+Q+'QAE?AV'+CF+'ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z'}
SEQ='?FindFirstSequence@C3DAnimFileObjectChunk@@QBE?AV?$CCountedPointer@$$CBVC3DAnimFileSequenceChunk@@@@XZ'
COMMON='''//@K ??3@YAXPAX@Z
// The counted pointer and its block as engine/CCountedPointer.h has them.
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };
struct Chunk;
struct Pointer { Chunk* Data; Block* Info; };
struct Chunk { char Raw[0x50]; const char* Type; Chunk* Child[6]; int Children; Chunk* Parent; Block* Info; bool Alive; int Deaths; };
static Block* g_freed[64]; static int g_frees, g_bad, g_firsts, g_nexts, g_held;     // g_held 1: the tree keeps one reference to every chunk; 0: only the pointers hold them
static void __fastcall Die(void* p) { Chunk* c = static_cast<Chunk*>(p); if (!c->Alive) g_bad = 1; c->Alive = false; ++c->Deaths; }
void operator delete(void* p) { if (!p) return; for (int i = 0; i < g_frees; ++i) if (g_freed[i] == p) g_bad = 1; if (g_frees < 64) g_freed[g_frees++] = static_cast<Block*>(p); else g_bad = 1; }
static void Make(Chunk* c, const char* type, Chunk* parent)
{
    static Block blocks[256]; static int used; if (used == 256) { std::printf("FAIL no block\\n"); std::exit(2); }
    std::memset(c, 0, sizeof *c); c->Type = type; c->Parent = parent; c->Alive = true; c->Info = &blocks[used++]; c->Info->Count = g_held; c->Info->Delete = &Die; c->Info->Data = c;
    if (parent) parent->Child[parent->Children++] = c;
}
static Pointer* Hand(Pointer* to, Chunk* c) { to->Data = c; to->Info = c ? c->Info : 0; if (c) { if (!c->Alive) g_bad = 1; ++c->Info->Count; } return to; }
static bool Back(Chunk* c) { return g_held ? c->Alive && c->Info->Count == 1 : !c->Alive && c->Deaths == 1 && c->Info->Count == 0; }   // every reference that was handed out is given back, once
'''
FIRST='''extern "C" Pointer* __fastcall First(Chunk* parent, int, Pointer* to, const char* type)
{
    ++g_firsts; for (int i = 0; i < parent->Children; ++i) if (!std::strcmp(parent->Child[i]->Type, type)) return Hand(to, parent->Child[i]);
    return Hand(to, 0);
}
'''
NEXT='''extern "C" Pointer* __fastcall Next(Chunk* parent, int, Pointer* to, const Pointer* previous)
{
    ++g_nexts; if (!previous->Data || !previous->Data->Alive || previous->Info != previous->Data->Info || previous->Info->Count < 1) { g_bad = 1; return Hand(to, 0); }
    int i = 0; while (i < parent->Children && parent->Child[i] != previous->Data) ++i;
    for (++i; i < parent->Children; ++i) if (!std::strcmp(parent->Child[i]->Type, previous->Data->Type)) return Hand(to, parent->Child[i]);
    return Hand(to, 0);
}
'''
CK='#define CHECK(x) if (!(x)) { std::printf("%s_TEST FAIL line %%d\\n", __LINE__); return 1; }\n'
END='    std::printf("%s_TEST PASS\\n");\n    return 0;\n}\n'
B={}
def head(a,why,k): return '// Behaviour test for 0x%s, %s. It links the row\'s object.\n%s//@T @Run@%d %s\n'%(a.upper(),X[a][0].split(' -- ')[0],''.join('// %s\n'%l for l in why.split('\n')),k,X[a][1])
for a,t,c in (('00aba980','PRIM','c'),('00abafe0','VERT','c'),('00abb300','TRIS','c'),('00ac0ce0','MMAP','n'),('00ac0e50','MMAP','c'),('00a99110','AOBJ','c')):
    B[a]=head(a,'Of the children only the first of type "%s" is returned, with one reference more; without such a child the pointer is null in both halves.\nThe pointer goes to the place that the caller names, and no reference is left over.'%t,12)+'//@S %s @First@16\n'%SF[c]+COMMON+FIRST+'extern "C" Pointer* __fastcall Run(Chunk* parent, int, Pointer* to);\n'+CK%a+'''
int main()
{
    static const char* const other[] = { "PRIM", "VERT", "TRIS", "MMAP", "AOBJ", "%s ", "%s" };
    for (g_held = 0; g_held < 2; ++g_held) {
        Chunk parent, c[4]; Pointer got; Make(&parent, "ROOT", 0); Make(&c[0], "NONE", &parent); Make(&c[1], "%s", &parent); Make(&c[2], "NONE", &parent); Make(&c[3], "%s", &parent);
        std::memset(&got, 0xCD, sizeof got); g_firsts = 0; CHECK(Run(&parent, 0, &got) == &got);
        CHECK(got.Data == &c[1] && got.Info == c[1].Info && got.Info->Count == 1 + g_held && g_firsts == 1);
        CHECK(!g_bad && !g_frees && c[1].Alive && c[3].Info->Count == g_held);
        for (int i = 0; i < 7; ++i) {
            if (!std::strcmp(other[i], "%s")) continue;
            Chunk alone, d; Make(&alone, "ROOT", 0); Make(&d, other[i], &alone); std::memset(&got, 0xCD, sizeof got);
            CHECK(Run(&alone, 0, &got) == &got && !got.Data && !got.Info && d.Info->Count == g_held);
        }
    }
'''%(t,t[:3],t,t,t)+END%a
for a,t,c in (('00abaa10','PRIM','c'),('00abb390','TRIS','c'),('00ac0d70','MMAP','n'),('00ac0ee0','MMAP','c')):
    B[a]=head(a,'The next child of the type of `previous` is returned, with one reference more, and null after the last one.\n`previous` keeps its reference, and no reference is left over.',16)+'//@S %s @Next@16\n'%SN[c]+COMMON+NEXT+'extern "C" Pointer* __fastcall Run(Chunk* parent, int, Pointer* to, const Pointer* previous);\n'+CK%a+'''
int main()
{
    for (g_held = 0; g_held < 2; ++g_held) {
        Chunk parent, c[5]; Pointer got, last, previous; Make(&parent, "ROOT", 0); Make(&c[0], "%s", &parent); Make(&c[1], "%s", &parent); Make(&c[2], "NONE", &parent); Make(&c[3], "%s", &parent); Make(&c[4], "NONE", &parent);
        Hand(&previous, &c[1]); std::memset(&got, 0xCD, sizeof got); g_nexts = 0; CHECK(Run(&parent, 0, &got, &previous) == &got);
        CHECK(got.Data == &c[3] && got.Info == c[3].Info && got.Info->Count == 1 + g_held && g_nexts == 1);
        CHECK(previous.Data == &c[1] && previous.Info == c[1].Info && previous.Info->Count == 1 + g_held);
        std::memset(&last, 0xCD, sizeof last); CHECK(Run(&parent, 0, &last, &got) == &last && !last.Data && !last.Info);
        CHECK(!g_bad && !g_frees && c[1].Alive && c[3].Alive && got.Info->Count == 1 + g_held && c[0].Info->Count == g_held);
    }
'''%(t,t,t)+END%a
for a,o,z,b in (('00aba360','0x10',32,14),('00aba370','0x2C',6,14)):
    B[a]=head(a,'The count of the %d-byte records between the two pointers at +%s and four bytes behind; an empty list counts 0.'%(z,o),4)+'extern "C" unsigned long __fastcall Run(const void* chunk);\n'+CK%a+'''
int main()
{
    static char chunk[0x40], records[%d * 20];
    static const int from[] = { 0, 3, 0, 5 }, to[] = { 7, 3, 20, 6 };
    for (int i = 0; i < 4; ++i) {
        std::memset(chunk, 0xCD, sizeof chunk); char* p[2] = { records + %d * from[i], records + %d * to[i] }; std::memcpy(chunk + %s, p, sizeof p);
        CHECK(Run(chunk) == static_cast<unsigned long>(to[i] - from[i]));
    }
    std::memset(chunk + %s, 0, 8); CHECK(Run(chunk) == 0);
'''%(z,z,z,o,o)+END%a
B['00abc080']=head('00abc080','Three primitives with 3, 0 and 5 vertices among other children count 8; without a primitive the count is 0.\nEvery reference that the finders hand out is given back, once, whether the tree holds the chunks too or not.',4)+'//@S %s @First@16\n//@S %s @Next@16\n'%(SF['c'],SN['c'])+COMMON+FIRST+NEXT+'extern "C" unsigned long __fastcall Run(const Chunk* mesh);\n'+CK%'00abc080'+'''static void Vertices(Chunk* c, int n) { static char v[32 * 16]; char* p[2] = { v + 32, v + 32 + 32 * n }; std::memcpy(c->Raw + 0x10, p, sizeof p); }

int main()
{
    static const int n[] = { 3, 0, 5 };
    for (g_held = 0; g_held < 2; ++g_held) {
        Chunk mesh, bone[2], prim[3], list[3], other[3]; g_frees = g_firsts = g_nexts = 0; Make(&mesh, "SUBM", 0); Make(&bone[0], "BONE", &mesh);
        for (int i = 0; i < 3; ++i) { Make(&prim[i], "PRIM", &mesh); Make(&other[i], "TRIS", &prim[i]); Make(&list[i], "VERT", &prim[i]); Vertices(&list[i], n[i]); Vertices(&other[i], 9); }
        Make(&bone[1], "BONE", &mesh);
        CHECK(Run(&mesh) == 8 && !g_bad && g_firsts == 4 && g_nexts == 3 && g_frees == (g_held ? 0 : 6));
        for (int i = 0; i < 3; ++i) CHECK(Back(&prim[i]) && Back(&list[i]) && other[i].Alive && other[i].Info->Count == g_held);
        Chunk empty, b; Make(&empty, "SUBM", 0); Make(&b, "BONE", &empty); CHECK(Run(&empty) == 0 && !g_bad);
    }
'''+END%'00abc080'
B['00abc1b0']=head('00abc1b0','Primitives with the triangle lists 2 + 4, none and 1 + 0 + 6 count 13; without a primitive the count is 0.\nEvery reference that the finders hand out is given back, once, whether the tree holds the chunks too or not.\nThe next primitive is asked for while the last pointer of the triangles still stands, so only the order of the finders is free of a trace here.',4)+'//@S %s @First@16\n//@S %s @Next@16\n'%(SF['c'],SN['c'])+COMMON+FIRST+NEXT+'extern "C" unsigned long __fastcall Run(const Chunk* mesh);\n'+CK%'00abc1b0'+'''static void Triangles(Chunk* c, int n) { static char v[6 * 16]; char* p[2] = { v + 6, v + 6 + 6 * n }; std::memcpy(c->Raw + 0x2C, p, sizeof p); }

int main()
{
    static const int n[3][3] = { { 2, 4, -1 }, { -1, -1, -1 }, { 1, 0, 6 } };
    for (g_held = 0; g_held < 2; ++g_held) {
        Chunk mesh, bone, prim[3], list[3][3], other[3]; g_frees = g_firsts = g_nexts = 0; Make(&mesh, "SUBM", 0); Make(&bone, "BONE", &mesh); int lists = 0;
        for (int i = 0; i < 3; ++i) {
            Make(&prim[i], "PRIM", &mesh); Make(&other[i], "VERT", &prim[i]); Triangles(&other[i], 9);
            for (int j = 0; j < 3 && n[i][j] >= 0; ++j, ++lists) { Make(&list[i][j], "TRIS", &prim[i]); Triangles(&list[i][j], n[i][j]); }
        }
        CHECK(Run(&mesh) == 13 && !g_bad && g_firsts == 4 && g_nexts == 3 + lists && g_frees == (g_held ? 0 : 3 + lists));
        for (int i = 0; i < 3; ++i) { CHECK(Back(&prim[i]) && other[i].Alive && other[i].Info->Count == g_held); for (int j = 0; j < 3 && n[i][j] >= 0; ++j) CHECK(Back(&list[i][j])); }
        Chunk empty, b; Make(&empty, "SUBM", 0); Make(&b, "BONE", &empty); CHECK(Run(&empty) == 0 && !g_bad);
    }
'''+END%'00abc1b0'
for a,c in (('00ac1020','n'),('00ac1160','c')):
    B[a]=head(a,'Of the maps with the types 0, 2, 1 and 2 the first one of the type asked for is returned, with one reference more; for type 3 the pointer is null.\nThe maps in front are given back, and those behind are not looked at.',16)+'//@S %s @First@16\n//@S %s @Next@16\n'%(SF[c],SN[c])+COMMON+FIRST+NEXT+'extern "C" Pointer* __fastcall Run(Chunk* material, int, Pointer* to, int type);\n'+CK%a+'''
int main()
{
    static const int type[] = { 0, 2, 1, 2 }, at[] = { 0, 2, 1, 4 };
    for (g_held = 0; g_held < 2; ++g_held) for (int want = 0; want < 4; ++want) {
        Chunk material, other, map[4]; Pointer got; g_frees = g_firsts = g_nexts = 0; Make(&material, "MTRL", 0); Make(&other, "NONE", &material); std::memcpy(other.Raw + 0x2C, &want, 4);
        for (int i = 0; i < 4; ++i) { Make(&map[i], "MMAP", &material); std::memcpy(map[i].Raw + 0x2C, &type[i], 4); }
        std::memset(&got, 0xCD, sizeof got); CHECK(Run(&material, 0, &got, want) == &got && !g_bad);
        int k = at[want]; CHECK(g_firsts == 1 && g_nexts == k && g_frees == (g_held ? 0 : k));
        CHECK(k < 4 ? got.Data == &map[k] && got.Info == map[k].Info && got.Info->Count == 1 + g_held && map[k].Alive : !got.Data && !got.Info);
        for (int i = 0; i < 4; ++i) CHECK(i < k ? Back(&map[i]) : i == k || (map[i].Alive && map[i].Info->Count == g_held));
        CHECK(other.Alive && other.Info->Count == g_held);
    }
    for (g_held = 0; g_held < 2; ++g_held) { Chunk empty; Pointer got; Make(&empty, "MTRL", 0); std::memset(&got, 0xCD, sizeof got); CHECK(Run(&empty, 0, &got, 0) == &got && !got.Data && !got.Info && !g_bad); }
'''+END%a
B['00a99610']=head('00a99610','The first sequence of the first object counts: 31 matrices at 30 samples per second last 1 second, one matrix lasts 0, none gives -1 / samples.\nBoth pointers are given back, once.',4)+'//@S %s @First@16\n//@S %s @Sequence@12\n'%(SF['c'],SEQ)+COMMON+FIRST+'extern "C" Pointer* __fastcall Sequence(Chunk* object, int, Pointer* to) { ++g_nexts; return First(object, 0, to, "ASEQ"); }\nextern "C" float __fastcall Run(const Chunk* root);\n'+CK%'00a99610'+'''
int main()
{
    static const int n[] = { 31, 1, 0, 16 }; static const float rate[] = { 30.0f, 15.0f, 4.0f, 2.0f }, length[] = { 1.0f, 0.0f, -0.25f, 7.5f };
    static char matrices[48 * 40];
    for (g_held = 0; g_held < 2; ++g_held) for (int i = 0; i < 4; ++i) {
        Chunk root, other, object[2], mask, sequence[2]; g_frees = g_firsts = g_nexts = 0;
        Make(&root, "ANRT", 0); Make(&other, "NONE", &root); Make(&object[0], "AOBJ", &root); Make(&object[1], "AOBJ", &root); Make(&mask, "NONE", &object[0]); Make(&sequence[0], "ASEQ", &object[0]); Make(&sequence[1], "ASEQ", &object[0]);
        for (int k = 0; k < 2; ++k) { char* p[2] = { matrices, matrices + 48 * (n[i] + 3 * k) }; std::memcpy(sequence[k].Raw + 0x40, p, sizeof p); std::memcpy(sequence[k].Raw + 0x38, &rate[i], 4); }
        CHECK(Run(&root) == length[i]);
        CHECK(!g_bad && g_firsts == 2 && g_nexts == 1 && g_frees == (g_held ? 0 : 2) && Back(&object[0]) && Back(&sequence[0]));
        CHECK(object[1].Alive && object[1].Info->Count == g_held && sequence[1].Alive && sequence[1].Info->Count == g_held);
    }
'''+END%'00a99610'
for a,t in B.items(): open(K+'b/%s.cpp'%a,'w').write(t)
print(len(B),sorted(set(X)-set(B)))
