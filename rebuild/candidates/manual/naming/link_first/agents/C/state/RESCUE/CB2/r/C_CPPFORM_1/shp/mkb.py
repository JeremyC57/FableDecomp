# shp/mkb.py : b/ of the seven rows of tc_geometric_shapes.cpp
import re,glob
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CPPFORM_1/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/rebuild/tests/00/76/'
leaf=lambda a:re.search(r'^// Leaf: (\S+)',open(K+'e/%s.cpp'%a,encoding='latin-1').read(),re.M)[1]
KEEP='//@K __purecall _malloc _free ??2@YAPAXI@Z\n'
# two tests that link the row already: only the linker lines change, because the object holds more now
for a in ('00760020','00760190'):
    t=open(glob.glob(W+'*_%s_test.cpp'%a)[0],encoding='latin-1').read(); at=[]
    def f(m):
        n,s=m[1],m[2]
        if s=='_Unexpected': return ''
        at.append('//@T %s %s'%(n,s) if n[0]!='?' else '//@S %s %s'%(n,s)); return ''
    t=re.sub(r'(?m)^#pragma comment\(linker, "/alternatename:([^=]+)=([^"]+)"\)\n',f,t)
    t=t.replace('extern "C" void Unexpected() { std::printf("FAIL unexpected call\\n"); std::exit(2); }\n','').replace('void operator delete(void*) { Unexpected(); }\n','').replace('#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n\n','').replace('#include <stdio.h>\n','')
    i=re.search(r'(?m)^(?!//)',t).start(); D='extern const float DELTA_NOTIONAL_ZERO'
    k=KEEP.rstrip('\n')+(' ?DELTA_NOTIONAL_ZERO@@3MB' if D in t else '')+'\n'
    t=t[:i]+'\n'.join(at)+'\n'+k+t[i:].lstrip('\n'); open(K+'b/%s.cpp'%a,'w').write(t.replace('\n\n\n','\n\n'))
