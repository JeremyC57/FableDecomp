ORD='abcdefghijkl'
FN={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(B+'names.tsv') if l.startswith('00f3')}
MESH='''// the arrays of the engine as three words {first, end, end of the block}, the flags as bytes
struct SArray { char* First; char* End; char* Cap; }; 
typedef unsigned short u16;
static SArray Words(const u16* v, int n) { SArray a; a.First = (char*)malloc(n * 2 + 2); memcpy(a.First, v, n * 2); a.End = a.Cap = a.First + n * 2; return a; }
static SArray Empty() { SArray a = { 0, 0, 0 }; return a; }
struct SBits : SArray { };
static SBits NoBits() { SBits b; b.First = b.End = b.Cap = 0; return b; }
static SBits Bits(const bool* v, int n) { SBits b; b.First = (char*)malloc(n + 1); memcpy(b.First, v, n); b.End = b.Cap = b.First + n; return b; }
static int Count(const SArray& a) { return (int)(a.End - a.First) / 2; }
static int Count(const SBits& b) { return (int)(b.End - b.First); }
static bool Bit(const SBits& b, int i) { return b.First[i] != 0; }
static u16 At(const SArray& a, int i) { return ((u16*)a.First)[i]; }
static bool Same(const SArray& a, const u16* v, int n) { return Count(a) == n && !memcmp(a.First, v, n * 2); }
static unsigned long g_seed = 1; static int Rnd(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)(g_seed >> 16 & 0x7fff) % n; }
// a mesh: its triangles, the triangles of every vertex, the neighbours of every vertex in the order in which they are found
struct SMesh { int Tris, Verts; SArray Index; SArray* Polys; SArray* Links; SArray PolyMap, LinkMap; };
static bool Has(const SArray& a, long v, int size) { for (char* p = a.First; p != a.End; p += size) if ((size == 2 ? *(u16*)p : *(long*)p) == v) return true; return false; }
static void Add(SArray& a, long v, int size) { *(size == 2 ? (long*)0 : (long*)a.End) = v; a.End += size; }
static void AddWord(SArray& a, long v) { *(u16*)a.End = (u16)v; a.End += 2; }
static void AddLong(SArray& a, long v) { *(long*)a.End = v; a.End += 4; }
static SMesh Mesh(const u16* t, int tris)
{
    SMesh m; int i, k, j, n = 0; for (i = 0; i < tris * 3; ++i) if (t[i] >= n) n = t[i] + 1; m.Tris = tris; m.Verts = n; m.Index = Words(t, tris * 3); m.Polys = (SArray*)calloc(n, 12); m.Links = (SArray*)calloc(n, 12);
    for (i = 0; i < n; ++i) { m.Polys[i].First = m.Polys[i].End = (char*)malloc(tris * 4 + 4); m.Links[i].First = m.Links[i].End = (char*)malloc(tris * 12 + 4); }
    for (i = 0; i < tris; ++i) for (k = 0; k < 3; ++k) AddLong(m.Polys[t[i * 3 + k]], i);
    for (i = 0; i < n; ++i) { for (long* p = (long*)m.Polys[i].First; (char*)p != m.Polys[i].End; ++p) for (j = 0; j < 3; ++j) { int o = t[*p * 3 + j]; if (o != i && !Has(m.Links[i], o, 2)) AddWord(m.Links[i], o); } m.Polys[i].Cap = m.Polys[i].End; m.Links[i].Cap = m.Links[i].End; }
    m.PolyMap.First = (char*)m.Polys; m.PolyMap.End = m.PolyMap.Cap = (char*)(m.Polys + n); m.LinkMap.First = (char*)m.Links; m.LinkMap.End = m.LinkMap.Cap = (char*)(m.Links + n); return m;
}
// a field of w times h squares, two triangles each, some of them left out
// a grid that is closed in both directions, like a tyre
static SMesh Tyre(int w, int h, int o) { u16 t[1200]; int n = 0; for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) { int a = y * w + x, b = y * w + (x + 1) % w, c = (y + 1) % h * w + x, d = (y + 1) % h * w + (x + 1) % w; t[n++] = (u16)(a + o); t[n++] = (u16)(b + o); t[n++] = (u16)(c + o); t[n++] = (u16)(b + o); t[n++] = (u16)(d + o); t[n++] = (u16)(c + o); } return Mesh(t, n / 3); }
static SMesh Field(int w, int h, int skip) { u16 t[1200]; int n = 0; for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) { int a = y * (w + 1) + x, b = a + 1, c = a + w + 1, d = c + 1; if (!skip || Rnd(skip)) { t[n++] = (u16)a; t[n++] = (u16)b; t[n++] = (u16)c; } if (!skip || Rnd(skip)) { t[n++] = (u16)b; t[n++] = (u16)d; t[n++] = (u16)c; } } return Mesh(t, n / 3); }
static const u16 g_fan[18] = { 0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 5, 0, 5, 6, 0, 6, 1 };
'''.replace('static void Add(SArray& a, long v, int size) { *(size == 2 ? (long*)0 : (long*)a.End) = v; a.End += size; }\n','')
MESH2='''#define U(a) (*(CArray<unsigned short>*)&(a))
#define CU(a) (*(const CArray<unsigned short>*)&(a))
#define PM(m) (*(const CArray<CArray<long> >*)&(m).PolyMap)
#define LM(m) (*(const CArray<CArray<unsigned short> >*)&(m).LinkMap)
#define RINGS(a) (*(CArray<CArray<unsigned short> >*)&(a))
#define CRINGS(a) (*(const CArray<CArray<unsigned short> >*)&(a))
#define BITS(a) (*(CArray<bool>*)&(a))
#define CBITS(a) (*(const CArray<bool>*)&(a))
'''
# the few functions that the unit calls outside: real copies
FB={'std::vector::operator=':"{ long* f = *(long**)&a0; long* e = ((long**)&a0)[1]; long** t = (long**)this; if (t[0]) free(t[0]); t[0] = (long*)malloc((char*)e - (char*)f + 4); memcpy(t[0], f, (char*)e - (char*)f); t[1] = t[2] = t[0] + (e - f); return *this; }",'std::__uninitialized_copy':"{ while (a0 != a1) *a2++ = *a0++; return a2; }",'operator delete':"{ free(a0); }",
'std::vector::_M_insert_overflow':"{ u16** t = (u16**)this; int n = (t[1] - t[0]) / 3, at = ((u16*)a0 - t[0]) / 3; u16* p = (u16*)malloc((n + a3) * 12 + 6); memcpy(p, t[0], at * 6); for (unsigned i = 0; i < a3; ++i) memcpy(p + (at + i) * 3, &a1, 6); memcpy(p + (at + a3) * 3, t[0] + at * 3, (n - at) * 6); if (t[0]) free(t[0]); t[0] = p; t[1] = p + (n + a3) * 3; t[2] = p + (n + a3) * 6; }"}
MIX='// Mix is Dirty with one filling after the other: positive, negative, nothing.\nstatic void Mix() { static const int f[3] = { 0x5A, 0xA5, 0 }; static int n; g_fill = f[n++ % 3]; Dirty(); }\n'
def f3(r,say,body,more=(),pre='',data={}):
    t(r,say,body,FB,data,pre=MIX+MESH+'template <class> class CArray;\n'+MESH2+pre,more=[FN[x] for x in more])
    if r in T: T[r]=T[r].replace('(Dirty(), ','(Mix(), ')
