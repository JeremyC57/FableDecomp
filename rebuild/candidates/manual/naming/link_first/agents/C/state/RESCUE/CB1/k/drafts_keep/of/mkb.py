# mkb.py : the behaviour tests of the 12 rows (b/ROW.cpp, gen.py adds the linker lines)
import subprocess
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/of/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/'
CK='#define CHECK(x) if (!(x)) { std::printf("%s_TEST FAIL line %%d\\n", __LINE__); return 1; }\n'
END='    std::printf("%s_TEST PASS\\n");\n    return 0;\n}\n'
B={}
def head(a,n,why,k,s): return '// Behaviour test for 0x%s, %s. It links the row\'s object.\n%s//@T @Run@%d %s\n'%(a.upper(),n,''.join('// %s\n'%l for l in why.split('\n')),k,s)
SZ='static const unsigned long g_sizes[16] = { 4, 8, 12, 16, 4, 4, 8, 4, 2, 4, 6, 8, 4, 4, 0, 0 };      // jump table of 0x00AB3740: types 0 to 13, everything above counts 0\n'
B['00ab37b0']=head('00ab37b0','CVertexStreamFormat::CalculateVertexSize() const','The sum of the sizes of all elements: element list at +4, eight bytes each, the type second. An empty list counts 0.\nEvery type counts at every place of the list; the format and the list are not written.',4,'?CalculateVertexSize@CVertexStreamFormat@@QBEKXZ')+SZ+'''struct Element { unsigned long Register; unsigned long DataType; };
struct Format { void* VTable; Element* Start; Element* Finish; Element* End; };
extern "C" unsigned long __fastcall Run(const Format* format);
'''+CK%'00ab37b0'+'''
int main()
{
    Element e[40], kept[40];
    for (int seed = 0; seed < 16; ++seed) for (int from = 0; from < 3; ++from) for (int n = 0; n <= 33; ++n) {
        for (int i = 0; i < 40; ++i) { e[i].Register = 0x01010101ul * (i + seed); e[i].DataType = (seed + i * 7) % 16; }
        std::memcpy(kept, e, sizeof e); Format f = { 0, e + from, e + from + n, e + 40 }, g = f;
        unsigned long sum = 0; for (int k = 0; k < n; ++k) sum += g_sizes[(seed + (from + k) * 7) % 16];
        CHECK(Run(&f) == sum); CHECK(!std::memcmp(&f, &g, sizeof f) && !std::memcmp(kept, e, sizeof e));
    }
    Format none = { 0, 0, 0, 0 }; CHECK(Run(&none) == 0);
'''+END%'00ab37b0'
B['00ab3740']=head('00ab3740','CVertexStreamFormat::GetDataTypeSize(type)','Bytes of one element of each type; a value outside 0 to 13 gives 0.',4,'?GetDataTypeSize@CVertexStreamFormat@@SIKW4EVertexStreamDataType@@@Z')+SZ+'extern "C" unsigned long __fastcall Run(unsigned long type);\n'+CK%'00ab3740'+'''
int main()
{
    for (unsigned long t = 0; t < 1000; ++t) CHECK(Run(t) == (t < 16 ? g_sizes[t] : 0));
    CHECK(Run(0x7ffffffful) == 0); CHECK(Run(0x80000000ul) == 0); CHECK(Run(0xfffffffful) == 0);
'''+END%'00ab3740'
B['00ab3870']=head('00ab3870','CVertexShaderInput::GenerateD3DDeclaration()','One 8-byte entry per element of every stream {stream number, running byte offset, type from D3DTypes, 0, TEXCOORD, register}, then the end entry\n{ 0xFF, 0, UNUSED, 0, 0, 0 }; the list has one entry per stream more than elements, and those behind the end entry are zero or as they were.\nThe offset runs on from stream to stream. A type without a D3D type empties the list.',4,'?GenerateD3DDeclaration@CVertexShaderInput@@AAEXXZ')+'''//@S ?_M_fill_insert@?$vector@U_D3DVERTEXELEMENT9@@V?$allocator@U_D3DVERTEXELEMENT9@@@std@@@std@@QAEXPAU_D3DVERTEXELEMENT9@@IABU3@@Z @Fill@20
//@S ?D3DTypes@CVertexShaderInput@@0QBJB _g_types
'''+SZ+'''struct Element { unsigned long Register; unsigned long DataType; };
struct Stream { unsigned long StreamIndex; void* VTable; Element* Start; Element* Finish; Element* End; };
struct Entry { unsigned short Stream, Offset; unsigned char Type, Method, Usage, UsageIndex; };
struct Input { void* VTable; Stream* Start; Stream* Finish; Stream* End; Entry* First; Entry* Last; Entry* Limit; };
extern "C" { extern const long g_types[14]; const long g_types[14] = { 0, 1, 2, 3, 4, 6, 7, 6, -1, -1, -1, -1, -1, -1 }; }      // .rdata 0x0129E9CC
static Entry g_entries[64]; static int g_fills;
extern "C" void __fastcall Fill(Entry** list, int, Entry* at, unsigned int n, const Entry* value)      // the new entries behind the old ones
{
    ++g_fills; if (at != list[1]) { std::printf("FAIL place\\n"); std::exit(2); }
    int old = static_cast<int>(list[1] - list[0]); for (int i = 0; i < old; ++i) g_entries[i] = list[0][i];
    Entry v = *value; for (unsigned int k = 0; k < n; ++k) g_entries[old + k] = v;
    list[0] = g_entries; list[1] = list[2] = g_entries + old + n;
}
extern "C" void __fastcall Run(Input* input);
'''+CK%'00ab3870'+'''
int main()
{
    static const int count[3] = { 3, 0, 2 }; static const unsigned char end[8] = { 0xff, 0, 0, 0, 17, 0, 0, 0 }, zero[8] = { 0 };      // nine streams, 15 elements, so 24 entries; two more streams stand behind the end of the list
    for (int before = 0; before <= 30; before += before ? 25 : 5) for (int seed = 0; seed < 8; ++seed) {      // none, 5 and 30 entries of before
        Element e[12][4]; Stream s[11]; Entry old[40]; std::memset(old, 0x77, sizeof old); std::memset(s, 0x11, sizeof s);
        for (int i = 0; i < 11; ++i) { for (int k = 0; k < 3; ++k) { e[i][k].Register = 5 + i * 3 + k; e[i][k].DataType = (seed + i * 3 + k) % 8; } s[i].StreamIndex = 40 + i; s[i].VTable = 0; s[i].Start = e[i]; s[i].Finish = e[i] + count[i % 3]; s[i].End = e[i + 1]; }
        Input in = { 0, s, s + 9, s + 11, before ? old : 0, before ? old + before : 0, before ? old + 35 : 0 }; g_fills = 0;
        Run(&in); CHECK(in.Last - in.First == 24 && g_fills == (before < 24 ? 1 : 0) && in.First == (before < 24 ? g_entries : old));
        unsigned long offset = 0; int at = 0;
        for (int i = 0; i < 9; ++i) for (int k = 0; k < count[i % 3]; ++k) {
            const Entry& d = in.First[at++]; unsigned long t = e[i][k].DataType;
            CHECK(d.Stream == i && d.Offset == offset && d.Type == g_types[t] && d.Method == 0 && d.Usage == 5 && d.UsageIndex == e[i][k].Register); offset += g_sizes[t];
        }
        CHECK(at == 15 && !std::memcmp(&in.First[15], end, 8));
        for (int k = 16; k < 24; ++k) CHECK(before < 24 ? !std::memcmp(&in.First[k], zero, 8) : in.First[k].Stream == 0x7777);
        CHECK(old[before < 24 ? 0 : 24].Stream == 0x7777);
    }
    for (unsigned long bad = 8; bad < 14; ++bad) {      // the types without a D3D type
        Element e[2] = { { 1, 2 }, { 2, bad } }; Stream s = { 0, 0, e, e + 2, e + 2 }; Entry old[8]; std::memset(old, 0x77, sizeof old); Input in = { 0, &s, &s + 1, &s + 1, old, old + 8, old + 8 };
        Run(&in); CHECK(in.First == old && in.Last == old);
    }
    Entry old[8]; Element extra[2] = { { 0, 1 }, { 1, 2 } }; Stream spare[2]; for (int i = 0; i < 2; ++i) { spare[i].Start = extra; spare[i].Finish = spare[i].End = extra + 2; } Input none = { 0, spare, spare, spare + 2, old, old + 8, old + 8 }; Entry one[1]; none.First = one; none.Last = none.Limit = one; g_fills = 0; (void)old;
'''+'''    Stream empty = { 0, 0, 0, 0, 0 }; none.Start = &empty; none.Finish = none.End = &empty + 1; Run(&none); CHECK(g_fills == 1 && none.Last - none.First == 1 && !std::memcmp(none.First, end, 8));
'''+END%'00ab3870'
SP='''struct Vector { float X, Y, Z; };
struct Sphere { Vector Center; float Radius; };
static bool Near(double a, double b) { return std::fabs(a - b) < 0.00002 * (1 + std::fabs(b)); }
static double Away(const Vector& a, const double* c) { double x = a.X - c[0], y = a.Y - c[1], z = a.Z - c[2]; return x * x + y * y + z * z; }
// The box around the points and the origin, its centre, and the farthest point from it.
static double Fast(const Vector* p, int n, double* c)
{
    double lo[3] = { 0, 0, 0 }, hi[3] = { 0, 0, 0 };
    for (int i = 0; i < n; ++i) { double v[3] = { p[i].X, p[i].Y, p[i].Z }; for (int k = 0; k < 3; ++k) { if (v[k] < lo[k]) lo[k] = v[k]; if (v[k] > hi[k]) hi[k] = v[k]; } }
    for (int k = 0; k < 3; ++k) c[k] = (lo[k] + hi[k]) / 2;
    double far = 0; for (int i = 0; i < n; ++i) if (Away(p[i], c) > far) far = Away(p[i], c);
    return std::sqrt(far);
}
static void Points(Vector* p, int pattern)
{
    for (int i = 0; i < 17; ++i) {
        float x = (i % 5) * 1.5f + 1, y = (i % 3) * 2 + 0.25f, z = (12 - i) * 0.5f + (i % 7) * 0.125f;
        if (pattern == 1) { x = -x; y = -y; z = -z - 9; }
        if (pattern == 2) { if (i % 2) x = -x; if (i % 3) z = -z; }
        if (pattern == 3) { x = 7; y = -2; z = 3; }
        if (pattern > 3) { x *= 0.5f; y *= 0.5f; z *= 0.5f; }
        p[i].X = x; p[i].Y = y; p[i].Z = z;
    }
    if (pattern > 3) { float* v = &p[(pattern - 4) / 6].X + (pattern - 4) / 2 % 3; *v = pattern % 2 ? -90.0f - pattern : 90.0f + pattern; }      // one point lies far out: each of the first nine, in each direction
}
'''
B['00add690']=head('00add690','C3DBoundingSphere::FastBuildFromPoints(points, count)','The centre is the centre of the box around all points and the origin; the radius reaches the farthest point. Without points it is all 0.\nThe numbers are compared with the same rule in double precision.',16,'?FastBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@J@Z')+'#include <cmath>\n'+SP+'extern "C" void __fastcall Run(Sphere* sphere, int, const Vector* points, long count);\n'+CK%'00add690'+'''
int main()
{
    for (int pattern = 0; pattern < 58; ++pattern) for (int n = 0; n <= 17; ++n) {
        Vector p[17]; Points(p, pattern); Sphere s[2]; std::memset(s, 0x55, sizeof s); double c[3], r = Fast(p, n, c);
        Run(&s[0], 0, p, n); CHECK(Near(s[0].Center.X, c[0]) && Near(s[0].Center.Y, c[1]) && Near(s[0].Center.Z, c[2]) && Near(s[0].Radius, r));
        CHECK(*reinterpret_cast<unsigned long*>(&s[1]) == 0x55555555ul);
    }
'''+END%'00add690'
B['00add920']=head('00add920','C3DBoundingSphere::AccurateBuildFromPoints(points, count, error)','It starts from the sphere of FastBuildFromPoints. While the step (first 0.25) is above `error`, the centre moves by step * way to the farthest point, and\nthe step shrinks to three quarters each time the farthest point is no nearer than the best so far. The best centre and its radius are the result.\nThe numbers are compared with the same rule in double precision; without points the sphere stays as the fast one, all 0.',20,'?AccurateBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@JM@Z')+'#include <cmath>\n'+SP+'''extern "C" void __fastcall Run(Sphere* sphere, int, const Vector* points, long count, float error);
'''+CK%'00add920'+'''
int main()
{
    static const float limit[] = { 0.3f, 0.25f, 0.2f, 0.1f, 0.02f, 0.001f }; int better = 0;
    for (int pattern = 0; pattern < 58; ++pattern) for (int n = 0; n <= 17; ++n) for (int l = 0; l < 6; ++l) {
        Vector p[17]; Points(p, pattern); Sphere s; std::memset(&s, 0x55, sizeof s); double c[3], best[3], r = Fast(p, n, c), least = 1e30, step = 0.25; std::memcpy(best, c, sizeof c);
        Run(&s, 0, p, n, limit[l]);
        if (!n) { CHECK(s.Center.X == 0 && s.Center.Y == 0 && s.Center.Z == 0 && s.Radius == 0); continue; }
        int steps = 0;
        while (step > limit[l]) {
            double far = 0; int at = 0; for (int i = 0; i < n; ++i) if (Away(p[i], c) > far) { far = Away(p[i], c); at = i; }
            bool nearer = far < least; if (nearer) { least = far; std::memcpy(best, c, sizeof c); }
            c[0] += (p[at].X - c[0]) * step; c[1] += (p[at].Y - c[1]) * step; c[2] += (p[at].Z - c[2]) * step; if (!nearer) step *= 0.75; ++steps;
        }
        double root = std::sqrt(least); if (steps && root < r * 0.98) ++better;
        if (!steps) { CHECK(Near(s.Center.X, best[0]) && Near(s.Center.Y, best[1]) && Near(s.Center.Z, best[2]) && s.Radius > 9.9e14f && s.Radius < 1.01e15f); continue; }      // no step at all: the radius is the root of the first limit, 1e30
        double inside = 0; double got[3] = { s.Center.X, s.Center.Y, s.Center.Z }; for (int i = 0; i < n; ++i) if (Away(p[i], got) > inside) inside = Away(p[i], got);
        CHECK(std::fabs(s.Radius - std::sqrt(inside)) < 0.0005 * (1 + s.Radius));      // the radius belongs to the centre
        CHECK(std::fabs(s.Radius - root) < 0.01 * (1 + root) && s.Radius < r * 1.0001 + 0.0001);
        if (steps < 4) CHECK(Near(s.Center.X, best[0]) && Near(s.Center.Y, best[1]) && Near(s.Center.Z, best[2]) && Near(s.Radius, root));
    }
    CHECK(better > 20);
'''+END%'00add920'
EXP=open(W+'rebuild/tests/00/b3/CEngineResourceManager_BuildAlphaStippleTexture_00b3be10_test.cpp',encoding='latin-1').read(); EXP=EXP[EXP.index('static void expected('):EXP.index('static void run(')]
for a,b in [('[64]','[256]'),('unsigned count=n*n,','static double weight[256][256];unsigned count=n*n,'),(',weight[256][256]','') if ',weight[' in EXP else ('float weight[256][256];unsigned state','unsigned state'),('(float)(1.0/(square*square)):0.0f','1.0/(square*square):0.0'),('float total=0','double total=0'),('float maxDensity=0;for(','double sum=0;for('),('maxDensity=(float)(maxDensity+1.0/(square*square));}','sum+=1.0/(square*square);}float maxDensity=(float)sum;'),('float step=maxDensity*0.125f;','float step=maxDensity*0.125f,limit=maxDensity+step*2;'),('threshold<maxDensity+step*2;','threshold<limit;'),('memset(section','++g_rounds;memset(section'),('for(unsigned i=0;i<used;++i)','g_used=used;for(unsigned i=0;i<used;++i)'),('{\n','{g_rounds=0;\n')]: assert a in EXP,a; EXP=EXP.replace(a,b,1 if a[0]=='{' else -1)
EXP='static unsigned int g_rounds, g_used;\n'+EXP
EXP=EXP.replace('assert(!accepted[a]);','')
HEAP='''// The heap of this test: every block is filled with 0xCD, has eight guard bytes in front and behind, and is counted. A block may be given back once and unspoiled.
struct Block { unsigned int Size; unsigned int Live; unsigned char Before[8]; };
static int g_live, g_spoiled; static unsigned int g_asked;
extern "C" void* __cdecl malloc(unsigned int size)
{
    static unsigned char store[0x400000]; static unsigned int used; unsigned int whole = (sizeof(Block) + size + 8 + 15) & ~15u; if (used + whole > sizeof store) used = 0;      // the blocks go round; far more room than ever lives
    Block* b = reinterpret_cast<Block*>(store + used); used += whole; if (b->Live) g_spoiled = 1; b->Size = size; b->Live = 0x4C495645; std::memset(b + 1, 0xCD, size); for (int i = 0; i < 8; ++i) b->Before[i] = reinterpret_cast<unsigned char*>(b + 1)[size + i] = static_cast<unsigned char>(0xA0 + i);
    ++g_live; g_asked += size; return b + 1;
}
extern "C" void __cdecl free(void* p)
{
    if (!p) return; if (reinterpret_cast<unsigned int>(p) < 0x10000) { g_spoiled = 1; return; }
    Block* b = static_cast<Block*>(p) - 1; const unsigned char* after = static_cast<unsigned char*>(p) + b->Size; if (b->Live != 0x4C495645) { g_spoiled = 1; return; }
    for (int i = 0; i < 8; ++i) if (b->Before[i] != 0xA0 + i || after[i] != 0xA0 + i) g_spoiled = 1;
    b->Live = 0; --g_live;
}
'''
B['00b3be10']=head('00b3be10','CEngineResourceManager::BuildAlphaStippleTexture(size, buffer)','The order in which the points of a size * size tile (it repeats in both directions) are switched on: the points are shuffled with GFRandom, seed 0, and taken\nwhile the sum of 1 / distance^4 to the points already taken stays below a rising limit; the place in that order gives the value 1 to 255.\nThe numbers are compared with the same rule written on its own. The buffer gets size * size bytes, whatever it held before.',16,'?BuildAlphaStippleTexture@CEngineResourceManager@@AAEXJAAV?$CArray@E@@@Z')+'''//@S ?GFROR13@@YIJK@Z @Rotate@4
//@K _malloc _free _memmove
'''+HEAP+'''// The expected values are the model of the earlier test of this row, with the sums in double precision as in the function (with float sums 64 of the 256 values at size 16 would differ).
'''+EXP+'''struct Bytes { unsigned char* Start; unsigned char* Finish; unsigned char* End; };
extern "C" long __fastcall Rotate(unsigned long x) { return static_cast<long>((x >> 13) | (x << 19)); }
extern "C" void __fastcall Run(void* manager, int, long size, Bytes* buffer);
'''+CK%'00b3be10'+'''
// The bytes that a list asks for which gets n entries one after the other: 1, 2, 4, ... entries.
static unsigned int Grown(unsigned int n) { unsigned int sum = 0, room = 0; while (room < n) { room = room ? 2 * room : 1; sum += room; } return 4 * sum; }

int main()
{
    static const int sizes[] = { 0, 1, 2, 3, 4, 5, 6, 8, 16 }, before[][2] = { { 0, 0 }, { 3, 3 }, { 80, 80 }, { 3, 50 }, { 270, 300 } };      // entries and room of the buffer
    for (int s = 0; s < 9; ++s) for (int b = 0; b < 5; ++b) {
        int n = sizes[s], count = n * n, size = before[b][0], room = before[b][1]; unsigned char answer[256]; expected(n, answer); if (n == 1 && size) answer[0] = 0x9d;      // a single point has no density: nothing is written
        g_live = 0; unsigned char* old = room ? static_cast<unsigned char*>(std::malloc(room)) : 0; if (old) std::memset(old, 0x9d, room);
        Bytes v = { old, old + size, old + room };
        for (int again = 0; again < 2; ++again) {
            unsigned int want = Grown(count) + Grown(g_used) + (1 + g_rounds) * count; if (count > room) { room = size + (count - size > size ? count - size : size); want += room; }
            g_asked = 0; Run(0, 0, n, &v); CHECK(v.Finish - v.Start == count && v.End - v.Start == room); CHECK(!count || !std::memcmp(v.Start, answer, count));
            CHECK(g_asked == want && g_live == (room ? 1 : 0) && !g_spoiled); size = count;      // only the buffer is left; every other block went back once, with its guard bytes whole
        }
        std::free(v.Start); CHECK(!g_live && !g_spoiled);
    }
'''+END%'00b3be10'
B['00b3c4b0']=head('00b3c4b0','CEngineResourceManager::BuildHWStipplePatterns(stipple)','For each of 256 levels and 32 rows a 32-bit mask: bit 31 - column is set where the value is at most level + 1. The mask is stored with its bytes turned round,\nthe last row first, at +0x2AB4 of the manager, which gets 0x2000 entries first.',12,'?BuildHWStipplePatterns@CEngineResourceManager@@AAEXABV?$CArray@E@@@Z')+'''//@S ?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z @Resize@16
struct Longs { unsigned long* Start; unsigned long* Finish; unsigned long* End; };
struct Bytes { unsigned char* Start; unsigned char* Finish; unsigned char* End; };
static unsigned long g_masks[0x2002]; static int g_resizes; static char g_manager[0x2B00];
extern "C" void __fastcall Resize(Longs* v, int, unsigned int n, const unsigned long* value)
{
    ++g_resizes; if (n != 0x2000 || *value || v != reinterpret_cast<Longs*>(g_manager + 0x2AB4)) { std::printf("FAIL resize\\n"); std::exit(2); }
    v->Start = g_masks + 1; v->Finish = v->End = v->Start + n;
}
extern "C" void __fastcall Run(void* manager, int, const Bytes* stipple);
'''+CK%'00b3c4b0'+'''
int main()
{
    static unsigned char value[0x400], kept[0x400]; unsigned long x = 12345; for (int i = 0; i < 0x400; ++i) { x = x * 1103515245ul + 12345; value[i] = static_cast<unsigned char>(x >> 16); }
    value[5] = 0; value[6] = 1; value[7] = 2; value[32 * 31] = 255; std::memcpy(kept, value, sizeof value); std::memset(g_masks, 0x5A, sizeof g_masks);
    Bytes b = { value, value + 0x400, value + 0x400 }; Run(g_manager, 0, &b); CHECK(g_resizes == 1 && !std::memcmp(kept, value, sizeof value) && g_masks[0] == 0x5A5A5A5Aul && g_masks[0x2001] == 0x5A5A5A5Aul);
    for (int level = 0; level < 256; ++level) for (int row = 0; row < 32; ++row) {
        const unsigned char* m = reinterpret_cast<unsigned char*>(&g_masks[1 + level * 32 + 31 - row]);
        for (int column = 0; column < 32; ++column) CHECK(((m[column / 8] >> (7 - column % 8)) & 1) == (value[row * 32 + column] <= level + 1 ? 1 : 0));      // byte 0 holds columns 0 to 7
    }
'''+END%'00b3c4b0'
B['00b3c5d0']=head('00b3c5d0','CEngineResourceManager::SetupAlphaStippleTexture(rebuild)','The 32 x 32 texture and four 2 x 2 dither textures are made and the dither patterns written, row by row of the locked pitch. A cache file of version 8\nfills texture and masks. Without one, or with another version: rebuild false calls the error callback and builds nothing; rebuild true writes version,\nthe 0x1000 bytes of the texture (each value four times) and the 0x8000 bytes of the masks to the file, and the same bytes go to the texture.\nThe file is closed and both paths are given back on every way.',12,'?SetupAlphaStippleTexture@CEngineResourceManager@@AAEX_N@Z')+'//@T @Build@16 ?BuildAlphaStippleTexture@CEngineResourceManager@@AAEXJAAV?$CArray@E@@@Z\n'+'''//@S ?m_errorCallback@CAFile@@0P6IXXZA _g_callback
//@S ??0CBaseClassNonCopyable@@IAE@XZ @BaseMade@4
//@S ??1CBaseClassNonCopyable@@MAE@XZ @BaseGone@4
//@S ?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z @ReadMore@16
//@S ?Initialise@CPixelFormat@@QAEXJJJJ_N@Z @Pixel@28
//@S ?Uninitialise@CSurface@@QAEXXZ @SurfaceGone@4
//@S ?GFROR13@@YIJK@Z @Rotate@4
//@S ?Close@CDiskFileWin32@@UAEXXZ @Close@4
//@S ?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z @Open@20
//@S ??0CWideString@@QAE@XZ @StringMade@4
//@S ??1CWideString@@QAE@XZ @StringGone@4
//@S ?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z @Masks@16
//@S ??1CFileDataOutputStream@@UAE@XZ @OutGone@4
//@S ?Write@CFileDataOutputStream@@UAEXPBXJ@Z @Write@16
//@S ?WriteSLONG@CDataOutputStream@@QAEXJ@Z @WriteLong@12
//@S ??0CFileDataOutputStream@@QAE@AAVCAFile@@@Z @OutMade@12
//@S ??1CFileDataInputStream@@UAE@XZ @InGone@4
//@S ?CopyFromMemoryAutoSwizzle@CSurface@@QAEXPAXJ@Z @Swizzle@16
//@S ?GetSurfaceLevel@CTexture@@QBE?AVCSurface@@J@Z @Level@16
//@S ??0CFileDataInputStream@@QAE@AAVCAFile@@K@Z @InMade@16
//@S ?PathExists@CAFile@@SI_NABVCWideString@@@Z @Exists@4
//@S ??H@YI?AVCWideString@@ABV0@PBG@Z @Add@12
//@S ?Unlock@CTexture@@QAEXK@Z @Unlock@12
//@S ?Lock@CTexture@@QAE?AVCSurfaceLockedRect@@KK@Z @Lock@20
//@S ?resize@?$vector@VCTexture@@V?$allocator@VCTexture@@@std@@@std@@QAEXI@Z @Textures@12
//@S ?Initialise@CTexture@@QAE_NABVC2DExtentsI@@JABVCPixelFormat@@KW4ESurfacePool@@_N3@Z @TextureMade@36
//@K _malloc _free _memmove __purecall
'''+HEAP+'''struct Texture { int Made; int Locks; };
struct Pointers { char* Start; char* Finish; char* End; };
struct Rect { long X, Y, Pitch; unsigned char* PMem; };
struct InStream { void* VTable; unsigned long Pos; long Size; const unsigned char* Current; unsigned long ChunkPos; long Left; };
static char g_manager[0x2B00]; static Texture g_dither[4]; static unsigned char g_pixels[4][2 * 24]; static unsigned long g_masks[0x2000];
static unsigned char g_file[0x9004], g_out[0x9100], g_texture[0x1000]; static long g_written;
static unsigned long g_from; static int g_bad, g_exists, g_open, g_mode, g_ins, g_outs, g_strings, g_bases, g_errors, g_copies, g_surfaces, g_more, g_piece; static const void* g_disk;
struct Bytes { unsigned char* Start; unsigned char* Finish; unsigned char* End; };
static Texture* Stipple() { return reinterpret_cast<Texture*>(g_manager + 0x2AAC); }
extern "C" {
static void __fastcall Fails() { ++g_errors; }
extern void (__fastcall* g_callback)(); void (__fastcall* g_callback)() = &Fails;
void __fastcall BaseMade(void*) { ++g_bases; }
void __fastcall BaseGone(void*) { --g_bases; }
void __fastcall ReadMore(InStream* s, int, unsigned char* to, long n) { ++g_more; std::memcpy(to, s->Current, n); s->Current += n; s->Pos += n; s->Left = g_piece ? 0 : 0x20000; }
void __fastcall Pixel(void*, int, long r, long g, long b, long a, long x) { if (r != 8 || g != 8 || b != 8 || a != 8 || (x & 0xff)) g_bad = 1; }
void __fastcall SurfaceGone(void*) { --g_surfaces; }
long __fastcall Rotate(unsigned long x) { return static_cast<long>((x >> 13) | (x << 19)); }
void __fastcall Close(void* file) { if (file != g_disk && g_disk) g_bad = 1; g_open = 0; }
void __fastcall Open(void* file, int, const int* path, long access, unsigned long share) { if (*path != 77 || share != 2 || g_open || static_cast<char*>(file)[0x14]) g_bad = 1; g_disk = file; g_open = 1; g_mode = access; }
void __fastcall StringMade(int* s) { *s = 0; ++g_strings; }
void __fastcall StringGone(int*) { --g_strings; }
void __fastcall Masks(Pointers* v, int, unsigned int n, const unsigned long* value) { if (n != 0x2000 || *value || reinterpret_cast<char*>(v) != g_manager + 0x2AB4) g_bad = 1; v->Start = reinterpret_cast<char*>(g_masks); v->Finish = v->End = v->Start + 0x8000; }
void __fastcall OutMade(void*, int, void* file) { if (file != g_disk || g_mode != 4) g_bad = 1; ++g_outs; }
void __fastcall OutGone(void*) { --g_outs; }
void __fastcall Write(void*, int, const void* from, long n) { if (!g_open || g_written + n > 0x9004) { g_bad = 1; return; } std::memcpy(g_out + g_written, from, n); g_written += n; }
void __fastcall WriteLong(void* s, int, long v) { Write(s, 0, &v, 4); }
void __fastcall InMade(InStream* s, int, void* file, unsigned long size) { if (file != g_disk || g_mode != 1 || size != 0x4000) g_bad = 1; ++g_ins; s->Pos = g_from; s->Size = 0x9004; s->Current = g_file; s->ChunkPos = 0; s->Left = g_piece ? 2 : 0x20000; }
void __fastcall InGone(void*) { --g_ins; }
void* __fastcall Level(Texture* t, int, long* surface, long level) { if (t != Stipple() || level) g_bad = 1; std::memset(surface, 0, 16); ++g_surfaces; return surface; }
void __fastcall Swizzle(void*, int, const void* from, long pitch) { if (pitch != 0x80) g_bad = 1; ++g_copies; std::memcpy(g_texture, from, 0x1000); }
bool __fastcall Exists(const int* path) { if (*path != 77) g_bad = 1; return g_exists != 0; }
int* __fastcall Add(int* to, const int* path, const unsigned short* name) { const char* want = "StippleAlphaTexture.dat"; int i = 0; for (; want[i]; ++i) if (name[i] != want[i]) g_bad = 1; if (name[i] || path != reinterpret_cast<int*>(g_manager + 0x2ACC)) g_bad = 1; *to = 77; ++g_strings; return to; }
Rect* __fastcall Lock(Texture* t, int, Rect* to, unsigned long level, unsigned long flags) { int i = static_cast<int>(t - g_dither); if (i < 0 || i > 3 || level || flags) { g_bad = 1; i = 0; } ++g_dither[i].Locks; to->X = to->Y = 2; to->Pitch = 24; to->PMem = g_pixels[i]; return to; }
void __fastcall Unlock(Texture* t, int, unsigned long level) { if (level) g_bad = 1; t->Locks += 10; }
void __fastcall Textures(Pointers* v, int, unsigned int n) { if (n != 4 || reinterpret_cast<char*>(v) != g_manager + 0x2AC0) g_bad = 1; v->Start = reinterpret_cast<char*>(g_dither); v->Finish = v->Start + sizeof g_dither; v->End = v->Finish + 24; }
bool __fastcall TextureMade(Texture* t, int, const long* size, long levels, const void*, unsigned long usage, long pool, long a, long b) { long n = t == Stipple() ? 32 : 2; if (size[0] != n || size[1] != n || levels != 1 || usage || pool != 1 || (a & 0xff) || (b & 0xff)) g_bad = 1; ++t->Made; return true; }
void __fastcall Run(void* manager, int, long rebuild);
void __fastcall Build(void* manager, int, long size, Bytes* buffer);
}
'''+CK%'00b3c5d0'+'''static void Clear() { std::memset(g_dither, 0, sizeof g_dither); std::memset(g_manager, 0, sizeof g_manager); std::memset(g_pixels, 0x33, sizeof g_pixels); std::memset(g_masks, 0, sizeof g_masks); std::memset(g_texture, 0, sizeof g_texture); std::memset(g_out, 0, sizeof g_out); g_written = 0; g_live = 0; g_asked = 0; g_disk = 0; g_errors = g_copies = g_more = 0; }
static bool Even() { return !g_bad && !g_open && !g_ins && !g_outs && !g_strings && !g_bases && !g_surfaces && !g_live && !g_spoiled && Stipple()->Made == 1; }
static bool Dithered()
{
    static const unsigned char want[4][4] = { { 6, 2, 0, 4 }, { 2, 6, 4, 0 }, { 0, 4, 6, 2 }, { 4, 0, 2, 6 } };
    for (int i = 0; i < 4; ++i) { if (g_dither[i].Made != 1 || g_dither[i].Locks != 11) return false; for (int y = 0; y < 2; ++y) for (int b = 0; b < 24; ++b) if (g_pixels[i][y * 24 + b] != (b < 8 ? want[i][y * 2 + b / 4] : 0x33)) return false; }
    return true;
}

int main()
{
    Clear(); g_exists = 0; Run(g_manager, 0, 0); CHECK(Even()); CHECK(Dithered()); CHECK(g_errors == 1 && !g_copies && !g_written && !g_disk && g_asked == 0x1000);
    g_callback = 0; Clear(); Run(g_manager, 0, 0); CHECK(Even() && !g_errors && !g_copies); g_callback = &Fails;
    Clear(); Run(g_manager, 0, 1); CHECK(Even()); CHECK(Dithered()); CHECK(!g_errors && g_copies == 1 && g_mode == 4 && g_written == 4 + 0x1000 + 0x8000);
    static const unsigned char eight[4] = { 8, 0, 0, 0 }; CHECK(!std::memcmp(g_out, eight, 4) && !std::memcmp(g_out + 4, g_texture, 0x1000) && !std::memcmp(g_out + 0x1004, g_masks, 0x8000));
    Bytes pattern = { 0, 0, 0 }; Build(0, 0, 32, &pattern); CHECK(pattern.Finish - pattern.Start == 0x400); for (int i = 0; i < 0x400; ++i) CHECK(pattern.Start[i] == g_texture[4 * i]); std::free(pattern.Start);      // the pattern of 0x00B3BE10 for 32
    int seen[256] = { 0 }; for (int i = 0; i < 0x400; ++i) { const unsigned char* t = g_texture + 4 * i; CHECK(t[0] && t[0] == t[1] && t[0] == t[2] && t[0] == t[3]); ++seen[t[0]]; }
    for (int v = 1; v < 256; ++v) CHECK(seen[v] >= 1 && seen[v] <= 6);      // 1024 points spread over the 255 values
    for (int l = 0; l < 256; l += 15) for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) CHECK(((reinterpret_cast<unsigned char*>(&g_masks[l * 32 + 31 - y])[x / 8] >> (7 - x % 8)) & 1) == (g_texture[4 * (y * 32 + x)] <= l + 1 ? 1 : 0));
    std::memcpy(g_file, g_out, sizeof g_file); g_file[4] ^= 0x40; g_file[0x1004] ^= 0x40; g_exists = 1;
    for (g_piece = 0; g_piece < 2; ++g_piece) for (long again = 0; again < 2; ++again) {      // a file of version 8, in one piece and in three
        Clear(); Run(g_manager, 0, again); CHECK(Even()); CHECK(Dithered()); CHECK(!g_errors && g_copies == 1 && !g_written && g_mode == 1 && g_more == (g_piece ? 3 : 0));
        CHECK(!std::memcmp(g_texture, g_file + 4, 0x1000) && !std::memcmp(g_masks, g_file + 0x1004, 0x8000));
    }
    g_piece = 0;
    // A read whose end lies above 0x7FFFFFFF is left out. The places are 4, 0x1004 and 0x9004 bytes below that border, and one byte further.
    static const unsigned long below[3] = { 4, 0x1004, 0x9004 };
    for (int k = 0; k < 6; ++k) {
        int parts = k / 2 + (k % 2 ? 0 : 1);      // how many of the three reads take place
        g_from = 0x7ffffffful - below[k / 2] + k % 2; Clear(); Run(g_manager, 0, 0); CHECK(Even() && !g_written && g_mode == 1); if (!parts) { CHECK(!g_copies && g_errors == 1); continue; }
        CHECK(!g_errors && g_copies == 1);
        for (int i = 0; i < 0x1000; ++i) CHECK(g_texture[i] == (parts > 1 ? g_file[4 + i] : 0)); for (int i = 0; i < 0x8000; ++i) CHECK(reinterpret_cast<unsigned char*>(g_masks)[i] == (parts > 2 ? g_file[0x1004 + i] : 0));
    }
    g_from = 0; g_file[0] = 7; Clear(); Run(g_manager, 0, 0); CHECK(Even() && g_errors == 1 && !g_copies && !g_written && g_mode == 1);
    Clear(); Run(g_manager, 0, 1); CHECK(Even() && !g_errors && g_copies == 1 && g_written == 0x9004 && !std::memcmp(g_out, eight, 4) && !std::memcmp(g_out + 5, g_file + 5, 0xFFF));
'''+END%'00b3c5d0'
FR='''struct Point { float X, Y; };
struct Noise { long P[512]; Point G2[512]; unsigned long Seed; };
static Noise g_noise;
static void Fill() { static const Point g[6] = { { 1, 0 }, { 0, -1 }, { -0.6f, 0.8f }, { 0.8f, 0.6f }, { -1, 0 }, { 0, 1 } }; for (int i = 0; i < 512; ++i) { g_noise.P[i] = (73 * (i & 255) + 19) & 255; g_noise.G2[i] = g[(i & 255) % 6]; } }
// The noise at a point: the four corners of its cell, each weighted with 3 t^2 - 2 t^3 in both directions, in double precision.
static double Model(float px, float py)
{
    double x = px + 4096.0, y = py + 4096.0; int ix = static_cast<int>(x), iy = static_cast<int>(y); double fx = x - ix, fy = y - iy, sx = fx * fx * (3 - 2 * fx), sy = fy * fy * (3 - 2 * fy), sum = 0;
    for (int dx = 0; dx < 2; ++dx) for (int dy = 0; dy < 2; ++dy) { const Point& g = g_noise.G2[g_noise.P[g_noise.P[(ix + dx) & 255] + ((iy + dy) & 255)]]; sum += (dx ? sx : 1 - sx) * (dy ? sy : 1 - sy) * ((fx - dx) * g.X + (fy - dy) * g.Y); }
    return sum;
}
'''
B['00f35c60']=head('00f35c60','NFractal::CNoise::PerlinNoise(point) const','The noise is compared with the same rule in double precision; it repeats after 256 in both directions and is 0 at whole numbers.',12,'?PerlinNoise@CNoise@NFractal@@QBEMABVC2DVector@@@Z')+'//@K __ftol2\n#include <cmath>\n'+FR+'extern "C" float __fastcall Run(const Noise* noise, int, const Point* point);\n'+CK%'00f35c60'+'''
int main()
{
    static const float c[] = { -4096.0f, -4095.75f, -3840.25f, -3840.0f, -100.25f, -2.0f, -0.75f, 0.0f, 0.25f, 0.5f, 1.0f, 2.75f, 100.25f, 255.75f, 256.25f }; Fill();
    for (int x = 0; x < 15; ++x) for (int y = 0; y < 15; ++y) {
        Point p = { c[x], c[y] }, right = { c[x] + 256, c[y] }, up = { c[x], c[y] + 256 }; float v = Run(&g_noise, 0, &p);
        CHECK(std::fabs(v - Model(p.X, p.Y)) < 0.00001); CHECK(std::fabs(v - Run(&g_noise, 0, &right)) < 0.00001 && std::fabs(v - Run(&g_noise, 0, &up)) < 0.00001);
    }
    for (int x = -4; x <= 4; ++x) for (int y = -4; y <= 4; ++y) { Point p = { static_cast<float>(x), static_cast<float>(y) }; CHECK(Run(&g_noise, 0, &p) == 0.0f); }
'''+END%'00f35c60'
B['00f36a30']=head('00f36a30','NFractal::CHeteroTerrainFractal::GetFractalHeight(point) const','The first octave, then each further one times its exponent (+8) times the sum so far, the point moving on by Lacunarity (+0x408), a part of an octave (+0x410) by\nits part. The sum plus 0.48 is divided by 1.5 and held between 0 and 1. The numbers are compared with the same rule in double precision.',12,'?GetFractalHeight@CHeteroTerrainFractal@NFractal@@UBENABVC2DVector@@@Z')+'//@K __ftol2\n#include <cmath>\n'+FR+'''struct Fractal { void* VTable; long Pad; double Exponent[128]; double Lacunarity, Octaves; const Noise* Source; };
extern "C" double __fastcall Run(const Fractal* fractal, int, const Point* point);
'''+CK%'00f36a30'+'''
int main()
{
    static Fractal f; f.Source = &g_noise; Fill(); int low = 0, high = 0, between = 0;
    for (int big = 0; big < 2; ++big) for (int o = 4; o <= 28; ++o) for (int j = 0; j < 32; ++j) {
        f.Octaves = o * 0.25; f.Lacunarity = 1.125 + big; for (int i = 0; i < 128; ++i) f.Exponent[i] = big ? 40.0 / (i + 1) : 1.0 / (i + 1);
        Point p = { (j - 16) * 0.067f, (j % 7 - 3) * 0.137f }, kept = p; double value = Model(p.X, p.Y); float x = static_cast<float>(p.X * f.Lacunarity), y = static_cast<float>(p.Y * f.Lacunarity); int i = 1;
        for (; i < f.Octaves; ++i) { value += Model(x, y) * f.Exponent[i] * value; x = static_cast<float>(x * f.Lacunarity); y = static_cast<float>(y * f.Lacunarity); }
        double part = f.Octaves - static_cast<int>(f.Octaves); if (part != 0) value += part * Model(x, y) * f.Exponent[i] * value;
        value = (value + 0.48) / 1.5; if (value < 0) { value = 0; ++low; } else if (value > 1) { value = 1; ++high; } else ++between;
        CHECK(std::fabs(Run(&f, 0, &p) - value) < (big ? 0.002 : 0.00001)); CHECK(p.X == kept.X && p.Y == kept.Y);
    }
    CHECK(low > 5 && high > 5 && between > 100);
'''+END%'00f36a30'
B['00be3110']=head('00be3110','CEngineLandscapeMeshBuilder::BuildSharedIndexBuffers()','For the sizes 2, 4, 8 and 16 in both directions one index buffer: 16-bit indices, a triangle strip, usage and pool as the resource manager says, filled with\nthe strip that BuildSharedIndexBufferGenerationTables gives, and kept in its place of the 17 x 17 table at +4. The table keeps every other place.',4,'?BuildSharedIndexBuffers@CEngineLandscapeMeshBuilder@@AAEXXZ')+'''//@T @Tables@32 ?BuildSharedIndexBufferGenerationTables@CEngineLandscapeMeshBuilder@@QAEXPAVC2DCoordI@@PAG1JJAAJ@Z
//@S ??0CIndexBuffer@@QAE@KKW4EIndexBufferFormat@@W4EIndexBufferPool@@W4EPrimitiveType@@@Z @Made@28
//@S ?Lock@CIndexBuffer@@QAEPAEKKK@Z @Lock@20
//@S ?Unlock@CIndexBuffer@@QAEXXZ @Unlock@4
//@S ?GetIndexBufferUsage@CEngineResourceManager@@QAEKXZ @Usage@4
//@S ?GetIndexBufferMemPool@CEngineResourceManager@@QAE?AW4EIndexBufferPool@@XZ @Pool@4
//@S ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A _g_manager
//@K _malloc _free _memmove __allmul ??2@YAPAXI@Z ___security_cookie @__security_check_cookie@4
'''+HEAP+'''void* __cdecl operator new(unsigned int size) { return malloc(size); }
struct Buffer { unsigned long Size; int Locks; unsigned char* Bytes; unsigned long Raw[2]; };      // 0x14 bytes, as the class
struct Builder { void* VTable; Buffer* Shared[17][17]; };
static int g_bad, g_made, g_here;
extern "C" {
extern int* g_manager; int* g_manager = &g_here;
Buffer* __fastcall Made(Buffer* b, int, unsigned long size, unsigned long usage, long format, long pool, long type)
{
    if (usage != 0x208 || format != 101 || pool != 2 || type != 5) g_bad = 1;
    ++g_made; b->Size = size; b->Locks = 0; b->Bytes = static_cast<unsigned char*>(std::malloc(size + 4)); std::memset(b->Bytes, 0xEE, size + 4); return b;
}
unsigned char* __fastcall Lock(Buffer* b, int, unsigned long from, unsigned long size, unsigned long flags) { if (from || size || flags) g_bad = 1; ++b->Locks; return b->Bytes; }
void __fastcall Unlock(Buffer* b) { b->Locks += 10; }
unsigned long __fastcall Usage(int* m) { if (m != &g_here) g_bad = 1; return 0x208; }
long __fastcall Pool(int* m) { if (m != &g_here) g_bad = 1; return 2; }
void __fastcall Run(Builder* builder);
void __fastcall Tables(Builder* builder, int, long* corners, unsigned short* strip, unsigned short* list, long width, long height, long* count);
}
'''+CK%'00be3110'+'''
int main()
{
    static Builder b; static long corners[2 * 289]; static unsigned short strip[16 * 16 * 12]; Buffer* const none = reinterpret_cast<Buffer*>(&g_bad);
    for (int x = 0; x < 17; ++x) for (int y = 0; y < 17; ++y) b.Shared[x][y] = none;
    g_live = 0; g_asked = 0; Run(&b); CHECK(!g_bad && g_made == 16 && g_live == 32 && !g_spoiled); unsigned int want = 0;      // an object and its bytes for each buffer; the index lists went back
    for (int x = 0; x < 17; ++x) for (int y = 0; y < 17; ++y) {
        bool mine = (x == 2 || x == 4 || x == 8 || x == 16) && (y == 2 || y == 4 || y == 8 || y == 16); Buffer* i = b.Shared[x][y]; CHECK(mine == (i != none)); if (!mine) continue;
        long count = 0; Tables(&b, 0, corners, strip, 0, x, y, &count); CHECK(count > x * y * 2 && i->Size == static_cast<unsigned long>(count) * 2 && i->Locks == 11); want += x * y * 24 + 0x14 + i->Size + 4;
        CHECK(!std::memcmp(i->Bytes, strip, i->Size) && i->Bytes[i->Size] == 0xEE);
    }
    CHECK(g_asked == want);
'''+END%'00be3110'
for a,t in B.items(): open(K+'b/%s.cpp'%a,'w').write(t)
# 00be2cd0 : the test of HEAD, which links the row; its object calls four functions more now, for the sake of 0x00BE3110: traps
T=open(W+'rebuild/tests/00/be/CEngineLandscapeMeshBuilder_BuildSharedIndexBufferGenerationTables_00be2cd0_test.cpp').read()
X=['?Unlock@CIndexBuffer@@QAEXXZ','?Lock@CIndexBuffer@@QAEPAEKKK@Z','??0CIndexBuffer@@QAE@KKW4EIndexBufferFormat@@W4EIndexBufferPool@@W4EPrimitiveType@@@Z','?GetIndexBufferUsage@CEngineResourceManager@@QAEKXZ','?GetIndexBufferMemPool@CEngineResourceManager@@QAE?AW4EIndexBufferPool@@XZ','?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A']
a='#include <string.h>\n'; assert T.count(a)==1
T=T.replace(a,a+'\n// The row\'s file also holds BuildSharedIndexBuffers 0x00BE3110, which this test does not run: what only that one needs ends in Unexpected.\n'+''.join('#pragma comment(linker, "/alternatename:%s=_Unexpected")\n'%x for x in X)+'extern "C" void Unexpected() { printf("00be2cd0_TEST FAIL unexpected call\\n"); exit(2); }\nvoid* __cdecl operator new(unsigned int) { Unexpected(); return 0; }\n')
def r2(a,b):
    global T; assert T.count(a)==1,a[:60]; T=T.replace(a,b)
r2('#include <string.h>\n','#include <string.h>\n#include <cstring>\n\n'+HEAP)
r2('    // A zero-area grid passes the guard','''    // Both sides of the border 0x7fffffff, with two negative sizes, so that the loops do not run: 6 * 0x15555555 passes, 6 * 0x15555556 does not.
    builder.BuildSharedIndexBufferGenerationTables(g_verts, g_strip, g_list, -1, -0x15555556, count);
    ok &= count == -7 ? 1 : Fail("size above the border not rejected", -1, -0x15555556);
    builder.BuildSharedIndexBufferGenerationTables(g_verts, g_strip, g_list, -1, -0x15555555, count);
    ok &= count == 0 ? 1 : Fail("size at the border rejected", -1, -0x15555555);
    count = -7;
    // A zero-area grid passes the guard''')
r2('    int inserts = std::g_fill_inserts;\n','    int inserts = std::g_fill_inserts; g_live = 0;\n')
r2('    Model(g_mverts,','    if (g_live) return Fail("temporary buffer not given back once", w, h);      // its guard bytes are not asked: width * height * 6 indices are too few for a small grid (1x1 writes 9), in Fable.exe too\n    Model(g_mverts,')
open(K+'b/00be2cd0.cpp','w').write(T)