MEM='''// Every block of the program: nothing is reused, so a second free shows.
static char g_heap[1 << 20]; static size_t g_used; static void* g_block[8192]; static char g_state[8192]; static int g_blocks, g_bad;
static void* Take(size_t size, char kind) { if (g_blocks == 8192 || g_used + size > sizeof g_heap) { std::printf("FAIL no memory\\n"); std::exit(2); } void* p = g_heap + g_used; g_used += (size + 7) & ~7; std::memset(p, 0xCD, size); g_state[g_blocks] = kind; g_block[g_blocks++] = p; return p; }
static void Give(void* p, char kind) { if (!p) return; for (int i = g_blocks; i-- > 0;) if (g_block[i] == p) { if (g_state[i] != kind) g_bad = 1; g_state[i] = 0; return; } g_bad = 1; }
static int Live(char kind) { int n = 0; for (int i = 0; i < g_blocks; ++i) n += g_state[i] == kind; return n; }
static void Fresh() { static size_t floor = g_used; g_blocks = g_bad = 0; g_used = floor; }      // what the C library took before main stays
'''
MF='''#pragma comment(linker, "/alternatename:_RowMalloc=_malloc")
'''
GEO='''struct V3 { float X, Y, Z; };
struct V2 { float X, Y; };
struct Line { V2 P1, P2; };
struct Shape { V3 *First, *Last, *End; };                              // vector<C3DVector>
struct Shapes { Shape *First, *Last, *End; };                          // vector<vector<C3DVector> >
struct Fits { const V3 *A, *B; V3 Up; };                               // CIsPointFinalLinkInTriangleWithMatchingCirculation
extern const float DELTA_NOTIONAL_ZERO = 1e-4f;
static unsigned long g_seed; static int Draw(int n) { g_seed = g_seed * 1664525 + 1013904223; return (int)((g_seed >> 8) % n); }

// The two functions outside the file answer by a fixed rule of the round; the model asks the same rule.
static int g_fitRule, g_crossRule, g_asked;
static bool FitRule(const V3& a, const V3& b, const V3& p, float up) { return g_fitRule && ((int)(a.X * 7 + b.Y * 5 + p.X * 3 + p.Y * 11 + p.Z + (up > 0 ? 1 : 2)) & 255) % 7 < g_fitRule; }
static bool CrossRule(const Line& edge, const Line& line) { return g_crossRule && ((int)(edge.P1.X * 3 + edge.P1.Y * 5 + edge.P2.X * 7 + edge.P2.Y + line.P1.X * 11 + line.P2.Y * 13) & 255) % 7 < g_crossRule; }
extern "C" bool __fastcall IsFit(const Fits* self, int, const V3* point) { ++g_asked; if (self->Up.X != 0 || self->Up.Y != 0 || (self->Up.Z != 1 && self->Up.Z != -1)) g_bad = 1; return FitRule(*self->A, *self->B, *point, self->Up.Z); }
extern "C" bool __fastcall Crosses(const Line* self, int, const Line* other, V2* out, float tolerance) { ++g_asked; if (tolerance != DELTA_NOTIONAL_ZERO || !out) g_bad = 1; return CrossRule(*self, *other); }

// The model: shapes as plain arrays
struct Poly { int Size; V3 At[12]; };
static int g_modelAsked;
static bool Near(V2 a, V2 b) { return (a.X - b.X) * (a.X - b.X) + (a.Y - b.Y) * (a.Y - b.Y) < DELTA_NOTIONAL_ZERO; }
static bool Blocked(const V3& from, const V3& to, const Poly& p)
{
    Line line = { { from.X, from.Y }, { to.X, to.Y } }; int count = 0;
    for (int i = 0; i < p.Size; ++i) {
        const V3 &s = p.At[i], &e = p.At[(i + 1) % p.Size]; Line edge = { { s.X, s.Y }, { e.X, e.Y } };
        if ((Near(edge.P1, line.P1) && Near(edge.P2, line.P2)) || (Near(edge.P1, line.P2) && Near(edge.P2, line.P1))) ++count;
        else { ++g_modelAsked; count += CrossRule(edge, line); }
    }
    return count > 4;
}
static bool Filled(const V3* t, const Poly& p, int turn)
{
    int inside = 0;
    for (int i = 0; i < p.Size; ++i) {
        int sides = 0;
        for (int k = 0; k < 3; ++k) { const V3 &s = t[k], &e = t[(k + 1) % 3]; float d = (e.Y - s.Y) * (p.At[i].X - s.X) - (e.X - s.X) * (p.At[i].Y - s.Y); sides += (turn ? -d : d) > -DELTA_NOTIONAL_ZERO; }
        inside += sides == 3;
    }
    return inside > 3;
}
static int g_convexCount, g_openCount; static Poly g_convex[256], g_open[256];      // what the function has to add to the two lists
static void Cut(const Poly& p, int& turn)
{
    int found = -1;
    for (int from = 2; found < 0; ++from) {
        int i = from; for (; i < p.Size; ++i) { ++g_modelAsked; if (FitRule(p.At[0], p.At[1], p.At[i], turn ? -1.0f : 1.0f)) break; }
        if (i >= p.Size) break;
        V3 t[3] = { p.At[0], p.At[1], p.At[i] };
        if (!Blocked(t[0], t[2], p) && !Blocked(t[1], t[2], p) && !Filled(t, p, turn)) found = i;
    }
    if (found < 0) { if (turn == 0) { turn = 1; g_open[g_openCount++] = p; } return; }
    Poly& c = g_convex[g_convexCount++]; c.Size = 3; c.At[0] = p.At[0]; c.At[1] = p.At[1]; c.At[2] = p.At[found];
    Poly q; int k; q.Size = 0; q.At[q.Size++] = p.At[0]; for (k = found; k < p.Size; ++k) q.At[q.Size++] = p.At[k];
    if (q.Size > 2) g_open[g_openCount++] = q;
    q.Size = 0; for (k = 1; k <= found; ++k) q.At[q.Size++] = p.At[k];
    if (q.Size > 2) g_open[g_openCount++] = q;
}
static bool Same(const Shape& s, const Poly& p) { return s.Last - s.First == p.Size && !std::memcmp(s.First, p.At, p.Size * sizeof(V3)); }
static void Random(Poly& p, int size) { p.Size = size; for (int i = 0; i < size; ++i) { p.At[i].X = (float)Draw(9); p.At[i].Y = (float)Draw(9); p.At[i].Z = (float)Draw(3); } }
'''
CK='#define CHECK(x) if (!(x)) { std::printf("@A_TEST FAIL line %d\\n", __LINE__); return 1; }\n'
MEMDEF='''extern "C" void* __cdecl malloc(size_t size) { return Take(size, 1); }
extern "C" void __cdecl free(void* p) { Give(p, 1); }
void* operator new(size_t size) { return Take(size, 2); }
void operator delete(void* p) { Give(p, 2); }
'''
S2='//@S ??RCIsPointFinalLinkInTriangleWithMatchingCirculation@NShape@@QBE_NABVC3DVector@@@Z @IsFit@12\n//@S ?IntersectsWith@C2DLineF@@QBE_NABV1@AAVC2DVector@@M@Z @Crosses@20\n'
def w(a,head,at,body): open(K+'b/%s.cpp'%a,'w').write((head+at+KEEP.rstrip('\n')+(' ?DELTA_NOTIONAL_ZERO@@3MB' if 'DELTA_NOTIONAL_ZERO' in body else '')+(' ??3@YAXPAX@Z' if 'operator delete' in body else '')+'\n'+body).replace('@A_TEST',a+'_TEST'))
w('00763060','''// Behaviour test for 0x00763060, NShape::FractureShape(test_shape, circ, convex_shapes, concave_shapes). It links the row's object.
// 6000 drawn shapes of 3 to 9 points. A model with plain arrays says which triangle is cut off, what is left on both sides, how often the two functions outside the file are asked,
// and when the turn changes. The shape stays as it is, and all memory but that of the two lists is given back.
''','//@T @Fracture@16 %s\n'%leaf('00763060')+S2,MEM+GEO+MEMDEF+'extern "C" void __fastcall Fracture(const Shape* shape, int* turn, Shapes* convex, Shapes* open);\n'+CK+'''
int main()
{
    int cut = 0, turned = 0, left = 0, blocked = 0;
    g_seed = 7;
    for (int round = 0; round < 6000; ++round) {
        Poly p, before; Random(p, 3 + Draw(7)); before = p; g_fitRule = Draw(6); g_crossRule = Draw(3) ? 0 : 1 + Draw(6);
        Shape shape = { p.At, p.At + p.Size, p.At + p.Size }; Shapes convex = { 0, 0, 0 }, open = { 0, 0, 0 }; int turn = Draw(2), wanted = turn, start = turn;
        g_convexCount = g_openCount = g_modelAsked = g_asked = 0; Cut(p, wanted); Fresh();
        Fracture(&shape, &turn, &convex, &open);
        CHECK(turn == wanted && g_asked == g_modelAsked && !g_bad && Live(2) == 0 && !std::memcmp(&p, &before, sizeof p));
        CHECK(convex.Last - convex.First == g_convexCount && open.Last - open.First == g_openCount);
        int i; for (i = 0; i < g_convexCount; ++i) CHECK(Same(convex.First[i], g_convex[i]));
        for (i = 0; i < g_openCount; ++i) CHECK(Same(open.First[i], g_open[i]));
        CHECK(Live(1) == (convex.First != 0) + (open.First != 0) + g_convexCount + g_openCount);
        cut += g_convexCount; turned += turn != start; left += g_openCount == 2; blocked += g_convexCount == 0 && g_modelAsked > p.Size;
    }
    CHECK(cut > 500 && turned > 500 && left > 100 && blocked > 100);
    std::printf("@A_TEST PASS\\n");
    return 0;
}
''')
w('007634e0','''// Behaviour test for 0x007634E0, NShape::CBasicShape::UpdateSubdivisions(). It links the row's object.
// 1500 drawn shapes of 3 to 9 points. The triangles of before are released, once each; one that somebody else holds stays. The shape is cut until nothing is left, the turn goes on from one
// piece to the next, and for each triangle there is a new object with one owner, in the order in which they were cut off. A model with plain arrays says which. All other memory is given back.
''','//@T @Update@4 %s\n//@S ?GetUpDirection@CSubdivisionTriangle@NShape@@AAEXXZ @GetUpDirection@4\n'%leaf('007634e0')+S2,MEM+GEO+MEMDEF+'''struct Triangle { const void* Table; void* Owner; Shape Points, Selected; V3 Up; };       // 44 bytes
struct Info { unsigned long Count; void (__fastcall* Delete)(void*); void* Data; };                // the count block of a CCountedPointer
struct Pointer { Triangle* To; Info* Block; };
struct Basic { const void* Table; void* Owner; Shape Points, Selected; Pointer *First, *Last, *End; };
extern "C" void __fastcall Update(Basic* shape);
static int g_ups, g_deletes;
extern "C" void __fastcall GetUpDirection(Triangle* t) { if (t->Selected.First || t->Points.Last - t->Points.First != 3) g_bad = 1; ++g_ups; t->Up.X = 1; t->Up.Y = 2; t->Up.Z = 3; }
static void __fastcall DeleteOld(void* data) { Triangle* t = static_cast<Triangle*>(data); if (t->Owner != &g_deletes) g_bad = 1; t->Owner = 0; ++g_deletes; }
'''+CK+'''
int main()
{
    int most = 0, turns = 0;
    g_seed = 11;
    for (int round = 0; round < 1500; ++round) {
        Poly p, before; Random(p, 3 + Draw(7)); before = p; g_fitRule = 1 + Draw(6); g_crossRule = Draw(3) ? 0 : 1 + Draw(6);
        int owner, turn = 0, i, old = Draw(4), held = old ? Draw(old + 1) : 0;
        g_convexCount = g_openCount = g_modelAsked = g_asked = 0; g_open[g_openCount++] = p;
        while (g_openCount) { Poly first = g_open[0]; for (i = 1; i < g_openCount; ++i) g_open[i - 1] = g_open[i]; --g_openCount; Cut(first, turn); }
        Fresh(); g_ups = g_deletes = 0;
        Triangle olds[3]; Info* blocks[3]; Basic shape; std::memset(&shape, 0, sizeof shape); shape.Table = &shape; shape.Owner = &owner; shape.Points.First = p.At; shape.Points.Last = shape.Points.End = p.At + p.Size;
        if (old) { shape.First = static_cast<Pointer*>(malloc(old * sizeof(Pointer))); shape.Last = shape.End = shape.First + old; }
        for (i = 0; i < old; ++i) { olds[i].Owner = &g_deletes; blocks[i] = static_cast<Info*>(operator new(sizeof(Info))); blocks[i]->Count = i == held ? 2 : 1; blocks[i]->Delete = DeleteOld; blocks[i]->Data = &olds[i]; shape.First[i].To = &olds[i]; shape.First[i].Block = blocks[i]; }
        Update(&shape);
        int kept = held < old ? 1 : 0, made = shape.Last - shape.First;
        CHECK(made == g_convexCount && g_ups == made && g_asked == g_modelAsked && !g_bad && !std::memcmp(&p, &before, sizeof p));
        CHECK(g_deletes == old - kept && (!kept || (blocks[held]->Count == 1 && olds[held].Owner == &g_deletes)));
        CHECK(shape.Table == &shape && shape.Owner == &owner && shape.Points.First == p.At && shape.Points.Last == p.At + p.Size && !shape.Selected.First);
        for (i = 0; i < made; ++i) {
            const Triangle* t = shape.First[i].To;
            CHECK(shape.First[i].Block->Count == 1 && shape.First[i].Block->Data == t && t->Owner == &owner && Same(t->Points, g_convex[i]) && !t->Selected.First && !t->Selected.Last && t->Up.X == 1 && t->Up.Z == 3);
            for (int k = 0; k < i; ++k) CHECK(shape.First[k].To != t);
        }
        CHECK(Live(1) == (shape.First != 0) + made && Live(2) == made * 2 + kept);
        if (made > most) most = made; turns += turn;
    }
    CHECK(most > 3 && turns > 100);
    std::printf("@A_TEST PASS\\n");
    return 0;
}
''')
OBJ=MEM+MEMDEF+'''struct Vector { void *First, *Last, *End; };
struct Triangle { const void* Table; void* Owner; Vector Points, Selected; float Up[3]; };
'''
for a,n,decl,what,run,left in (('00761bd0','NShape::CSubdivisionTriangle::~CSubdivisionTriangle()','extern "C" void __fastcall Run(Triangle* t);','The object itself stays.','Run(t);','1'),
    ('00765370','the scalar deleting destructor of NShape::CSubdivisionTriangle','extern "C" Triangle* __fastcall Run(Triangle* t, int, unsigned int flags);','With flag 1 the object is deleted too, without it the object stays; the object is returned.','CHECK(Run(t, 0, flag) == t);','1 - flag')):
    w(a,'// Behaviour test for 0x%s, %s. It links the row\'s object.\n// The blocks of the selected points and of the points are freed, once each, and an empty list frees nothing. %s\n'%(a.upper(),n,what),'//@T @Run@%d %s\n'%(4 if a=='00761bd0' else 12,leaf(a)),OBJ+decl+'\n'+CK+'''
int main()
{
    for (int points = 0; points < 2; ++points) for (int selected = 0; selected < 2; ++selected)%s {
        Fresh(); Triangle* t = static_cast<Triangle*>(operator new(sizeof(Triangle))); int owner; t->Owner = &owner; void* other = malloc(12);
        t->Points.First = points ? malloc(36) : 0; t->Selected.First = selected ? malloc(8) : 0; t->Points.Last = t->Points.End = t->Points.First; t->Selected.Last = t->Selected.End = t->Selected.First;
        %s
        CHECK(!g_bad && Live(1) == 1 && g_state[1] == 1 && Live(2) == %s);
    }
    std::printf("@A_TEST PASS\\n");
    return 0;
}
'''%('' if a=='00761bd0' else ' for (int flag = 0; flag < 2; ++flag)',run,left))