S0='CTriangleStripifier2* s = (CTriangleStripifier2*)g_self; '
SLF='static long g_self[1];\n'
f3('00f3b970','the vertices of the list that belong to a chosen triangle stay, in their order and as often as they stand there','''
    '''+S0+'''for (int k = 0; k < 60; ++k) {
        SMesh m = Field(1 + Rnd(5), 1 + Rnd(5), k ? 4 : 0); if (!m.Tris) continue; bool on[200]; int i, j, n = Rnd(50), w = 0; u16 list[50], want[50]; for (i = 0; i < m.Tris; ++i) on[i] = Rnd(4) == 0; SBits mask = Bits(on, m.Tris);
        for (i = 0; i < n; ++i) { list[i] = (u16)Rnd(m.Verts); bool keep = false; for (j = 0; j < m.Tris * 3; ++j) keep |= At(m.Index, j) == list[i] && on[j / 3]; if (keep) want[w++] = list[i]; }
        SArray v = Words(list, n); s->StripUnusedVerts(U(v), PM(m), CBITS(mask)); CHECK(Same(v, want, w)); CHECK(Count(mask) == m.Tris);
    }
''',pre=SLF)
SECT='''// a triangle counts when its three corners stand in the list less than fifteen places apart (the last place of each)
static int Section(const SMesh& m, const u16* list, int n, bool* on) { int c = 0, at[200], i, k; for (i = 0; i < 200; ++i) at[i] = -1; for (i = 0; i < n; ++i) at[list[i]] = i; for (i = 0; i < m.Tris; ++i) { int lo = 9999, hi = -1; bool all = true; for (k = 0; k < 3; ++k) { int p = at[At(m.Index, i * 3 + k)]; if (p < 0) all = false; if (p < lo) lo = p; if (p > hi) hi = p; } on[i] = all && hi - lo < 15; c += on[i]; } return c; }
'''
f3('00f3cf50','the triangles whose three corners stand in the list less than fifteen places apart, as bits and as a number','''
    '''+S0+'''int most = 0; for (int k = 0; k < 200; ++k) {
        SMesh m = Field(1 + Rnd(6), 1 + Rnd(6), k ? 5 : 0); if (!m.Tris) continue; int n = Rnd(70), i; u16 list[70]; bool on[200], old[70]; for (i = 0; i < n; ++i) list[i] = (u16)Rnd(m.Verts); for (i = 0; i < 70; ++i) old[i] = true; SBits mask = k & 1 ? Bits(old, 1 + Rnd(69)) : NoBits(); SArray v = Words(list, n);
        int want = Section(m, list, n, on), got = s->CalcSectionPolyMask(CU(m.Index), PM(m), CU(v), BITS(mask)); CHECK(got == want); CHECK(Count(mask) == m.Tris); bool same = true; for (i = 0; i < m.Tris; ++i) same &= Bit(mask, i) == on[i]; CHECK(same); if (want > most) most = want; CHECK(Same(v, list, n));
    }
    CHECK(most > 5); static const u16 tri[3] = { 0, 1, 2 }; SMesh m = Mesh(tri, 1); for (int gap = 12; gap < 17; ++gap) for (int k = 0; k < 3; ++k) { u16 t2[40]; int i; SMesh z; { u16 t3[6] = { 0, 1, 2, 3, 3, 3 }; z = Mesh(t3, 2); } for (i = 0; i < 40; ++i) t2[i] = 3; t2[2] = (u16)k; t2[3] = (u16)((k + 1) % 3); t2[2 + gap] = (u16)((k + 2) % 3); SArray v = Words(t2, 3 + gap); SBits b = NoBits(); long got = s->CalcSectionPolyMask(CU(z.Index), PM(z), CU(v), BITS(b)); CHECK(Bit(b, 0) == (gap < 15) && Bit(b, 1) && got == 1 + (gap < 15)); }
''',pre=SLF+SECT)
f3('00f3d200','a check of the made strip that only a build with assertions reports: it ends for every strip and leaves the strip as it is','''
    '''+S0+'''for (int k = 0; k < 40; ++k) { u16 list[200]; int n = k ? Rnd(200) : 0; for (int i = 0; i < n; ++i) list[i] = (u16)Rnd(1 + Rnd(1 + k * 40)); SArray v = Words(list, n); SArray was = v; s->CheckForReshadedVerts(U(v)); CHECK(Same(v, list, n)); CHECK(!memcmp(&was, &v, sizeof v)); }
''',pre=SLF)
f3('00f3d830','triangles of the section for every corner that other triangles still need; 0 without a triangle, 1e30 when no corner is needed any more','''
    '''+S0+'''int parts = 0, whole = 0, none = 0; for (int k = 0; k < 200; ++k) {
        SMesh m = Field(1 + Rnd(4), 1 + Rnd(4), k & 1 ? 4 : 0); if (!m.Tris) continue; int n = k & 2 ? Rnd(40) : 0, i, j; u16 list[60]; bool on[200]; if (k & 2) for (i = 0; i < n; ++i) list[i] = (u16)Rnd(m.Verts); else for (n = m.Verts - Rnd(2) * Rnd(m.Verts), i = 0; i < n; ++i) list[i] = (u16)i;
        int count = Section(m, list, n, on), open = 0; for (i = 0; i < n; ++i) { bool in = false, out = false; for (j = 0; j < m.Tris * 3; ++j) if (At(m.Index, j) == list[i]) (on[j / 3] ? in : out) = true; open += in && out; }
        SArray v = Words(list, n); float want = !count ? 0.0f : !open ? 1.0e30f : (float)count / open; CHECK(s->CalcSectionScore(CU(v), CU(m.Index), PM(m)) == want); CHECK(Same(v, list, n)); ++(!count ? none : !open ? whole : parts);
    }
    CHECK(parts > 20 && whole > 10 && none > 10);
''',pre=SLF+SECT)
f3('00f3ba70','ring after ring goes into the list, as long as the vertices of the next ring still find one of this ring in a memory of sixteen; else the rest of the ring is left out','''
    '''+S0+'''int cut = 0, full = 0; for (int k = 0; k < 120; ++k) {
        SMesh m = Field(2 + Rnd(9), 2 + Rnd(9), k & 1 ? 9 : 0); if (!m.Tris) continue; int start = Rnd(m.Verts), i, r, n = 0, lay[121], size[121], count = 0; if (m.Links[start].First == m.Links[start].End) continue; for (i = 0; i < m.Verts; ++i) lay[i] = 0xffff; lay[start] = 0; u16 list[121], want[121]; SArray ring[122]; list[0] = (u16)start; n = 1; int from = 0;
        for (r = 0; from < n; ++r) { int to = n; ring[r] = Words(list + from, to - from); size[r] = to - from; for (i = from; i < to; ++i) for (int j = 0; j < Count(m.Links[list[i]]); ++j) { int o = At(m.Links[list[i]], j); if (lay[o] == 0xffff) { lay[o] = r + 1; list[n++] = (u16)o; } } from = to; }
        u16 map[121]; for (i = 0; i < m.Verts; ++i) map[i] = (u16)lay[i]; SArray vr = Words(map, m.Verts), rings; rings.First = (char*)ring; ring[r] = Empty(); rings.End = rings.Cap = (char*)(ring + r + (k >> 2 & 1)); int w = Wanted(m, lay, ring, size, r, want); u16 junk[3] = { 9, 9, 9 }; SArray dest = k & 2 ? Words(junk, 3) : Empty();
        s->BuildCacheOptimizedVertexList(CU(m.Index), PM(m), LM(m), CU(vr), CRINGS(rings), U(dest)); CHECK(Same(dest, want, w)); CHECK(dest.Cap >= dest.End && dest.Cap - dest.First <= 4 * w + 6); ++(w < n ? cut : full); for (i = 0; i < r; ++i) count += size[i]; CHECK(count == n);
    }
    CHECK(cut > 10 && full > 10);
    // a vertex of the next ring without a neighbour ends the look ahead
    { static const u16 tri[3] = { 0, 1, 2 }, count[4] = { 0, 1, 2, 9 }; SMesh m = Mesh(tri, 1); m.Links[2].End = m.Links[2].Cap = m.Links[2].First; SArray ring[3], vr = Words(count, 3), dest = Empty(), rings; for (int r = 0; r < 3; ++r) ring[r] = Words(count + r, 1); rings.First = (char*)ring; rings.End = rings.Cap = (char*)(ring + 3); s->BuildCacheOptimizedVertexList(CU(m.Index), PM(m), LM(m), CU(vr), CRINGS(rings), U(dest)); CHECK(Same(dest, count, 3)); }
''',pre=SLF+'''// told in places: a vertex may go in when every vertex of the next ring, in turn, still lies less than sixteen steps behind each neighbour of this ring that is in the list (or is this vertex); the look ahead ends at the first one without such a neighbour
static int Wanted(const SMesh& m, const int* lay, const SArray* ring, const int* size, int rings, u16* out)
{
    int n = 0, at[121], i; for (i = 0; i < 121; ++i) at[i] = -1;
    for (int r = 0; r < rings; ++r) for (int v = 0; v < size[r]; ++v) {
        int vert = At(ring[r], v); bool stop = false, met = true;
        for (int a = 0; r > 0 && r + 1 < rings && a < size[r + 1] && met && !stop; ++a) { int ahead = At(ring[r + 1], a), when = n + 1 + a; met = false; for (int l = 0; l < Count(m.Links[ahead]); ++l) { int o = At(m.Links[ahead], l); int place = at[o] >= 0 ? at[o] : o == vert ? n - 1 : -9; if (lay[o] != r || place == -9) continue; if (when - place - (at[o] >= 0 ? 0 : 1) >= 16) stop = true; if (stop) break; met = true; } }
        if (stop) break; at[vert] = n; out[n++] = (u16)vert;
    }
    return n;
}
''')
RING='''// the steps from the start to every vertex
static void Steps(const SMesh& m, int start, int* lay) { int i, r; for (i = 0; i < m.Verts; ++i) lay[i] = 0xffff; lay[start] = 0; for (r = 0; r < m.Verts; ++r) for (i = 0; i < m.Tris * 3; ++i) if (lay[At(m.Index, i)] == r) for (int k = 0; k < 3; ++k) { int o = At(m.Index, i / 3 * 3 + k); if (lay[o] == 0xffff) lay[o] = r + 1; } }
'''
f3('00f3d980','ring n holds the vertices n steps away, in the order in which they lie round the start; every vertex learns its ring and its place in it','''
    '''+S0+'''for (int k = 0; k < 80; ++k) {
        SMesh m = Field(1 + Rnd(8), 1 + Rnd(8), 0); int start = Rnd(m.Verts), lay[121], i, r, most = 0, n = 0; Steps(m, start, lay); u16 junk[2] = { 1, 2 }; SArray vr = k & 1 ? Words(junk, 2) : Empty(), vp = k & 2 ? Words(junk, 2) : Empty(), rings = Empty(); s->BuildRings(start, CU(m.Index), PM(m), LM(m), U(vr), U(vp), RINGS(rings));
        for (i = 0; i < m.Verts; ++i) if (lay[i] > most) most = lay[i]; SArray* ring = (SArray*)rings.First; CHECK((rings.End - rings.First) / 12 == most + 1 && Count(vr) == m.Verts && Count(vp) == m.Verts); bool right = true; for (i = 0; i < m.Verts; ++i) right &= At(vr, i) == lay[i] && At(vp, i) < Count(ring[lay[i]]) && At(ring[lay[i]], At(vp, i)) == i; CHECK(right); for (r = 0; r <= most; ++r) n += Count(ring[r]); CHECK(n == m.Verts);
    }
    { SMesh m = Mesh(g_fan, 6); SArray vr = Empty(), vp = Empty(), rings = Empty(); s->BuildRings(0, CU(m.Index), PM(m), LM(m), U(vr), U(vp), RINGS(rings)); static const u16 one[6] = { 6, 1, 2, 3, 4, 5 }; CHECK(Same(((SArray*)rings.First)[1], one, 6)); }
    { SMesh m = Mesh(g_fan, 5); SArray vr = Empty(), vp = Empty(), rings = Empty(); s->BuildRings(0, CU(m.Index), PM(m), LM(m), U(vr), U(vp), RINGS(rings)); static const u16 one[6] = { 1, 2, 3, 4, 5, 6 }; CHECK(Same(((SArray*)rings.First)[1], one, 6)); }
    { static const u16 two[6] = { 0, 1, 2, 3, 4, 5 }; SMesh m = Mesh(two, 2); SArray vr = Empty(), vp = Empty(), rings = Empty(); s->BuildRings(4, CU(m.Index), PM(m), LM(m), U(vr), U(vp), RINGS(rings)); CHECK((rings.End - rings.First) / 12 == 2 && At(vr, 0) == 0xffff && At(vp, 0) == 0xffff && At(vr, 4) == 0 && At(vr, 3) == 1); }
    // meshes with holes and closed ones: the sum of all lists, in their order, as the function of Fable.exe makes them; the rings of the last mesh are given to the next one
    { unsigned long sum = 0; SArray rings = Empty(); for (int k = 0; k < 150; ++k) { SMesh m = k % 4 == 3 ? Tyre(3 + Rnd(8), 3 + Rnd(6), Rnd(3)) : Field(2 + Rnd(8), 2 + Rnd(8), k % 4 == 2 ? 4 : 9); if (!m.Tris) continue; int start = Rnd(m.Verts), i; if (!Count(m.Links[start])) continue; u16 junk[2] = { 1, 2 }; SArray vr = k & 1 ? Words(junk, 2) : Empty(), vp = k & 2 ? Words(junk, 2) : Empty(); s->BuildRings(start, CU(m.Index), PM(m), LM(m), U(vr), U(vp), RINGS(rings)); SArray* ring = (SArray*)rings.First; int n = (rings.End - rings.First) / 12;
      CHECK(rings.Cap >= rings.End && vr.Cap >= vr.End && vp.Cap >= vp.End); for (i = 0; i < m.Verts; ++i) sum = sum * 31 + At(vr, i) * 7 + At(vp, i); for (int r = 0; r < n; ++r) { CHECK(ring[r].Cap >= ring[r].End); for (i = 0; i < Count(ring[r]); ++i) sum = sum * 31 + At(ring[r], i); } }
      CHECK(sum == 0x70d1ff81ul); }
''',pre=SLF+RING)
f3('00f3e120','the vertex from which the best section can be made; a vertex that its triangles go round on all sides is only taken when nothing else gives a section','''
    '''+S0+'''int closed = 0, open = 0; for (int k = 0; k < 60; ++k) {
        SMesh m = k % 5 == 4 ? Tyre(3 + Rnd(10), 3 + Rnd(9), Rnd(3)) : k % 3 ? Field(1 + Rnd(8), 1 + Rnd(8), k & 1 ? 9 : 0) : Field(13, 13 - Rnd(2), k & 1 ? 30 : 0); if (!m.Tris) continue; SCORES(m); float best = 0; int want = -1; for (int pass = 0; pass < 2 && want < 0; ++pass) for (int v = 0; v < m.Verts; ++v) { if (!Count(m.Polys[v])) continue; if (!pass && Round(m, v)) { ++closed; continue; } float got = sc[v]; if (got > best) { best = got; want = v; } if (best == 1.0e30f) break; }
        CHECK(want >= 0); open += want > 0; CHECK(s->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == want);
    }
    CHECK(closed > 20); CHECK(open > 0); { SMesh m = Mesh(g_fan, 6); CHECK(s->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == 1); }
    // neighbours that do not lead round a triangle: no start gives a polygon, and the first vertex that has one is the answer
    { static const u16 tri[3] = { 1, 2, 3 }, next[4] = { 0, 2, 1, 3 }; SMesh m = Mesh(tri, 1); for (int v = 1; v < 4; ++v) m.Links[v] = Words(next + v, 1); CHECK(s->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == 1); SMesh none = Mesh(tri, 0); CHECK(s->FindBestStartVertex(CU(none.Index), PM(none), LM(none)) == -1); }
    // every vertex of a closed body has its triangles on all sides
    { static const u16 body[12] = { 1, 2, 3, 1, 3, 4, 1, 4, 2, 2, 4, 3 }; SMesh m = Mesh(body, 4); for (int v = 1; v < 5; ++v) CHECK(Round(m, v)); CHECK(s->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == 1); }
    // a star: its middle has far more neighbours than the memory holds
    { u16 t[120]; for (int i = 0; i < 40; ++i) { t[i * 3] = (u16)(i + 5); t[i * 3 + 1] = 4; t[i * 3 + 2] = (u16)(60 + i); } SMesh m = Mesh(t, 40); SCORES(m); int want = 4; for (int v = 4; v < m.Verts; ++v) if (Count(m.Polys[v]) && sc[v] > sc[want]) want = v; CHECK(s->FindBestStartVertex(CU(m.Index), PM(m), LM(m)) == want); }
''',more=('00f3d980','00f3ba70','00f3d830'),pre=SLF+'''// do the triangles go round the vertex on all sides: every neighbour stands once behind it and once before it
static bool Round(const SMesh& m, int v) { for (int i = 0; i < Count(m.Links[v]); ++i) { int a = 0, b = 0, o = At(m.Links[v], i); for (int j = 0; j < m.Tris * 3; ++j) if (At(m.Index, j) == v) { a += At(m.Index, j / 3 * 3 + (j + 1) % 3) == o; b += At(m.Index, j / 3 * 3 + (j + 2) % 3) == o; } if (a != 1 || b != 1) return false; } return true; }
// the section from every start, made with the three functions of the unit that have tests of their own
#define SCORES(m) float sc[200]; for (int sv = 0; sv < (m).Verts; ++sv) if (Count((m).Polys[sv])) { SArray vr = Empty(), vp = Empty(), rings = Empty(), list = Empty(); s->BuildRings(sv, CU((m).Index), PM(m), LM(m), U(vr), U(vp), RINGS(rings)); s->BuildCacheOptimizedVertexList(CU((m).Index), PM(m), LM(m), CU(vr), CRINGS(rings), U(list)); sc[sv] = s->CalcSectionScore(CU(list), CU((m).Index), PM(m)); }
''')