w('00761b90','// Behaviour test for 0x00761B90, NShape::CSubdivisionTriangle::CSubdivisionTriangle(owner, points). It links the row\'s object.\n// The owner is noted, the points are copied to a block of their own, the selected points are empty; then the up direction is worked out once, on the finished object.\n','//@T @Construct@16 %s\n//@T _TriangleTable ??_7CSubdivisionTriangle@NShape@@6B@\n//@S ?GetUpDirection@CSubdivisionTriangle@NShape@@AAEXXZ @GetUpDirection@4\n'%leaf('00761b90'),OBJ+"""extern "C" Triangle* __fastcall Construct(Triangle* triangle, int, void* owner, const Vector* points);
extern "C" const void* const TriangleTable[];
static Triangle* g_triangle; static const Vector* g_points; static int g_owner, g_size, g_ups;
static bool Finished() // all but the up direction
{
    const Triangle& t = *g_triangle; const Vector &to = t.Points, &from = *g_points;
    if (t.Table != TriangleTable || t.Owner != &g_owner || t.Selected.First || t.Selected.Last || t.Selected.End) return false;
    if (static_cast<char*>(to.Last) - static_cast<char*>(to.First) != g_size || (g_size && (to.First == from.First || std::memcmp(to.First, from.First, g_size)))) return false;
    return Live(1) == (to.First != 0) && Live(2) == 0 && !g_bad;
}
extern "C" void __fastcall GetUpDirection(Triangle* t) { if (t != g_triangle || !Finished()) g_bad = 1; ++g_ups; t->Up[0] = 1.0f; t->Up[1] = 2.0f; t->Up[2] = 3.0f; }
"""+CK+"""
int main()
{
    float points[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 }, before[12]; std::memcpy(before, points, sizeof before);
    for (int n = 0; n < 5; ++n) {
        unsigned long memory[13]; std::memset(memory, 0xCD, sizeof memory); Triangle* t = reinterpret_cast<Triangle*>(memory + 1);
        Vector from = { points, points + 3 * n, points + 12 }, same = from; Fresh(); g_triangle = t; g_points = &from; g_size = 12 * n; g_ups = 0;
        CHECK(Construct(t, 0, &g_owner, &from) == t && g_ups == 1 && Finished());
        CHECK(t->Up[0] == 1.0f && t->Up[1] == 2.0f && t->Up[2] == 3.0f && memory[0] == 0xCDCDCDCD && memory[12] == 0xCDCDCDCD);
        CHECK(!std::memcmp(points, before, sizeof points) && !std::memcmp(&from, &same, sizeof from));
    }
    std::printf("@A_TEST PASS\\n");
    return 0;
}
""")