STRIPF='''// the triangles of a list, each turned so that its smallest corner stands first, in order
static int ByValue(const void* a, const void* b) { return memcmp(a, b, 6); }
static void Turned(const u16* t, int n, u16* out) { for (int i = 0; i < n; ++i) { const u16* p = t + i * 3; int k = p[0] <= p[1] && p[0] <= p[2] ? 0 : p[1] <= p[2] ? 1 : 2; for (int j = 0; j < 3; ++j) out[i * 3 + j] = (u16)(p[(k + j) % 3] << 8 | p[(k + j) % 3] >> 8); } qsort(out, n, 6, ByValue); }
static bool SameTris(const u16* a, const u16* b, int n) { static u16 x[1200], y[1200]; Turned(a, n, x); Turned(b, n, y); return !memcmp(x, y, n * 6); }
// the triangles that a strip draws; two equal corners draw nothing, every second one is turned over
static int Drawn(const SArray& s, u16* out) { int n = 0; for (int i = 0; i + 2 < Count(s); ++i) { u16 a = At(s, i), b = At(s, i + 1), c = At(s, i + 2); if (a == b || b == c || a == c) continue; if (n >= 399) return -1; out[n * 3] = a; out[n * 3 + 1] = i & 1 ? c : b; out[n * 3 + 2] = i & 1 ? b : c; ++n; } return n; }
'''
f3('00f3ea50','the same triangles come out in a better order, and once more as one strip; without a triangle the lists stay as they are','''
    '''+S0+'''int longest = 0; for (int k = 0; k < 40; ++k) {
        SMesh m = Field(1 + Rnd(9), 1 + Rnd(9), k & 1 ? 3 : 0); if (!m.Tris) continue; u16 junk[4] = { 7, 7, 7, 7 }, drawn[1200]; SArray in = Words((u16*)m.Index.First, m.Tris * 3), list = k & 2 ? Words(junk, 4) : Empty(), strip = k & 4 ? Words(junk, 4) : Empty(); s->GenerateTriangleListAndStrip(U(in), U(list), U(strip));
        CHECK(Same(in, (u16*)m.Index.First, m.Tris * 3)); CHECK(Count(list) == m.Tris * 3 && SameTris((u16*)list.First, (u16*)in.First, m.Tris)); int n = Drawn(strip, drawn); CHECK(n == m.Tris && SameTris(drawn, (u16*)in.First, m.Tris)); CHECK(Count(strip) < m.Tris * 6 + 3); if (m.Tris > longest) longest = m.Tris;
    }
    CHECK(longest > 60); { u16 junk[4] = { 7, 7, 7, 7 }, two[2] = { 1, 2 }; SArray in = Words(two, 2), list = Words(junk, 4), strip = Words(junk, 3); s->GenerateTriangleListAndStrip(U(in), U(list), U(strip)); CHECK(Same(list, junk, 4) && Same(strip, junk, 3) && Same(in, two, 2)); }
    { static const u16 one[3] = { 4, 9, 2 }; SArray in = Words(one, 3), list = Empty(), strip = Empty(); s->GenerateTriangleListAndStrip(U(in), U(list), U(strip)); CHECK(Count(list) == 3 && SameTris((u16*)list.First, one, 1) && Count(strip) == 3); }
    // meshes with holes, in several parts and closed ones: the sum of both lists, in their order, as the function of Fable.exe makes them
    { unsigned long sum = 0; for (int k = 0; k < 160; ++k) { SMesh m = k >= 60 ? Field(1 + Rnd(6), 1 + Rnd(6), 2) : k % 4 == 3 ? Tyre(3 + Rnd(9), 3 + Rnd(8), Rnd(3)) : Field(2 + Rnd(11), 2 + Rnd(11), k % 4 ? k % 4 * 2 : 0); if (!m.Tris) continue; u16 junk[4] = { 7, 7, 7, 7 }; SArray in = Words((u16*)m.Index.First, m.Tris * 3), list = k & 1 ? Words(junk, 4) : Empty(), strip = k & 2 ? Words(junk, 4) : Empty(); s->GenerateTriangleListAndStrip(U(in), U(list), U(strip));
      CHECK(list.Cap >= list.End && strip.Cap >= strip.End); for (int i = 0; i < Count(list); ++i) sum = sum * 31 + At(list, i); for (int j = 0; j < Count(strip); ++j) sum = sum * 31 + At(strip, j); }
      CHECK(sum == 0x82b7307cul); }
''',pre=SLF+STRIPF)
f3('00f3f3a0','a list of triangles goes through the function for numbers and comes back as triangles; an empty one empties both results','''
    '''+S0+'''for (int k = 0; k < 20; ++k) {
        SMesh m = Field(1 + Rnd(7), 1 + Rnd(7), k & 1 ? 3 : 0); if (!m.Tris) continue; u16 junk[600]; for (int i = 0; i < 600; ++i) junk[i] = 7; SArray in = Words((u16*)m.Index.First, m.Tris * 3), list = Empty(), strip = Empty(), out = k & 2 ? Words(junk, 6) : k & 4 ? Words(junk, 600) : Empty(), strip2 = k & 2 ? Words(junk, 4) : Empty(); s->GenerateTriangleListAndStrip(U(in), U(list), U(strip));
        s->CTriangleStripifier2::GenerateTriangleListAndStrip(*(const CArray<C3DTriangle2>*)&in, *(CArray<C3DTriangle2>*)&out, U(strip2)); CHECK(Count(list) == m.Tris * 3 && Same(out, (u16*)list.First, m.Tris * 3)); CHECK(Count(strip) > 2 && Same(strip2, (u16*)strip.First, Count(strip))); CHECK(Same(in, (u16*)m.Index.First, m.Tris * 3));
    }
    u16 junk[6] = { 7, 7, 7, 7, 7, 7 }; SArray in = Empty(), out = Words(junk, 6), strip = Words(junk, 6); s->CTriangleStripifier2::GenerateTriangleListAndStrip(*(const CArray<C3DTriangle2>*)&in, *(CArray<C3DTriangle2>*)&out, U(strip)); CHECK(Count(out) == 0 && Count(strip) == 0);
    { static const u16 one[3] = { 4, 9, 2 }; SArray in1 = Words(one, 3), out1 = Empty(), strip1 = Empty(), list = Empty(), other = Empty(); s->GenerateTriangleListAndStrip(U(in1), U(list), U(other)); s->CTriangleStripifier2::GenerateTriangleListAndStrip(*(const CArray<C3DTriangle2>*)&in1, *(CArray<C3DTriangle2>*)&out1, U(strip1)); CHECK(Count(list) == 3 && Same(out1, (u16*)list.First, 3) && Count(strip1) == 3); }
''',more=('00f3ea50',),pre=SLF)
f3('00f3f5a0','the numbers of the triangles are put into the better order in their own place, and nothing behind them changes','''
    '''+S0+'''for (int k = 0; k < 20; ++k) {
        SMesh m = Field(1 + Rnd(7), 1 + Rnd(7), k & 1 ? 3 : 0); if (!m.Tris) continue; SArray in = Words((u16*)m.Index.First, m.Tris * 3), list = Empty(), strip = Empty(); s->GenerateTriangleListAndStrip(U(in), U(list), U(strip)); u16 v[700]; memset(v, 0x33, sizeof v); memcpy(v, m.Index.First, m.Tris * 6); s->ReorderTriangleListInPlace(v, m.Tris);
        CHECK(Same(list, v, m.Tris * 3)); CHECK(v[m.Tris * 3] == 0x3333 && v[m.Tris * 3 + 1] == 0x3333 && v[699] == 0x3333);
    }
    u16 v[4] = { 1, 2, 3, 4 }; s->ReorderTriangleListInPlace(v, 0); CHECK(v[0] == 1 && v[1] == 2 && v[2] == 3 && v[3] == 4);
''',more=('00f3ea50',),pre=SLF)
VV='std::vector<CArray<unsigned short>, std::allocator<CArray<unsigned short> > >'
f3('00f3f820','every list and the block that holds them are given back: a hundred thousand rounds with 64 KB each would else use up the memory of the process','''
    for (int k = 0; k < 100000; ++k) { SArray* a = (SArray*)malloc(32768); if (!a) { CHECK(!"no memory left"); break; } int j; for (j = 0; j < 3; ++j) { a[j].First = a[j].End = a[j].Cap = 0; if (j != k % 3) { a[j].First = (char*)malloc(32768); if (!a[j].First) { CHECK(!"no memory left"); k = 100000; break; } a[j].End = a[j].First + 6; a[j].Cap = a[j].First + 32768; } } if (j < 3) break; SArray v; v.First = (char*)a; v.End = (char*)(a + 3); v.Cap = v.End; (('''+VV+'''*)&v)->_M_clear(); }
    SArray none = Empty(); (('''+VV+'''*)&none)->_M_clear(); CHECK(none.First == 0);
''')
f3('00f3f890','a list of lists grows: what stands before the place, the copies of the new list, what stood behind it; every list gets a block of its own','''
    static const u16 a[3] = { 1, 2, 3 }, b[2] = { 4, 5 }, c[4] = { 6, 7, 8, 9 }, x[2] = { 10, 11 }; for (int at = 0; at < 4; ++at) for (int fill = 1; fill < 5; fill += 1) for (int end = 0; end < 2; ++end) {
        if (end && at != 3) continue; SArray* o = (SArray*)malloc(36); o[0] = Words(a, 3); o[1] = Words(b, 2); o[2] = Words(c, 4); SArray v, n = Words(x, 2); v.First = (char*)o; v.End = v.Cap = (char*)(o + 3); std::__false_type f; (('''+VV+'''*)&v)->_M_insert_overflow((CArray<unsigned short>*)(o + at), CU(n), f, fill, end != 0);
        SArray* r = (SArray*)v.First; CHECK(r != 0 && v.End == (char*)(r + 3 + fill) && v.Cap == (char*)(r + 3 + (fill > 3 ? fill : 3))); for (int i = 0; i < 3 + fill; ++i) { int w = i < at ? i : i < at + fill ? 3 : i - fill; CHECK(w == 0 ? Same(r[i], a, 3) : w == 1 ? Same(r[i], b, 2) : w == 2 ? Same(r[i], c, 4) : Same(r[i], x, 2)); for (int j = 0; j < i; ++j) CHECK(r[j].First != r[i].First); CHECK(r[i].First != n.First); } CHECK(Same(n, x, 2));
    }
    { SArray v = Empty(), n = Words(x, 2); std::__false_type f; (('''+VV+'''*)&v)->_M_insert_overflow(0, CU(n), f, 1, true); SArray* r = (SArray*)v.First; CHECK(r != 0 && v.End == (char*)(r + 1) && v.Cap == v.End && Same(r[0], x, 2)); }
''',data={'std::__false_type':'long v;'})
